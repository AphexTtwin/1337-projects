/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser4.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 08:02:36 by modryouc          #+#    #+#             */
/*   Updated: 2025/08/27 23:44:01 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	handle_redir_token(t_ps *s, int i)
{
	t_redir			*redir;
	t_redir_type	rt;

	if (i + 1 < s->end && s->tokens[i + 1].type == TOKEN_WORD)
	{
		rt = token_to_redir_type(s->tokens[i].type);
		redir = create_redirection(rt, s->tokens[i + 1].value);
		if (redir)
			add_redirection(s->cmd, redir);
		return (1);
	}
	return (0);
}

void	parse_single_command(t_token *tokens, int start, int end,
		t_command *cmd)
{
	t_ps	ps;
	int		i;
	int		skip;

	ps.cmd = cmd;
	ps.tokens = tokens;
	ps.start = start;
	ps.end = end;
	if (!prepare_args_array(&ps))
		return ;
	i = start;
	while (i < end)
	{
		skip = 0;
		if (tokens[i].type == TOKEN_WORD)
			handle_word_token(&ps, i);
		else if (tokens[i].type != TOKEN_PIPE)
			skip = handle_redir_token(&ps, i);
		if (skip)
			i += 2;
		else
			i++;
	}
}

/* --------- parse_tokens helpers and wrapper (unchanged logic) ----- */

t_pipeline	*alloc_pipeline(int pipe_count)
{
	t_pipeline	*p;

	p = malloc(sizeof(t_pipeline));
	if (!p)
		return (NULL);
	p->cmd_count = pipe_count + 1;
	if (pipe_count > 0)
		p->has_pipe = 1;
	else
		p->has_pipe = 0;
	p->commands = NULL;
	return (p);
}

int	alloc_commands_array(t_pipeline *p)
{
	p->commands = malloc(sizeof(t_command) * p->cmd_count);
	if (!p->commands)
		return (0);
	return (1);
}

void	populate_commands(t_pipeline *p, t_token *tokens, int tc, t_gc *gc)
{
	int	cmd_start;
	int	cmd_index;
	int	i;

	cmd_start = 0;
	cmd_index = 0;
	i = 0;
	while (i <= tc)
	{
		if (i == tc || tokens[i].type == TOKEN_PIPE)
		{
			p->commands[cmd_index] = *init_command(gc);
			parse_single_command(tokens, cmd_start, i, &p->commands[cmd_index]);
			cmd_index++;
			cmd_start = i + 1;
		}
		i++;
	}
}
