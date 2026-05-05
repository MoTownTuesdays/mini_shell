/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:10:45 by jkis              #+#    #+#             */
/*   Updated: 2026/05/05 16:59:44 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "defines.h"
# include "lexer.h"
# include "parser.h"
# include "expansion.h"
# include "builtins.h"
# include "execution.h"
# include "garbage_collector.h"
# include "signals.h"
# include "errors.h"
# include "libft.h"

volatile sig_atomic_t g_signal;


// assigmnet variable holder struct
typedef struct s_var
{
	char			*name;
	char			*value;
	bool			is_exported;
	struct s_var	*next;
}	t_var;

// enviroment for minishell
typedef struct s_env
{
	char			*key;
	char			*value;
	int				is_set;
	struct s_env	*next;
}	t_env;

// main minishell struct
typedef struct s_minishell
{
	t_garbage	*garbage;
	char		*input;
	t_env		*env_list;
	t_env		*last;
	char		**env_array;
	int			last_exit_status;
	int			running_flag;
	t_var		*var_assigns;
	t_var		*last_var;
	bool		in_child;
	//int		stdin_backup;
	//int		stdout_backup;
	//t_token	*tokens;
}	t_minishell;

int		extract_env_var(char *env, char **key, char **value);
int		copy_env(t_minishell *minishell, char **envp);
int		add_env_var(t_minishell *minishell, char *key, char *value, int is_set);
int		update_env_var(t_minishell *minishell, char *key, char *new_val);
int		remove_env_var(t_minishell *minishell, char *key);
int		get_shlvl(t_minishell *minishell, int *found);
int		ft_shlvl(t_minishell *minishell);
void	init_ms(t_minishell *ms, char **envp);
void	get_input(t_minishell *ms);
void	ms_cleanup(t_minishell *ms);
void	clear_env(t_minishell *ms);
void	free_env_node(void *node);
void	free_var_node(void *node);
void	free_array(char **arr);

#endif
