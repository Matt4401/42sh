#!/usr/bin/env sh

if [ $# -lt 2 ] || [ $# -gt 3 ]; then
  echo "Invalid number of arguments: $#, expected 2 or 3"
  echo "Usage: $0 <test_file.json> <shell_file> [test_index]"
  exit 1
fi

if (echo "$1"; echo "$2") | grep "/"; then
  echo "The arguments must not be paths:"
  echo "â ./42sh"
  echo "â 42sh"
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

docker run --rm -v ./"$1":/tests.json -v ./"$2":/shell thomasbepitech/42sh-tester $3
