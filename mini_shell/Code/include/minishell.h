/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:10:45 by jkis              #+#    #+#             */
/*   Updated: 2026/04/01 13:30:33 by mhamedin         ###   ########.fr       */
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


typedef struct s_var
{
	char			*name;
	char			*value;
	bool			is_exported;
	struct s_var	*next;
}	t_var;

typedef struct s_minishell
{
	t_garbage	*garbage;
	char		*input;
	char		**envp;
	int			last_status;
	int			running_flag;
	struct		t_var;
	//int		stdin_backup;
	//int		stdout_backup;
	//t_token	*tokens;
}	t_minishell;


#endif
