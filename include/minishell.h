/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lualbuqu <lualbuqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 12:40:19 by lualbuqu          #+#    #+#             */
/*   Updated: 2025/11/22 14:15:12 by lualbuqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

#include "structures.h"
#include "utils.h"

/* __       __   ______   ______  __    __
|  \     /  \ /      \ |      \|  \  |  \
| $$\   /  $$|  $$$$$$\ \$$$$$$| $$\ | $$
| $$$\ /  $$$| $$__| $$  | $$  | $$$\| $$
| $$$$\  $$$$| $$    $$  | $$  | $$$$\ $$
| $$\$$ $$ $$| $$$$$$$$  | $$  | $$\$$ $$
| $$ \$$$| $$| $$  | $$ _| $$_ | $$ \$$$$
| $$  \$ | $$| $$  | $$|   $$ \| $$  \$$$
 \$$      \$$ \$$   \$$ \$$$$$$ \$$   \$$*/

t_shell *shell(void);
char *display_prompt(char *line);

/*  ______  __    __  ______  ________
|      \|  \  |  \|      \|        \
 \$$$$$$| $$\ | $$ \$$$$$$ \$$$$$$$$
  | $$  | $$$\| $$  | $$     | $$
  | $$  | $$$$\ $$  | $$     | $$
  | $$  | $$\$$ $$  | $$     | $$
 _| $$_ | $$ \$$$$ _| $$_    | $$
|   $$ \| $$  \$$$|   $$ \   | $$
 \$$$$$$ \$$   \$$ \$$$$$$    \$$*/

void	init_shell(char **env);
t_export *init_export(char **env);

/*  _______    ______   _______    ______   ______  __    __   ______
|       \  /      \ |       \  /      \ |      \|  \  |  \ /      \
| $$$$$$$\|  $$$$$$\| $$$$$$$\|  $$$$$$\ \$$$$$$| $$\ | $$|  $$$$$$\
| $$__/ $$| $$__| $$| $$__| $$| $$___\$$  | $$  | $$$\| $$| $$ __\$$
| $$    $$| $$    $$| $$    $$ \$$    \   | $$  | $$$$\ $$| $$|    \
| $$$$$$$ | $$$$$$$$| $$$$$$$\ _\$$$$$$\  | $$  | $$\$$ $$| $$ \$$$$
| $$      | $$  | $$| $$  | $$|  \__| $$ _| $$_ | $$ \$$$$| $$__| $$
| $$      | $$  | $$| $$  | $$ \$$    $$|   $$ \| $$  \$$$ \$$    $$
 \$$       \$$   \$$ \$$   \$$  \$$$$$$  \$$$$$$ \$$   \$$  \$$$$$$*/

// MAIN PART
void  parser(char *input);

// SETTING TOKENS
t_lex *process_token_lst(t_token **lst, t_token **new_node, char *input, t_lex *parse_state);
int is_builtin(char *str);
int is_redirect(char *str);
int is_pipe(char *str);
int is_special(char *str);
int set_type(int idx);
t_lex *tokenize_next(t_token **lst, t_token **newNode, char *input, t_lex *pState);
void dollar_tokens(char **content, char *input, t_lex *pState);
void	store_tokens(t_token *lst, size_t i);

/*  ________  __    __  ________   ______
|        \|  \  |  \|        \ /      \
| $$$$$$$$| $$  | $$| $$$$$$$$|  $$$$$$\
| $$__     \$$\/  $$| $$__    | $$   \$$
| $$  \     >$$  $$ | $$  \   | $$
| $$$$$    /  $$$$\ | $$$$$   | $$   __
| $$_____ |  $$ \$$\| $$_____ | $$__/  \
| $$     \| $$  | $$| $$     \ \$$    $$
 \$$$$$$$$ \$$   \$$ \$$$$$$$$  \$$$$$$*/

  void	execute(char **input, int infile, int outfile);
  void update(char *command);
  void run_command(char **input, int infile, int outfile);
  void  execute_commands(char *line);
  int execute_builtin(int index);
  int check_executable(const char *command, int flag);
  char *get_value(char *var_label);


// pid
void    add_child_pid(pid_t pid);
int create_child_process(void);
void    wait_for_children(void);
void	remove_single_entry(int index);
char *get_command_path(char *command);

