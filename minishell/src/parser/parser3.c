/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 08:01:00 by modryouc          #+#    #+#             */
/*   Updated: 2025/08/28 00:21:27 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* handle unquoted char or expand $? */
int	pv_handle_unquoted_char(t_pv *s)
{
	if (s->val[s->i] == '$' && s->val[s->i + 1] == '?')
	{
		if (pv_append_exit_status(s) < 0)
			return (-1);
		return (0);
	}
	if (append_char(&s->res, &s->cap, &s->len, s->val[s->i]) < 0)
		return (-1);
	s->i++;
	return (0);
}

/* Build processed string: remove quotes and expand $? appropriately */
char	*process_token_value(const char *val)
{
	t_pv	s;
	int		rc;

	if (!val || !pv_init(&s, val))
		return (NULL);
	rc = 0;
	while (s.val[s.i] && rc == 0)
	{
		if (s.val[s.i] == '\'')
			rc = pv_handle_single(&s);
		else if (s.val[s.i] == '"')
		{
			rc = pv_handle_double(&s);
		}
		else
			rc = pv_handle_unquoted_char(&s);
	}
	if (rc)
	{
		pv_free(&s);
		return (NULL);
	}
	return (s.res);
}

/* add argument to command (process quotes and $? expansion) */
void	add_arg_to_command(t_command *cmd, char *arg, int *arg_index)
{
	char	*processed;

	processed = process_token_value(arg);
	if (!processed)
		processed = ft_strdup("");
	cmd->args[*arg_index] = processed;
	(*arg_index)++;
}

/* ---------- parse_single_command refactored helpers -------------- */

int	prepare_args_array(t_ps *s)
{
	int	arg_count;

	arg_count = count_args_in_command(s->tokens, s->start, s->end);
	if (arg_count > 0)
	{
		s->cmd->args = malloc(sizeof(char *) * (arg_count + 1));
		if (!s->cmd->args)
			return (0);
		s->cmd->args[arg_count] = NULL;
	}
	s->arg_index = 0;
	return (1);
}

void	handle_word_token(t_ps *s, int i)
{
	if (i > s->start && (s->tokens[i - 1].type == TOKEN_REDIRECT_IN
			|| s->tokens[i - 1].type == TOKEN_REDIRECT_OUT || s->tokens[i
				- 1].type == TOKEN_REDIRECT_APPEND || s->tokens[i
				- 1].type == TOKEN_HERE_DOC))
		return ;
	add_arg_to_command(s->cmd, s->tokens[i].value, &s->arg_index);
}
