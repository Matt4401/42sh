#!/usr/bin/env sh

if [ $# -lt 2 ] || [ $# -gt 3 ]; then
  echo "Invalid number of arguments: $#, expected 2 or 3"
  echo "Usage: $0 <test_file|test_folder> <shell_file> [test_index]"
  exit 1
fi

if echo "$2" | grep "/"; then
  echo "The arguments must not be paths:"
  echo "❌ ./42sh"
  echo "✅ 42sh"
  exit 1
fi

if [ ! -e "$1" ]; then
  echo "\"$1\" doesn't exist"
  exit 1
fi

if [ ! -e "$2" ]; then
  echo "\"$2\" doesn't exist"
  exit 1
fi

ABS_TEST_PATH=$(realpath "$1")
ABS_SHELL_PATH=$(realpath "$2")

TMP_FILE=""
if [ -d "$ABS_TEST_PATH" ]; then
  TMP_FILE=$(mktemp)
  printf "[\n" > "$TMP_FILE"

  files=$(find "$ABS_TEST_PATH" -type f | sort)
  total_files=$(echo "$files" | wc -l)
  current_file=1

  for file in $files; do
    if [ -f "$file" ]; then
      content=$(sed '1d;$d' "$file")

      nb_tests=$(printf "%s\n" "$content" | grep -c '^{')

      i=1
      printf "%s\n" "$content" | while IFS= read -r line || [ -n "$line" ]; do
        if printf "%s\n" "$line" | grep -qE '^},?$'; then
          continue
        fi

        printf "%s\n" "$line" >> "$TMP_FILE"

        if printf "%s\n" "$line" | grep -qE '^\s*}\s*$'; then
          if [ $i -lt $nb_tests ]; then
            printf ",\n" >> "$TMP_FILE"
          fi
          i=$((i + 1))
        fi
      done

      if [ $current_file -lt $total_files ]; then
        printf ",\n" >> "$TMP_FILE"
      fi
      current_file=$((current_file + 1))
    fi
  done

  printf "]\n" >> "$TMP_FILE"
  TEST_FILE="$TMP_FILE"
elif [ -f "$ABS_TEST_PATH" ]; then
  TEST_FILE="$ABS_TEST_PATH"
else
  echo "\"$1\" is neither a file nor a directory"
  exit 1
fi

docker run --rm -v "$TEST_FILE":/tests.json -v "$ABS_SHELL_PATH":/shell thomasbepitech/42sh-tester $3

if [ -n "$TMP_FILE" ]; then
  rm -f "$TMP_FILE"
fi