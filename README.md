# 🐚 Minishell - A Small Shell Implementation

Minishell is a minimalist Unix shell project developed as part of the 42 curriculum. It replicates core functionalities of Bash, focusing on process management, file descriptor manipulation, and lexical parsing.

## 🚀 Features

- **Interactive Prompt:** Responsive shell prompt with history support (using `readline`).
- **Command Execution:** Executes system binaries (searched via `PATH`) and local executables.
- **Pipes (`|`):** Supports piping the output of one command into the input of the next.
- **Redirections:**
  - `<` (Input redirection)
  - `>` (Output redirection)
  - `>>` (Append output redirection)
  - `<<` (Heredoc - support for multi-line input with variable expansion).
- **Environment Variables:** Handles expansion of `$VAR` and the special `$?` exit status variable.
- **Builtin Commands:**
  - `echo` (with `-n` option)
  - `cd` (relative or absolute paths)
  - `pwd`
  - `export`
  - `unset`
  - `env`
  - `exit`
- **Signal Handling:**
  - `Ctrl-C`: Displays a new prompt on a clear line.
  - `Ctrl-D`: Exits the shell (EOF).
  - `Ctrl-\`: Does nothing in the main prompt.
- **Quote Management:** Handles single (`'`) and double (`"`) quotes, correctly interpreting literal strings versus variable expansion.
- **Multi-line Input:** Automatically prompts for additional input if quotes are left unclosed.

---

## 🛠️ Build & Usage

### Prerequisites
- `gcc` or `cc`
- `make`
- `readline` library (Standard on Linux; on macOS, install via Homebrew: `brew install readline`).

### Compilation
Build the project using the provided `Makefile`:

```bash
# Build the executable and all internal libraries (libft, ft_printf, gnl)
make

# Build with debug information (Valgrind support)
make debug
```

### Running the Shell
```bash
./minishell
```

---

## 🧪 Common Tests

To ensure the shell is robust, you can run the following test cases:

### 1. Simple Commands & Path
```bash
ls -la
/bin/echo Hello World
cat include/minishell.h
```

### 2. Redirections
```bash
ls -l > out.txt       # Redirect to file
cat < out.txt         # Read from file
echo "Append" >> out.txt
```

### 3. Pipes
```bash
ls -l | grep "minishell" | wc -l
cat /etc/passwd | head -n 5 | tail -n 1
```

### 4. Quoting & Variables
```bash
echo "$USER"
echo '$USER'          # Should print literal $USER
echo "'$USER'"        # Should expand inside single quotes if wrapped in double
export MYVAR=42
echo $MYVAR
```

### 5. Heredoc
```bash
cat << EOF
This is a test
With multiple lines
EOF
```

### 6. Exit Status
```bash
ls non_existent_file
echo $?               # Should be non-zero
```

---

## 🏗️ Architectural Analysis

### 1. Singleton State Management
The project uses a static singleton pattern (`t_shell *shell(void)`) to manage the global state. 
- **Reason:** This design choice allows different modules (Parser, Executor, Builtins) to access shared state (like environment variables, child PIDs, and exit status) without the complexity of passing a state pointer through every function call. It balances the need for global access with the encapsulation of the shell's data structures.

### 2. Custom Environment Management (`t_export`)
Instead of directly manipulating the `char **envp` array, Minishell uses a custom `t_export` structure with separate arrays for labels and values.
- **Reason:** Standard environment arrays are difficult to resize and search. Decoupling keys from values makes implementing `export` and `unset` much more efficient and less prone to memory errors, as the shell can easily reallocate or modify individual components of the environment.

### 3. Priority-Based Execution
The execution logic (`get_highest_priority`) identifies operators (pipes, redirects) before executing standard commands.
- **Reason:** Shell execution is fundamentally tree-like (or stack-like). By identifying operators first, the shell can set up the necessary file descriptor plumbing (pipes and file redirections) *before* the child process is forked and `execve` is called, ensuring that the command's input and output are correctly wired from the start.

### 4. Interactive Quote Handling
The prompt logic includes a recursive/iterative check for unclosed quotes (`handle_quote`).
- **Reason:** This mimics the behavior of modern shells (like Bash or Zsh) where a user can enter complex, multi-line commands. It improves the user experience by not immediately failing on a missing quote and instead allowing the user to complete their input.

---

## 🧠 Low-Level Concepts Learned

- **Process Lifecycle:** Deep understanding of `fork()`, `execve()`, and `waitpid()`. Learning how to manage multiple child processes simultaneously and retrieve their exit codes.
- **File Descriptor Plumbing:** Mastering `dup2()` and `pipe()` to redirect standard streams (STDIN/STDOUT). Understanding how file descriptors are inherited by child processes.
- **Signal Management:** Handling asynchronous events with `sigaction` or `signal`. Learning how to gracefully interrupt processes without crashing the main shell loop.
- **Lexical Analysis:** Implementing a tokenizer that handles complex rules like quoting, escape characters, and variable expansion. This requires a robust state machine or recursive descent approach.
- **Memory Management:** In a long-running process like a shell, memory leaks are critical. This project reinforces strict allocation/deallocation patterns, especially after each command cycle.
- **Input/Output Buffering:** Interfacing with `readline` and handling EOF (End-of-File) conditions correctly.

---

Developed as a 42 Project. 🚀
