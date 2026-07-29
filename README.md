*This project has been created as part of the 42 curriculum by mhamedin, jkis.*

# Minishell

A minimal Unix shell implementation written in C, built from scratch as part of the 42 curriculum.

## Description

**Minishell** is a simplified, but fully functional Unix shell, inspired by `bash`. The project is designed to gain a deep understanding on how shells interact with the operating system.

The shell supports interactive command-line input, command execution, built-in commands, pipelines, redirections and signal handling.

The subject requires us to use C89 standards and to not have any leaked, unreachable nor lost memory from our code except what comes from the readline function and we also avoid any unclosed file descriptor.

We have used valgrind to achieve this and its set flags can be viewed in the **makefile**

## Features

**Core**

- Interactive prompt with command history
- Command execution via `PATH` resolution and absolute/relative paths
- Pipelines — command chaining with `|`
- Redirections — input `<`, output `>`, append `>>`, and heredoc `<<`
- Environment variable expansion — `$VAR` and `$?` (for last exit status)
- Quote handling — single quotes `'` suppress all interpretation, double quotes `"` allow `$` expansion
- Signal handling — `Ctrl+C`, `Ctrl+D`, `Ctrl+\`
- Built-in commands — echo, cd, pwd, export, unset, env, exit
- Subshells — grouping commands with `()`
- Logical operators — `&&` (AND) and `||` (OR) with correct priority
- Wildcards in the current working directory `*`


## Architecture

Input → Lexer → Parser → AST → Executor → Output

- **Lexer** — tokenises raw input into meaningful units (words, operators)
- **Parser** — builds an Abstract Syntax Tree (AST) from the token stream
- **Expander** — traverses AST, expands where needed, removes quotes (for case of subshells it is slightly different)
- **Executor** — traverses AST, forks child processes, sets up pipes and redirections, calls `execve`

## Instructions

### Prerequisites

- GCC or Clang
- GNU Make
- `readline` library

### Compilation

Clone the repository and build with:
```bash
git clone git@vogsphere.42berlin.de:vogsphere/intra-uuid-c6bc0ece-b518-4c10-9b22-32539f703ad9-7137334-mhamedin minishell
cd minishell
make
```
- `make re` — rebuilds
- `make clean` — removes object files
- `make fclean` — removes all generated files
- `make valgrind` — runs minishell with valgrind and specefic flags

### Execution

```bash
./minishell
```

### Example Usage

```bash
minishell$ echo "hello world"
hello world

minishell$ export USER=42

minishell$ echo $USER
42

minishell$ ls | grep .c | wc -l

minishell$ cat << EOF
> line 1
> line 2
> EOF

minishell$ (echo "subshell") && echo "success" || echo "failed"
subshell
success
```
## Project Documentation

You can find and scroll through the journey we had using the link to our published notion page of this project.
We used Notion to oraganize and communicate the progress in this project.

- [Notion Page of Our Porject] - https://42wolfsburgberlin.notion.site/Minishell-adcb28bc1a2a433d8e1b231ab13dd8ce?pvs=143
  
### Resources
- [Pipes and Forks] — https://www.rozmichelle.com/pipes-forks-dups/
- [Shell Grammar] — https://pubs.opengroup.org/onlinepubs/9699919799/utilities/V3_chap02.html#tag_18_10
- [A Guide to Parsing: Algorithms and Terminology] — https://tomassetti.me/guide-parsing-algorithms-terminology/
- [Bison by MIT] — https://web.mit.edu/gnu/doc/html/bison_1.html
- [Make Your Own Shell] — https://www.cs.purdue.edu/homes/grr/SystemsProgrammingBook/Book/Chapter5-WritingYourOwnShell.pdf
- [GNU Bash manual] — https://www.gnu.org/software/bash/manual/
- [Subject] — 42school Subject 

### Inspirations
we were inspired by the architectural ideas of two repositories as well which are as follow below:
- [GitHub Repo, Parsing] — https://github.com/twagger/minishell
- [GitHub Source] — https://github.com/LeaYeh/minishell

## AI Usage

AI (Claude and ChatGPT) was used during the project for deepening the understanding of concepts as well as for debugging but it was not used to contribute more than that in the project.
