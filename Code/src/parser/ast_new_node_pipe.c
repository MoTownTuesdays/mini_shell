/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_new_node_pipe.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/20 13:06:37 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/17 17:28:01 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_ast	**pipeline_items_new(t_ast *left, t_ast *right, int *count,
					t_minishell *ms);

t_ast	*ast_new_pipeline(t_ast *left, t_ast *right, t_minishell *ms)
{
	t_ast	*node;

	node = create_ast_node(AST_PIPELINE, ms);
	node->s_pipeline.items = pipeline_items_new(left, right,
			&node->s_pipeline.count, ms);
	return (node);
}

static t_ast	**pipeline_items_new(t_ast *left, t_ast *right, int *count,
								t_minishell *ms)
{
	t_ast	**items;
	int		i;

	if (left->type == AST_PIPELINE)
	{
		*count = left->s_pipeline.count + 1;
		items = gc_malloc(sizeof(t_ast *) * (*count), ms);
		if (!items)
			return (NULL);
		i = -1;
		while (++i < left->s_pipeline.count)
			items[i] = left->s_pipeline.items[i];
		items[i] = right;
	}
	else
	{
		*count = 2;
		items = gc_malloc(sizeof(t_ast *) * 2, ms);
		if (!items)
			return (NULL);
		items[0] = left;
		items[1] = right;
	}
	return (items);
}