// REDIR
int handle_redirect_in(char *input);
int handle_append(char *input);
int handle_redirect_out(char *input);
int handle_redirect(int i);

char *expand_heredoc_vars(const char *line);
int	handle_heredoc(char *delimiter, int fd[2], int is_quoted);


/*  _______   __    __  ______  __     ________  ______  __    __   ______
|       \ |  \  |  \|      \|  \   |        \|      \|  \  |  \ /      \
| $$$$$$$\| $$  | $$ \$$$$$$| $$    \$$$$$$$$ \$$$$$$| $$\ | $$|  $$$$$$\
| $$__/ $$| $$  | $$  | $$  | $$      | $$     | $$  | $$$\| $$| $$___\$$
| $$    $$| $$  | $$  | $$  | $$      | $$     | $$  | $$$$\ $$ \$$    \
| $$$$$$$\| $$  | $$  | $$  | $$      | $$     | $$  | $$\$$ $$ _\$$$$$$\
| $$__/ $$| $$__/ $$ _| $$_ | $$_____ | $$    _| $$_ | $$ \$$$$|  \__| $$
| $$    $$ \$$    $$|   $$ \| $$     \| $$   |   $$ \| $$  \$$$ \$$    $$
 \$$$$$$$   \$$$$$$  \$$$$$$ \$$$$$$$$ \$$    \$$$$$$ \$$   \$$  \$$$$$$*/

  int builtins(char **input);
  int builtin_echo(int index);
  int builtin_cd(int index);
  int builtin_pwd(int index);
  int builtin_export(int index);
  int builtin_unset(int index);
  int builtin_env(int index);
  int builtin_exit(int index);
  int (*builtin_arr(char *str))(int index);

/*  _______  ______  _______   ________   ______
|       \|      \|       \ |        \ /      \
| $$$$$$$\\$$$$$$| $$$$$$$\| $$$$$$$$|  $$$$$$\
| $$__/ $$ | $$  | $$__/ $$| $$__    | $$___\$$
| $$    $$ | $$  | $$    $$| $$  \    \$$    \
| $$$$$$$  | $$  | $$$$$$$ | $$$$$    _\$$$$$$\
| $$      _| $$_ | $$      | $$_____ |  \__| $$
| $$     |   $$ \| $$      | $$     \ \$$    $$
 \$$      \$$$$$$ \$$       \$$$$$$$$  \$$$$$$*/
int pipe_handler(int index);
void  reset_fd(void);

/*  ________  __    __  _______    ______   _______  ________
|        \|  \  |  \|       \  /      \ |       \|        \
| $$$$$$$$| $$  | $$| $$$$$$$\|  $$$$$$\| $$$$$$$\\$$$$$$$$
| $$__     \$$\/  $$| $$__/ $$| $$  | $$| $$__| $$  | $$
| $$  \     >$$  $$ | $$    $$| $$  | $$| $$    $$  | $$
| $$$$$    /  $$$$\ | $$$$$$$ | $$  | $$| $$$$$$$\  | $$
| $$_____ |  $$ \$$\| $$      | $$__/ $$| $$  | $$  | $$
| $$     \| $$  | $$| $$       \$$    $$| $$  | $$  | $$
 \$$$$$$$$ \$$   \$$ \$$        \$$$$$$  \$$   \$$   \$$*/

// FALLBACK AND EDGE CASES
void  exp_fallback(void);
void  update_shell_level(char **envp);

// DEFAULT
bool var_exists(const char *label);
char *get_variable(const char *label);
t_export *create_variable(t_export *variables, char *lable, char *value);
t_export *add_variable(char *variable_to_add);
char **env(void);

/*  ________  _______   _______    ______   _______
|        \|       \ |       \  /      \ |       \
| $$$$$$$$| $$$$$$$\| $$$$$$$\|  $$$$$$\| $$$$$$$\
| $$__    | $$__| $$| $$__| $$| $$  | $$| $$__| $$
| $$  \   | $$    $$| $$    $$| $$  | $$| $$    $$
| $$$$$   | $$$$$$$\| $$$$$$$\| $$  | $$| $$$$$$$\
| $$_____ | $$  | $$| $$  | $$| $$__/ $$| $$  | $$
| $$     \| $$  | $$| $$  | $$ \$$    $$| $$  | $$
 \$$$$$$$$ \$$   \$$ \$$   \$$  \$$$$$$  \$$   \$$*/

