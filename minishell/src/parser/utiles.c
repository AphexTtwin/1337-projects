/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utiles.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 00:47:01 by modryouc          #+#    #+#             */
/*   Updated: 2025/08/27 23:22:08 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token_type	op_type_pipe(int *length)
{
	*length = 1;
	return (TOKEN_PIPE);
}

t_token_type	op_type_lt(const char *s, int *length)
{
	if (s[1] == '<')
	{
		*length = 2;
		return (TOKEN_HERE_DOC);
	}
	*length = 1;
	return (TOKEN_REDIRECT_IN);
}

t_token_type	op_type_gt(const char *s, int *length)
{
	if (s[1] == '>')
	{
		*length = 2;
		return (TOKEN_REDIRECT_APPEND);
	}
	*length = 1;
	return (TOKEN_REDIRECT_OUT);
}

int	validate_op_args(char *str, int *length)
{
	if (!str || !length)
	{
		if (length)
			*length = 0;
		return (0);
	}
	return (1);
}

t_token_type	get_operator_type(char *str, int *length)
{
	if (!validate_op_args(str, length))
		return (TOKEN_ERROR);
	if (str[0] == '|')
		return (op_type_pipe(length));
	if (str[0] == '<')
		return (op_type_lt((const char *)str, length));
	if (str[0] == '>')
		return (op_type_gt((const char *)str, length));
	*length = 1;
	return (TOKEN_ERROR);
}
