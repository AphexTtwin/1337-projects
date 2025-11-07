/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 07:59:41 by modryouc          #+#    #+#             */
/*   Updated: 2025/08/28 00:21:12 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* --------- process_token_value refactor (no goto, small helpers) -- */

int	pv_init(t_pv *s, const char *val)
{
	s->cap = ft_strlen(val) + 16;
	s->res = malloc(s->cap);
	if (!s->res)
		return (0);
	s->len = 0;
	s->res[0] = '\0';
	s->i = 0;
	s->val = val;
	return (1);
}

void	pv_free(t_pv *s)
{
	if (s->res)
		free(s->res);
}

/* append numeric exit status into result using ft_itoa */
int	pv_append_exit_status(t_pv *s)
{
	char	*num;
	int		rc;

	num = ft_itoa(get_exit_status());
	if (!num)
		return (-1);
	rc = append_str(&s->res, &s->cap, &s->len, num);
	free(num);
	if (rc < 0)
		return (-1);
	s->i += 2;
	return (0);
}

/* copy until closing single quote (literal copy) */
int	pv_handle_single(t_pv *s)
{
	s->i++;
	while (s->val[s->i] && s->val[s->i] != '\'')
	{
		if (append_char(&s->res, &s->cap, &s->len, s->val[s->i]) < 0)
			return (-1);
		s->i++;
	}
	if (s->val[s->i] == '\'')
		s->i++;
	return (0);
}

/* handle double-quoted: expand $? and copy chars */
int	pv_handle_double(t_pv *s)
{
	while (s->val[++(s->i)] && s->val[s->i] != '"')
	{
		if (s->val[s->i] == '$' && s->val[s->i + 1] == '?')
		{
			if (pv_append_exit_status(s) < 0)
				return (-1);
			continue ;
		}
		if (append_char(&s->res, &s->cap, &s->len, s->val[s->i]) < 0)
			return (-1);
	}
	if (s->val[s->i] == '"')
		s->i++;
	return (0);
}
