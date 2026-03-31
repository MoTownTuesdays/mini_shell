/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkis <jkis@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:34:59 by jkis              #+#    #+#             */
/*   Updated: 2026/02/11 18:35:11 by jkis             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

/*	after exit (5.)
	"cd with only a relative or absolute path"
	use chdir()? also opendir readdir, closedir 

	cd changes the cwd of your shell process itself, not a child. This is why it must be a builtin — a child process can't change the parent's directory.
After a successful cd, you need to update PWD and OLDPWD in your environment. OLDPWD gets the old value of PWD, then PWD gets the new path.
cd with no arguments should go to HOME. Check your env for it; error if it's unset.
The path you store in PWD should be the logical path (what the user typed, resolved), not necessarily the fully resolved symlink path — bash doesn't resolve symlinks in PWD automatically.
	*/