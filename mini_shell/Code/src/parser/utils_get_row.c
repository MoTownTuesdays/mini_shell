/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_get_row.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 15:54:00 by mhamedin          #+#    #+#             */
/*   Updated: 2026/05/07 16:48:32 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_exact_row(const int (*prs_mtrx)[PM_COLS], t_pm_elm element, int state)
{
	int	row;

	if (state < 0)
		return (FAIL);
	row = 0;
	while (row < PM_ROWS)
	{
		if (prs_mtrx[row][PM_STATE] == state
			&& prs_mtrx[row][PM_ELEMENT] == element)
			return (row);
		row++;
	}
	return (FAIL);
}

int	get_action_row(const int (*prs_mtrx)[PM_COLS], t_pm_elm element, int state)
{
	int	row;

	row = get_exact_row(prs_mtrx, element, state);
	if (row != FAIL)
		return (row);
	return (get_exact_row(prs_mtrx, PM_NOTHING, state));
}
