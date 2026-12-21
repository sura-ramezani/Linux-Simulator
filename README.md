# Linux Simulator

A simple Linux command-line simulator implemented in C++.

## Features

- `pwd` – Display the current directory.
- `ls` – List files and directories, with `-a` and `-l` options.
- `cd` – Change the current directory.
- `file` – Display basic file type information.
- `mv` – Move or rename a file or directory, overwrite an existing file, and support `-v`.
- `nano` – Create or edit a file; use `:wq` to save and `:q` to quit without saving.
- Wildcard matching in `ls`: `*`, `?`, character classes such as `[abc]`, and negated classes such as `[!a]`.
- `BigDashTree` – A custom recursive directory-tree command that displays nested folders and files.
- `BigDashColor` – Displays the directory tree with colored output to distinguish directories, hidden files, source files, and regular files.

## Compilation

```bash
g++ -std=c++11 main.cpp -o simulator
```

## Running

```bash
./simulator
```

On Windows PowerShell:

```powershell
.\simulator.exe
```

## Automated Tests

The Section B tests use Python's built-in `unittest` module and compile the simulator with `g++` before running.

```bash
python -m unittest discover -s tests -v
```

The tests cover the shell prompt, `pwd`, `cd`, wildcard patterns, error output, `mv`, `nano`, and `BigDashTree`.

## Project Structure

- `main.cpp` – Program entry point.
- `include/` – File system, shell, command, and helper class implementations.
- `tests/` – Automated tests for Section B.

## Team Responsibilities

- Section A: file system structure and core file/directory operations.
- Section B: shell loop and prompt, command parsing, wildcard matching, error handling, `mv`, `nano`, and the `BigDashTree` custom command.
- Creative features: `BigDashTree` and `BigDashColor`.
  
This project was developed as part of a university C++ programming assignment.
