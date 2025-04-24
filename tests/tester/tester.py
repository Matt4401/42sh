import sys
import json
import subprocess

class ShellTest:
    def __init__(self, test_object: dict):
        self.name = test_object.get("name")
        self.setup = test_object.get("setup")
        self.teardown = test_object.get("teardown")

        mandatory_keys = ["id", "test"]
        missing_mandatory_keys = [key for key in mandatory_keys if key not in test_object]

        if missing_mandatory_keys:
            raise ValueError(f"{f'Test `{self.name}`' if self.name is not None else 'Unnamed test'} (id: {test_object['id'] if 'id' not in missing_mandatory_keys else 'unknown'}) is missing mandatory key(s): {', '.join(missing_mandatory_keys)}.")
        self.id = test_object.get("id")
        self.test = test_object.get("test")

    def run(self, shell_path: str):
        full_cmd = []

        if self.setup:
            full_cmd.append(f"{' ; '.join(self.setup)}")
        if self.test:
            full_cmd.append(f"echo \"{' ; '.join(self.test)}\" | {shell_path}")
        if self.teardown:
            full_cmd.append(f"{' ; '.join(self.teardown)}")
        result = subprocess.run(" && ".join(full_cmd), shell=True, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        return result

def print_help():
    print("\nUSAGE:")
    print("python3 src/main.py test_file shell [id] [OPTIONS]\n")
    print("test_file:\tthe .json test file (mandatory)")
    print("shell:\tthe shell to test (mandatory)")
    print("id:\tOnly run the test with a certain id and print both outputs")
    print("OPTIONS:")
    print("-h --help\tprints this message")
    sys.exit(0)

def get_args():
    args = {"file": "",
            "shell": "",
            "debug_mode": {"activated": False, "id": 0}}
    nb_args = len(sys.argv) - 1

    if nb_args < 2 or nb_args > 3:
        if nb_args == 1 and (sys.argv[1] == "-h" or sys.argv[1] == "--help"):
            print_help()
        raise ValueError("Invalid number of arguments, see --help.")
    args["file"] = sys.argv[1]
    args["shell"] = sys.argv[2]
    if nb_args == 3:
        args["debug_mode"]["activated"] = True
        try:
            args["debug_mode"]["id"] = int(sys.argv[3])
        except ValueError:
            raise ValueError(f"\"{sys.argv[3]}\" is not a valid id.")

    if args["shell"] != "" and not (args["shell"][0] == "/" or (len(args["shell"]) >= 2 and args["shell"][0] == "." and args["shell"][1] == "/")):
        args["shell"] = "./" + args["shell"]
    return args

def check_for_duplicate_ids(tests: list[ShellTest]):
    used_ids = []

    for t in tests:
        if t.id in used_ids:
            raise ValueError(f"Found multiple tests with identical unique key: id = {t.id}.")
        used_ids.append(t.id)

def fetch_tests(test_filepath: str):
    test_file = open(test_filepath, "r")
    raw_tests = json.loads(test_file.read())
    tests = [ShellTest(test) for test in raw_tests]
    test_file.close()
    check_for_duplicate_ids(tests)
    return tests

green = "\033[32m"
red = "\033[31m"
blue = "\033[34m"
white = "\033[0m"

def run_tests(tests: list[ShellTest], shell_path: str):
    counters = {"Tested": 0, "Passing": 0, "Failing": 0, "Crashing": 0}

    for t in tests:
        tested_shell_result = t.run(shell_path)
        tcsh_result = t.run("tcsh")
        if tested_shell_result.returncode >= 128:
            counters["Failing"] += 1
            counters["Crashing"] += 1
            print(red + "/!\\ CRASH : ", end='')
        elif tcsh_result.stdout.strip() == tested_shell_result.stdout.strip() and tcsh_result.returncode == tested_shell_result.returncode:
            counters["Passing"] += 1
            print(green + "\033[32m", end='')
        else:
            counters["Failing"] += 1
            print(red, end='')
        print(f"Test {t.id}: {'' if t.name is None else t.name}" + white)
        counters["Tested"] += 1
    print("")
    print(f"Tested: {blue if counters['Tested'] > 0 else white}{counters['Tested']}" + white + " | ", end='')
    print(f"Passing: {green if counters['Passing'] > 0 else white}{counters['Passing']}" + white + " | ", end='')
    print(f"Failing: {red if counters['Failing'] > 0 else white}{counters['Failing']}" + white + " | ", end='')
    print(f"Crashing: {red if counters['Crashing'] > 0 else white}{counters['Crashing']}" + white)

def print_result(name: str, result: subprocess.CompletedProcess):
    print(f"{name} output:")
    print(result.stdout.strip())
    print(f"Exited with code {result.returncode}")

def run_single_test(tests: list[ShellTest], shell_path: str, test_id: int):
    for t in tests:
        if t.id == test_id:
            tested_shell_result = t.run(shell_path)
            tcsh_result = t.run("tcsh")
            if tested_shell_result.returncode >= 128:
                print(red + "/!\\ CRASH : ", end='')
            elif tcsh_result.stdout.strip() == tested_shell_result.stdout.strip() and tcsh_result.returncode == tested_shell_result.returncode:
                print(green + "\033[32m", end='')
            else:
                print(red, end='')
            print(f"Test {t.id}: {'' if t.name is None else t.name}" + white + "\n")
            print_result("Tested shell", tested_shell_result)
            print("")
            print_result("tcsh", tcsh_result)
            return
    raise ValueError(f"No test has an id of {test_id}.")

def run():
    args = get_args()
    tests = fetch_tests(args["file"])
    if not args["debug_mode"]["activated"]:
        run_tests(tests, args["shell"])
    else:
        run_single_test(tests, args["shell"], args["debug_mode"]["id"])


if __name__ == "__main__":
    run()
