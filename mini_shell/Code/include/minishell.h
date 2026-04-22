/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:10:45 by jkis              #+#    #+#             */
/*   Updated: 2026/04/20 15:14:18 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <sys/resource.h>
# include <unistd.h>
# include <fcntl.h>
# include <dirent.h>
# include <string.h>
# include <stdlib.h>
# include <termios.h>
# include <term.h>
# include <errno.h>
# include <stdarg.h>
# include <stdbool.h>
# include "defines.h"
# include "lexer.h"
# include "parser.h"
# include "garbage_collector.h"
# include "libft.h"
# include "ast.h"
# include "errors.h"
# include "semval.h"
# include "execution.h"
# include "expansion.h"

typedef struct s_var
{
	char			*name;
	char			*value;
	bool			is_exported;
	struct s_var	*next;
}	t_var;

typedef struct s_env
{
	char	*key;
	char	*value;
	t_env	*next;
}	t_env;

typedef struct s_minishell
{
	t_garbage	*garbage;
	char		*input;
	t_env		*envp;
	int			last_exit_status;
	int			running_flag;
	t_var		*var_assigns;
	bool		in_child;
	//int		stdin_backup;
	//int		stdout_backup;
	//t_token	*tokens;
}	t_minishell;


#endif
