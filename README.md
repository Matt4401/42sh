# 42sh

**42sh** is a custom UNIX shell written in C, inspired by `tcsh`,
designed for educational and technical mastery of shell internals. It
replicates many advanced features of modern shells while implementing its own
parsing, job control, and interactive line editing system using `termios`.
This project is our end-of-first-year project at EPITECH
---

## 🚀 Features

### 🖥️ Prompt

- **Dynamic Prompt**: The shell prompt dynamically displays the current user,
hostname, and working directory, similar to `bash`. For example:

  ```sh
  user@hostname:/current/directory$
  ```

  This feature helps users stay oriented within the filesystem and
  provides context for command execution.

### 🔗 Command Separators

- **Semicolon `;`**: Allows chaining multiple commands on a single line.
Each command is executed sequentially, regardless of the success or failure of
the previous command. Example:

  ```sh
  mkdir test; cd test; touch file.txt
  ```

  This command creates a directory, navigates into it, and creates a file
  within it in one line.
- **Newline**: Commands can also be separated by pressing Enter, allowing
for multiline scripts or interactive command execution.
- **Combining Separators**: Combine `;` with logical operators (`&&`, `||`)
for more complex command flows.

### 🔗 Pipe Support

- **Pipelines with `|`**: Allows chaining commands where the output of one
command becomes the input of the next. For example:

  ```sh
  ls -l | grep ".c" | wc -l
  ```

  This command lists all `.c` files and counts them.

### 📤 Redirections

- **Output Redirection `>`**: Redirects the standard output of a command to a
file, overwriting its content. Example:

  ```sh
  echo "Hello, World!" > output.txt
  ```

- **Append Output `>>`**: Redirects the standard output to a file,
appending the content instead of overwriting. Example:

  ```sh
  echo "Another line" >> output.txt
  ```

- **Input Redirection `<`**: Redirects the standard input of a
command from a file. Example:

  ```sh
  wc -l < input.txt
  ```

- **Heredoc `<<`**: Allows providing input directly in the script or
command until a specified delimiter is reached. Example:

  ```sh
  cat << EOF
  This is a heredoc example.
  EOF
  ```

### 🧠 Logical Operators

- **AND Operator `&&`**: Executes the second command only if the first
command succeeds. Example:

  ```sh
  mkdir new_folder && cd new_folder
  ```

- **OR Operator `||`**: Executes the second command only if the first
command fails. Example:

  ```sh
  cd non_existent_folder || echo "Folder does not exist"
  ```

These operators allow for conditional execution of commands, making scripts and
command lines more powerful and flexible.

### 🔄 Command Substitution

Command substitution allows the output of a command to replace the command
itself. This is useful for embedding command results into other commands
or scripts.

- **Backticks**: Use backticks `` `command` `` to perform command substitution.
The output of the command inside the backticks is substituted in place.
Example:

  ```sh
  echo "Today is `date`"
  ```

  This will execute the `date` command and include its output in the `echo`
  statement.

### 🧠 Inhibitors

Inhibitors are used to control how the shell interprets special characters or
expansions.

- **Single quotes `'`**: Enclose text in single quotes to interpret the
content literally. Special characters, variables, and command substitutions
are not expanded. Example:

  ```sh
  echo 'This is $HOME and `date`'
  ```

  Output: `This is $HOME and \`date\``

- **Double quotes `"`**: Enclose text in double quotes to allow variable and
command expansion while preserving spaces and special characters. Example:

  ```sh
  echo "Hello, $USER. Today is `date`."
  ```

  Output: `Hello, <username>. Today is <current date>.`

