# Simple Shell

`hsh` is a simple UNIX command interpreter written in C. It reproduces the
basic behavior of `/bin/sh`, in interactive and non-interactive mode.

## Features

- Displays a prompt and waits for a command
- Runs commands with arguments, by path (`/bin/ls`) or by name (`ls`)
- Searches for commands in `PATH`, and does not call `fork` if none is found
- Builtins: `exit` and `env`
- Handles Ctrl+D (end-of-file) and Ctrl+C
- Prints the same error messages as `sh`, prefixed with its own `argv[0]`
- Exits with the status of the last command

## Compilation

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Interactive mode:

```
$ ./hsh
($) /bin/ls
AUTHORS README.md hsh main.c shell.h
($) exit
$
```

Non-interactive mode:

```
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
$ echo $?
127
```

## How it works

```
        +-> print prompt (interactive only)
        |            |
        |      read line (getline) -- EOF --> free memory, exit
        |            |
        |   split into words (strtok)
        |            |
        +-- empty? --+
        |            |
        +-- env? ----+---- exit? --------> free memory, exit
        |            |
        |   search for the program -- none --> print error --+
        |            |                                       |
        |      fork + execve                                 |
        |            |                                       |
        +------- waitpid <-----------------------------------+
```

## Files

| File | Content |
| --- | --- |
| `shell.h` | Prototypes, `shell_t` structure, macros |
| `main.c` | Entry point, main loop, Ctrl+C handler |
| `parse.c` | Splits a line into words |
| `builtins.c` | `exit` and `env` |
| `path.c` | Reads the environment and searches `PATH` |
| `execute.c` | `fork`, `execve`, `waitpid`, error messages |
| `strings.c` | String helpers |
| `tests.sh` | Compares `hsh` with `sh` |
| `man_1_simple_shell` | Manual page |

## Manual and tests

```sh
man ./man_1_simple_shell
./tests.sh
```

## Limitations

Quotes, variables, pipes, redirections, wildcards, comments and separators
(`;`, `&&`, `||`) are not supported. `exit` ignores its arguments.

## Authors

See [AUTHORS](AUTHORS).
