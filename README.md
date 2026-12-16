# Minishell

> A minimal Unix shell written in C from scratch — a [42](https://42.fr/) curriculum project by **mhamedin** & **jkis**.

**Minishell** is a simplified but fully functional Unix shell, inspired by `bash`. It was built to gain a deep understanding of how shells interact with the operating system — from tokenising raw input all the way to forking processes and executing commands.

The subject required **C89** compliance and a **leak-free, fd-leak-free** program (apart from what `readline` itself allocates). We used **Valgrind** to enforce this; the exact flags can be seen in the [Makefile](/Code/Makefile).

---

## Table of contents

- [Features](#features)
- [Architecture](#architecture)
- [Project breakdown](#project-breakdown)
- [Implementation deep-dive](#implementation-deep-dive)
- [Getting started](#getting-started)
- [Exit codes](#exit-codes)
- [Resources](#resources)
- [Inspirations](#inspirations)
- [Documentation](#documentation)
- [Authors](#authors)
- [AI usage](#ai-usage)

---

## Features

| Category | Feature |
| --- | --- |
| **Input** | Interactive prompt with `readline` command history |
| **Execution** | Command execution via `PATH` resolution, absolute and relative paths |
| **Pipelines** | Command chaining with `\|` |
| **Redirections** | Input `<`, output `>`, append `>>`, and heredoc `<<` |
| **Expansion** | Environment variables `$VAR` and `$?` (last exit status) |
| **Quoting** | Single quotes `'` suppress all interpretation; double quotes `"` allow `$` expansion |
| **Signals** | `Ctrl+C`, `Ctrl+D`, `Ctrl+\` |
| **Builtins** | `echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit` |
| **Subshells** | Command grouping with `( )` |
| **Logic** | `&&` (AND) and `\|\|` (OR) with correct precedence |
| **Globbing** | Wildcards in the current working directory `*` |

---

## Architecture

``` text
Input → Lexer → Parser → Expander → Executor → Output
```

| Stage | Responsibility |
| --- | --- |
| **Lexer** | Tokenises raw input into meaningful units (words, operators, redirections) |
| **Parser** | Builds an Abstract Syntax Tree (AST) from the token stream(bottom-up) |
| **Expander** | Traverses the AST, expands where needed and removes quotes |
| **Executor** | Traverses the AST, forks child processes, sets up pipes/redirections, calls `execve` |

### AST node types

Execution is recursive: the executor walks the tree until every node has run.

| Node | Meaning |
| --- | --- |
| `AST_CMD` | A simple command (argv + assignments + redirections) |
| `AST_PIPELINE` | A list of `AST_CMD` stages joined by pipes |
| `AST_SUBSHELL` | A `( )` group wrapping one child sub-tree |
| `AST_AND` / `AST_OR` | `&&` / `\|\|` logical operators |

The key data structures:

```c
typedef struct s_text_word { char *value; t_quote_type quote_type; }  t_word;
typedef struct s_ast_cmd  { t_word **cmd_argv; t_word **assign; t_ast_redir *redirs; } t_cmd;
typedef struct s_exec_cmd { char **argv; char **assign; t_ast_redir *redirs; }      t_exec_cmd;
```

A central `t_shell` struct keeps global state: the environment, the last exit status, a running/exit flag, saved stdio backups, shell variables and signal status.

---

## Project breakdown

The work was tracked in Notion as a set of **topics**, each broken down into **tasks**. This is the full map:

| Topic | Tasks |
| --- | --- |
| [**Lexing**](#lexing) | set up readline · different types of tokens · quote handling · memory management |
| [**Parsing**](#parsing) | Writing grammar · Parsing table · Parsing matrix construction · Parsing tracer · Building the AST |
| [**Executing**](#executing) | Define `t_shell` · Command prep for execution · Executing simple commands · Integrating signals · Adding heredoc · Adding redirection · Adding pipelines · Adding subshells · Adding `&&` / `\|\|` |
| [**Expanding**](#expanding) | Parameter expansion · Glob expansion |
| [**Error handling**](#error-handling) | `ms_error` function |
| [**Memory**](#memory-management) | Garbage collector (arenas) |

---

## Implementation deep-dive

> **Jump to:** [Lexing](#lexing) · [Parsing](#parsing) · [Expanding](#expanding) · [Executing](#executing) · [Error handling](#error-handling) · [Memory management](#memory-management)

---

### Lexing

The lexer produces a stream of tokens, each carrying a type (an `enum`) and a value.

| Token | Symbol | Value |
| --- | --- | --- |
| `WORD` | — | `0` |
| `ASSIGNMENT_WORD` | `=` | `1` |
| `IN_REDIR` | `<` | `2` |
| `OUT_REDIR` | `>` | `3` |
| `PIPE` | `\|` | `4` |
| `HERE_DOC` | `<<` | `5` |
| `APPEND` | `>>` | `6` |
| `AND_IF` | `&&` | `7` |
| `OR_IF` | `\|\|` | `8` |
| `L_PAREN` / `R_PAREN` | `(` / `)` | `9` / `10` |

Quoting is resolved at this stage: the content of a quoted section becomes a single `WORD` that **keeps** its quote information for the expander. Unclosed quotes are a syntax error.

---

> **Jump to:** [Lexing](#lexing) · [Parsing](#parsing) · [Expanding](#expanding) · [Executing](#executing) · [Error handling](#error-handling) · [Memory management](#memory-management)

### Parsing

The parser turns the token stream into an AST, handling precedence and `( )` subshells.

1. Write a Bison grammar file (`grammar.y`) that captures (a subset of) the Bash grammars that was needed of us by the subject.
2. we Used Bison to produce a state table (`grammar.output`).
3. Then we built our own parsing table from it that lives in the parsing_matrix.mk file.
4. Our LR bottom-up parser with three aligned stacks — one for parser states, one for `t_ast` nodes and one `t_semval`— performing **shift / reduce / goto / accept** actions.
5. Reductions call `ast_new_*` to build nodes.

The reason to use grammer rules and bison was that at a future point we could expand the grammer rules to contain more of the Bash grammer rules and there is also a 42 project
in the advanced curriculum called `42sh` which can be built on top of this skeleton.

---

> **Jump to:** [Lexing](#lexing) · [Parsing](#parsing) · [Expanding](#expanding) · [Executing](#executing) · [Error handling](#error-handling) · [Memory management](#memory-management)

### Expanding

Expansion happens **after** parsing, in Bash's documented order:

1. Parameter expansion
2. Command substitution
3. Arithmetic expansion
4. Field splitting
5. Wildcard (glob) expansion (unless is subshells)
6. Quote removal

Quote-type behaviour:

| Quote type | Expand | Split |
| --- | --- | --- |
| `NONE` | ✅ | ✅ |
| `DOUBLE` | ✅ | ❌ |
| `SINGLE` | ❌ | ❌ |
| `MIXED` | depends on the scanner | — |

Glob expansion uses `opendir` / `readdir` / `closedir`, masking the `*` and recursively matching against filenames in the current directory. In redirection targets it must match exactly one file, otherwise `bash`-like *ambiguous redirection* is reported.

---

> **Jump to:** [Lexing](#lexing) · [Parsing](#parsing) · [Expanding](#expanding) · [Executing](#executing) · [Error handling](#error-handling) · [Memory management](#memory-management)

### Executing

Execution is **recursive** and runs in this order:

1. Use the prepared `t_exec_cmd` from the command-prep stage.
2. If the command is a builtin: run it **in the parent** when standalone, or **in a child** when inside a pipeline/subshell.
3. Otherwise: `fork`, apply redirections, then `execve`.

Rules we had to be careful about:

- **Builtins that mutate the shell** (`cd`, `export`, `unset`, `exit`) don't affect the parent when run in a subshell/child.
- A command node may be **assignments only** or **redirections only** (no program name) — still valid.
- **Pipelines**: one child per stage, pipes connected, builtins run in children; the final status is the last command's status.
- **Subshells always fork**: `fork → child runs the ( ) body → child exits with its status → parent waits`.
- **Heredocs** are prepared *before* execution: lines are collected until the delimiter and stored in a pipe or temporary file, then treated as ordinary stdin redirection.
- **Redirections** are applied in order: for children, before `execve`; for parent builtins, stdio is saved → redirections applied → builtin run → stdio restored.
- **Signals** need different behaviour for the interactive prompt, heredoc reading, and child processes.

### Error handling

`ms_error()` only **prints** a message — it neither returns a value nor exits. After calling it, each module returns the appropriate exit code, which propagates up and is finally assigned to `ms->last_exit_code`.

### Memory management

Instead of scattered `malloc`/`free` phrases we use a garbage collector. we keep linked lists of every allocation and every opened file descriptor. A custom `malloc` wrapper allocates, checks for errors, and registers the pointer, so freeing/closing is a single walk of the lists whenever is needed.

---

> **Jump to:** [Table of contents](#table-of-contents)

## Getting started

### Prerequisites

- GCC or Clang
- GNU Make
- The `readline` library (the appropriate flag is set in the makefile for macOS)

### Build

```bash
git clone https://github.com/MoTownTuesdays/mini_shell.git
cd Code/
make
```

| Target | Effect |
| --- | --- |
| `make` | Build the shell |
| `make re` | Rebuild from scratch |
| `make clean` | Remove object files |
| `make fclean` | Remove all generated files |
| `make valgrind` | Run the shell under Valgrind with the project's flags |

### Run

```bash
./minishell
```

---

## Exit codes

`$?` holds the exit status of the last command. The codes relevant to this shell:

| Code | Meaning |
| --- | --- |
| `0` | Success |
| `1` | General error |
| `2` | Syntax error / misuse of shell builtins |
| `126` | Command found but not executable |
| `127` | Command not found |
| `130` | Terminated by `Ctrl+C` (128 + `SIGINT`) |
| `131` | Terminated by `Ctrl+\` (128 + `SIGQUIT`) |

> A process killed by a signal exits with `128 + signal number` — e.g. `Ctrl+C` (`SIGINT`) → `130`, and `Ctrl+\` (`SIGQUIT`) → `131`.

---

> **Jump to:** [Table of contents](#table-of-contents)

## Resources

| Resource | Category | Link |
| --- | --- | --- |
| Pipes & Forks | Website | [rozmichelle.com](https://www.rozmichelle.com/pipes-forks-dups/) |
| Shell Grammar | Website | [pubs.opengroup.org](https://pubs.opengroup.org/onlinepubs/9699919799/utilities/V3_chap02.html#tag_18_10) |
| A Guide to Parsing | Website | [tomassetti.me](https://tomassetti.me/guide-parsing-algorithms-terminology/) |
| Bison by MIT | Website | [web.mit.edu](https://web.mit.edu/gnu/doc/html/bison_1.html) |
| Make Your Own Shell | Book (PDF) | [cs.purdue.edu](https://www.cs.purdue.edu/homes/grr/SystemsProgrammingBook/Book/Chapter5-WritingYourOwnShell.pdf) |
| GNU Bash manual | Manual | [gnu.org](https://www.gnu.org/software/bash/manual/) |
| 42 Subject | PDF | 42 school subject |

---

## Inspirations

We took some architectural ideas about using bison and grammer rules from these two repositories:

- [twagger/minishell](https://github.com/twagger/minishell) — parsing
- [LeaYeh/minishell](https://github.com/LeaYeh/minishell) — general source

---

## Documentation

Our full journey — planning, task breakdown and progress tracking — lives on this public Notion page:

- 📝 [Minishell — Notion page](https://42berlin.notion.site/Mini-Shell-2d5937251cae81fa969efac6d207443a)

---

## Authors

- **mhamedin**
- **jkis**

---

## AI usage

Claude and ChatGPT were used during the project to deepen our understanding of concepts and to help with debugging — but not beyond that. No code was generated by AI since the point
of this project was educational.
