/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 12:48:17 by mhamedin          #+#    #+#             */
/*   Updated: 2026/04/01 13:32:35 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sh_expand(t_ast *parsed_input)
{
	int	i;

	i = 0;
	if (parsed_input->type == AST_AND || parsed_input->type == AST_OR)
	{
		sh_expand(parsed_input->and_or.left);
		sh_expand(parsed_input->and_or.right);
	}
	if (parsed_input->type == AST_PIPELINE)
		while(parsed_input->pipeline.count > i)
			sh_expand(parsed_input->pipeline.items[i++]);
	if (parsed_input->type == AST_SUBSHELL)
	{
		sh_expand(parsed_input->subshell.child);
		expand_redirs(parsed_input->subshell.redirs);
	}
	if (parsed_input->type == AST_CMD)
		expand_cmd(parsed_input->cmd);
}

void	expand_cmd(t_cmd cmd)
{
	
}
void	expand_redirs(t_ast_redir *redir)
{

}
