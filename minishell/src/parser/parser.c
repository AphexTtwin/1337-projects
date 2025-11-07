/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 08:04:05 by modryouc          #+#    #+#             */
/*   Updated: 2025/08/28 00:18:23 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_pipeline	*parse_tokens(t_token *tokens, int token_count, t_gc *gc)
{
	t_pipeline	*p;
	int			pc;

	if (!tokens)
		return (NULL);
	if (!validate_syntax(tokens, token_count))
	{
		set_exit_status(2);
		return (NULL);
	}
	pc = count_pipes(tokens, token_count);
	p = alloc_pipeline(pc);
	if (!p)
		return (NULL);
	if (!alloc_commands_array(p))
	{
		free(p);
		return (NULL);
	}
	populate_commands(p, tokens, token_count, gc);
	return (p);
}