- **Backslashes `\`**: Use a backslash to escape the following character,
preventing it from being interpreted by the shell. Example:

  ```sh
  echo "This is a backslash: \\"
  ```

  Output: `This is a backslash: \`

### 🔍 Globbing

Globbing allows pattern matching for filenames and directories in the shell.

- **Asterisk `*`**: Matches any sequence of characters, including none.
Example:

  ```sh
  ls *.txt
  ```

  This lists all files in the current directory with a `.txt` extension.

- **Question mark `?`**: Matches any single character. Example:

  ```sh
  ls file?.txt
  ```

  This matches files like `file1.txt`, `fileA.txt`, but not `file10.txt`.

- **Character classes `[]`**: Matches one character from a specified set or
range. Example:

  ```sh
  ls file[1-3].txt
  ```

  This matches `file1.txt`, `file2.txt`, and `file3.txt`.

- **Brace expansion `{}`**: Generates sequences or lists of strings. Example:

  ```sh
  echo file{1,2,3}.txt
  ```

  Output: `file1.txt file2.txt file3.txt`

  Another example:

  ```sh
  echo {A..C}
  ```

  Output: `A B C`

These features make it easier to work with multiple files or directories
using concise patterns.

### 🧵 Job Control

Job control allows users to manage multiple processes within the shell,
providing flexibility in handling foreground and background tasks.

- **Background Execution `&`**: Append an ampersand (`&`) to a command to run
it in the background. This allows the shell to remain available for other
commands while the background process continues to execute. Example:

  ```sh
  sleep 100 &
  ```

  This command runs the `sleep` process in the background, allowing the user
  to continue using the shell.

- **Built-in `jobs`**: Displays a list of all current jobs, including their
job IDs, statuses (e.g., running, stopped), and the associated commands.
Example:

  ```sh
  jobs
  ```

  Output might look like:

  ```sh
  [1]+  Running    sleep 100 &
  ```

- **Built-in `fg`**: Brings a background job to the foreground, allowing
the user to interact with it directly. Specify the job ID to target a
specific job. Example:

  ```sh
  fg %1
  ```

  This command brings job `[1]` (e.g., `sleep 100`) to the foreground.

These features provide robust control over process management, making it
easier to multitask within the shell environment.

### 🧭 Built-in Commands

The **42sh** shell includes several built-in commands that provide essential
functionality for managing the shell environment and interacting with the
system. These commands are implemented directly within the shell, offering
improved performance and integration compared to external commands.

#### `cd`

- Changes the current working directory.
- Syntax: `cd [directory]`
- Example:

  ```sh
  cd /home/user
  ```

  This command navigates to the `/home/user` directory.

#### `echo`

- Outputs the provided text or the value of variables.
- Syntax: `echo [text or $variable]`
- Example:

  ```sh
  echo "Hello, $USER"
  ```

  This displays a greeting with the current user's name.

#### `exit`

- Exits the shell.
- Syntax: `exit [status_code]`
- Example:

  ```sh
  exit 0
  ```

  This exits the shell with a status code of `0` (success).

#### `env`

- Displays the current environment variables.
- Syntax: `env`
- Example:

  ```sh
  env
  ```

  This lists all environment variables available in the current session.

#### `setenv`

- Sets or modifies an environment variable.
- Syntax: `setenv VARIABLE_NAME value`
- Example:

  ```sh
  setenv PATH /usr/local/bin:$PATH
  ```

  This adds `/usr/local/bin` to the `PATH` variable.

#### `unsetenv`

- Removes an environment variable.
- Syntax: `unsetenv VARIABLE_NAME`
- Example:

  ```sh
  unsetenv PATH
  ```

  This removes the `PATH` variable from the environment.

#### `set`

- Displays or modifies shell options and positional parameters.
- Syntax: `set [options or variables]`
- Example:

  ```sh
  set myvar="Hello"
  echo $myvar
  ```

  This sets a shell variable `myvar` and displays its value.

#### `unset`

- Removes shell variables or functions.
- Syntax: `unset VARIABLE_NAME`
- Example:

  ```sh
  unset myvar
  ```

  This removes the `myvar` variable from the shell.

These built-in commands are integral to the functionality of **42sh**,
enabling users to manage their environment, navigate the filesystem,
and control the shell's behavior efficiently.

### 💾 Variables

Variables in **42sh** allow users to store and manipulate data within the
shell environment. These include:

- **Local Variables**: Variables that are only accessible within the current
shell session. They are created using the syntax:

  ```sh
  VARIABLE_NAME=value
  ```

  Example:

  ```sh
  greeting="Hello, World!"
  echo $greeting
  ```

  Output: `Hello, World!`

- **Environment Variables**: Variables that are accessible to the shell and
any child processes. They are created or modified using the `export` command:

  ```sh
  export VARIABLE_NAME=value
  ```

  Example:

  ```sh
  export PATH=$PATH:/new/path
  echo $PATH
  ```

  This adds `/new/path` to the system's `PATH` variable, making
  executables in that directory accessible.

- **Variable Expansion**: Variables can be expanded using the `$` symbol.
For example:

  ```sh
  echo "Your home directory is $HOME"
  ```

  Output: `Your home directory is /home/username`

These features allow users to customize and control their shell
environment effectively.

---

### 📜 History

The **42sh** shell provides a robust command history system, enabling users to
recall and reuse previously executed commands. This includes:

- **Persistent History**: Commands are saved across sessions, allowing users to
access their history even after restarting the shell.
- **In-Session History**: Commands executed during the current session can be
recalled and reused.

#### Recall Commands

- `!!`: Repeats the last executed command.

  Example:

  ```sh
  echo "Hello"
  !!
  ```

  Output:

  ```sh
  Hello
  Hello
  ```

- `!n`: Executes the command at a specific index in the history.

  Example:

  ```sh
  history
  !5
  ```

  This executes the 5th command in the history list.

- `!str`: Executes the most recent command that starts with `str`.

  Example:

  ```sh
  echo "Hello"
  echo "World"
  !ec
  ```

  Output:

  ```sh
  Hello
  World
  ```

These features make it easy to navigate and reuse commands,
improving productivity.

---

### 🧩 Alias System

The alias system in **42sh** allows users to create shortcuts for frequently
used commands, simplifying their workflow.

- **Creating Aliases**: Use the `alias` command to define a new alias.

  Syntax:

  ```sh
  alias name command
  ```

  Example:

  ```sh
  alias ll ls -l
  ll
  ```

  Output: Displays a detailed list of files in the current directory.

- **Removing Aliases**: Use the `unalias` command to remove an existing alias.

  Syntax:

  ```sh
  unalias name
  ```

  Example:

  ```sh
  unalias ll
  ```

- **Preloaded Alias Files**: The shell supports loading aliases
from a `.42alias`
file during startup. This allows users to define a set of aliases that
are automatically available in every session.

  Example `.42alias` file:

  ```sh
  alias ll='ls -l'
  alias gs='git status'
  ```

  To load the file, place it in the home directory or source it manually:

  ```sh
  source ~/.42alias
  ```

This system enhances efficiency by reducing the need to type repetitive
commands.

### 🧠 Line Editing (`termios`)

The **42sh** shell provides advanced line editing capabilities, leveraging the
`termios` library to enhance user interaction. These features include:

- **Arrow Keys**:
  - **Up/Down**: Navigate through the command history, allowing users to recall
  and reuse previously executed commands.
  - **Left/Right**: Move the cursor within the current command line for precise
  editing.

- **Delete / Backspace**:
  - Perform real-time editing by removing characters from the command line,
  enabling users to correct mistakes efficiently.

- **Auto-completion**:
  - Press the `Tab` key to dynamically complete commands, file names,
  or directory paths. This feature reduces typing effort and minimizes errors.

- **Keyboard Shortcuts**:
  - `Ctrl-A`: Move the cursor to the beginning of the line.
  - `Ctrl-E`: Move the cursor to the end of the line.
  - `Ctrl-K`: Delete all characters from the cursor position to the end of
  the line.
  - `Ctrl-U`: Delete all characters from the cursor position to the start
  of the line.
  - `Ctrl-W`: Delete the last word before the cursor.
  - `Ctrl-D`: Send an EOF (End of File) signal. If the line is empty,
  this exits the shell.

These features make the shell highly interactive and user-friendly,
providing a seamless command-line experience.

---

### 📜 Parentheses

The **42sh** shell supports the use of parentheses `(...)` to group commands.
This feature allows users to execute multiple commands in a subshell,
ensuring that any changes to the environment (e.g., variable assignments,
directory changes) are isolated from the parent shell.

#### Example Usage:

1. **Grouping Commands**:

   ```sh
   (cd /tmp && ls)
   ```

   - This command changes the directory to `/tmp`, lists its contents,
   and then returns to the original directory.

2. **Combining with Redirection**:

   ```sh
   (echo "Hello" && echo "World") > output.txt
   ```

   - Both `echo` commands are executed in a subshell,
   and their combined output is redirected to `output.txt`.

3. **Using with Pipelines**:

   ```sh
   (ls -l; echo "Done") | grep ".txt"
   ```

   - The grouped commands are executed,
   and their output is piped to `grep` for filtering.

By supporting parentheses, **42sh** enables users to create more structured and
modular command sequences, enhancing script readability and functionality.

---

## 🛠️ Build & Run

```bash
make
./42sh
```

Ensure you are on a POSIX-compatible system (e.g., Linux) with access to
standard C libraries.

## 🧪 Example Usage

```sh
42sh> echo "Hello $USER"
42sh> ls -l | grep *.c > sources.txt
42sh> for i in *.c; do gcc $i -o ${i%.c}; done
42sh> sleep 100 &
42sh> !! | grep error
42sh> alias ll='ls -l'
42sh> fg %1
```

## 🧑‍💻 Contributors

- **Thomas Boucard**
- **Ilona Dolbec**
- **Matthieu Coraleau**
- **Tom Gatin**

## ⚠️ Important Notice for EPITECH Students

If you are an EPITECH student, use the concepts demonstrated here to learn and
build your own solutions. Do not copy the code directly, as the moulinette will
identify it, potentially leading to a grade of -42.
Always respect the principles of academic honesty
and strive to create original work.

---
**Stay curious, keep learning, and code responsibly!**