void  error_exit(char *error, int status);
void	print_exit_status(char *line);
int check_syntax_errors(void);

/*   ______   __        ________   ______   __    __  __    __  _______
 /      \ |  \      |        \ /      \ |  \  |  \|  \  |  \|       \
|  $$$$$$\| $$      | $$$$$$$$|  $$$$$$\| $$\ | $$| $$  | $$| $$$$$$$\
| $$   \$$| $$      | $$__    | $$__| $$| $$$\| $$| $$  | $$| $$__/ $$
| $$      | $$      | $$  \   | $$    $$| $$$$\ $$| $$  | $$| $$    $$
| $$   __ | $$      | $$$$$   | $$$$$$$$| $$\$$ $$| $$  | $$| $$$$$$$
| $$__/  \| $$_____ | $$_____ | $$  | $$| $$ \$$$$| $$__/ $$| $$
 \$$    $$| $$     \| $$     \| $$  | $$| $$  \$$$ \$$    $$| $$
  \$$$$$$  \$$$$$$$$ \$$$$$$$$ \$$   \$$ \$$   \$$  \$$$$$$  \$$*/

char *free_fail(char **env, char **args, char *path);
void free_token_list(t_token *lst);
void    free_child_pids(void);
void    *free_export(t_export *exp);
void  remove_variable(char *label);
void    clean_exit(int exit_status);
void	cleanup_resources(void);

/*   ______   ______   ______   __    __   ______   __        ______
 /      \ |      \ /      \ |  \  |  \ /      \ |  \      /      \
|  $$$$$$\ \$$$$$$|  $$$$$$\| $$\ | $$|  $$$$$$\| $$     |  $$$$$$\
| $$___\$$  | $$  | $$ __\$$| $$$\| $$| $$__| $$| $$     | $$___\$$
 \$$    \   | $$  | $$|    \| $$$$\ $$| $$    $$| $$      \$$    \
 _\$$$$$$\  | $$  | $$ \$$$$| $$\$$ $$| $$$$$$$$| $$      _\$$$$$$\
|  \__| $$ _| $$_ | $$__| $$| $$ \$$$$| $$  | $$| $$_____|  \__| $$
 \$$    $$|   $$ \ \$$    $$| $$  \$$$| $$  | $$| $$     \\$$    $$
  \$$$$$$  \$$$$$$  \$$$$$$  \$$   \$$ \$$   \$$ \$$$$$$$$ \$$$$$$*/
void	sigint_handler(int signal);

/*  __    __  ________  ______  __        ______
|  \  |  \|        \|      \|  \      /      \
| $$  | $$ \$$$$$$$$ \$$$$$$| $$     |  $$$$$$\
| $$  | $$   | $$     | $$  | $$     | $$___\$$
| $$  | $$   | $$     | $$  | $$      \$$    \
| $$  | $$   | $$     | $$  | $$      _\$$$$$$\
| $$__/ $$   | $$    _| $$_ | $$_____|  \__| $$
 \$$    $$   | $$   |   $$ \| $$     \\$$    $$
  \$$$$$$     \$$    \$$$$$$ \$$$$$$$$ \$$$$$$*/

  void  split_shell_lst(char *input);
  int sh_lstsize(t_token *lst);
  t_token	*sh_lstlast(t_token *lst);
  void	sh_lstadd_back(t_token **lst, t_token *new);
  t_token *sh_lstnew(void *content, int quoted);
  void	sh_lstclear(t_token **lst, void (*del)(void*));
  void  sh_lstdelone(t_token *lst, void (*del)(void*));
  char *strjoin_char(char *str, char c, int flag);
  void  add_operator(t_token **lst, char *operator_str, t_lex *parse_state);
  int word_size(char *str);
  void  quote_state(char *input, t_lex *state);
  int dollar_sign_lst(char **current, char *input, t_lex *pState);
  char **duplicate_array(int start_index);
  char **append_to_array(char **array, size_t arraylen, char *str, int flag);
  void	remove_two_entries(int i, int j);

  #endif
