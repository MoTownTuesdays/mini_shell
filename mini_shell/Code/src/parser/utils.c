/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 19:38:31 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/28 15:54:17 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_input_size(t_token *input)
{
	int	size;

	size = 0;
	while (input)
	{
		size++;
		input = input->next;
	}
	return (size);
}

void	redir_add_back(t_ast_redir **list, t_ast_redir *new)
{
	t_ast_redir	*tmp;

	if (!list || !new)
		return ;
	if (!*list)
	{
		*list = new;
		return ;
	}
	tmp = *list;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

int	(*init_prs_mtrx(void))[PM_COLS]
{
	static int	prs_mtrx[PM_ROWS][PM_COLS] = PARSING_MATRIX;

	return (prs_mtrx);
}

t_stack	*init_stack(unsigned int capacity)
{
	t_stack	*prs_st;

	prs_st = (t_stack *)malloc(sizeof(t_stack));
	if (!prs_st)
		return (NULL);
	prs_st->capacity = capacity;
	prs_st->states = malloc(prs_st->capacity * sizeof(int));
	prs_st->values = malloc(prs_st->capacity * sizeof(t_semval));
	// i think there must be more freeing clause here
	if (!prs_st->states || !prs_st->values)
	{
		free(prs_st->states);
		free(prs_st->values);
		free(prs_st);
		return (NULL);
	}
	ft_bzero(prs_st->states, sizeof(int) * capacity);
	ft_bzero(prs_st->values, sizeof(t_semval) * capacity);
	prs_st->states[0] = 0; // zero is intial state that automaton starts with
	prs_st->values[0] = sem_none();
	prs_st->look_tk = sem_none();
	prs_st->size = 1;
	return (prs_st);
}
