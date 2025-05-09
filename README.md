# 42sh – A Custom UNIX Shell

**42sh** is a UNIX shell written in C, inspired by `tcsh`, and developed as a
year-end project at EPITECH. It replicates many features of modern shells while
implementing its own parsing, job control, and interactive line editing system
using `termios`.

---

## ✨ Features

- **Dynamic Prompt**: Displays user, host, and working directory like `bash`.
- **Command Control**:
  - Separators: `;`, newline
  - Logical operators: `&&`, `||`
  - Piping: `|`
  - Redirections: `>`, `>>`, `<`, `<<`
  - Parentheses for subshells
- **Job Control**: Run processes in the background (`&`), manage them with
`jobs`, bring them to foreground with `fg`.
- **Built-ins**: `cd`, `echo`, `exit`, `env`, `setenv`, `unsetenv`, `set`,
`unset`
- **Variables**: Local and environment variable management with expansion
- **History**: Persistent and session command history (`!!`, `!n`, `!str`)
- **Alias System**: Create and manage command aliases (`alias`, `unalias`)
- **Line Editing**: History navigation, shortcuts, and auto-completion using
`termios`

---

## 🛠️ Build & Run

```bash
make
./42sh
```

Compatible with POSIX systems (e.g., Linux).

---

## 👨‍💻 Example Usage

```sh
42sh> echo "Hello $USER"
42sh> ls -l | grep *.c > sources.txt
42sh> for i in *.c; do gcc $i -o ${i%.c}; done
42sh> sleep 100 &
42sh> !! | grep error
42sh> alias ll='ls -l'
42sh> fg %1
```

---

## 👥 Contributors

- **Thomas Boucard**  
- **Ilona Dolbec**  
- **Matthieu Coraleau**  
- **Tom Gatin**

---

## ⚠️ Important Notice for EPITECH Students

If you are an EPITECH student, use the concepts demonstrated here to learn and
build your own solutions. **Do not copy the code directly** — the moulinette will
detect plagiarism, and you may receive a **-42 grade**.
Always respect academic honesty and strive to create original work.