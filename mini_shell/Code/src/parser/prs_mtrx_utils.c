/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prs_mtrx_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 13:37:07 by mhamedin          #+#    #+#             */
/*   Updated: 2026/03/11 16:59:03 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	**init_prs_mtrx(int parsing_matrix[PM_ROWS][PM_COLS])
{
	int	prs_mtrx[PM_ROWS][PM_COLS];
	int	rows;
	int	cols;

	parsing_matrix[PM_ROWS][PM_COLS] = PARSING_MATRIX;
	rows = 0;
	while (rows < PM_ROWS)
	{
		cols = 0;
		while (cols < PM_COLS)
		{
			prs_mtrx[rows][cols] = parsing_matrix[rows][cols];
			cols++;
		}
		rows++;
	}
	return (prs_mtrx);
}
int	get_row(int **prs_mtrx, int element, int state)
{
	int	row;

	row = 0;
	while (row < PM_ROWS)
	{
		if (prs_mtrx[row][PM_STATE] == state &&
			 prs_mtrx[row][PM_ELEMENT] == element)
			return (row);
		row++;
	}
	return(-1);

}
