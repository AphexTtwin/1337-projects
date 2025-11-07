/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utiles2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: modryouc <modryouc@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 10:14:59 by modryouc          #+#    #+#             */
/*   Updated: 2025/08/27 10:16:44 by modryouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_quoted_word_length(char *input, int start)
{
	int		len;
	int		quote_end;
	char	quote_char;
	int		i;

	len = 0;
	i = start;
	while (input[i])
	{
		if (is_whitespace(input[i]) || is_operator_char(input[i]))
			break ;
		if (is_quote(input[i]))
		{
			quote_char = input[i];
			quote_end = find_quote_end(input, i, quote_char);
			if (quote_end == -1)
				return (-1);
			len += (quote_end - i + 1);
			i = quote_end + 1;
			continue ;
		}
		len++;
		i++;
	}
	return (len);
}

int	get_word_length(char *input, int start)
{
	int	len;
	int	i;
	int	quote_end;

	len = 0;
	i = start;
	while (input[i])
	{
		if (is_whitespace(input[i]) || is_operator_char(input[i]))
			break ;
		if (is_quote(input[i]))
		{
			quote_end = find_quote_end(input, i, input[i]);
			if (quote_end == -1)
				return (-1);
			len += (quote_end - i + 1);
			i = quote_end + 1;
			continue ;
		}
		len++;
		i++;
	}
	return (len);
}

int	skip_whitespace(char *input, int i)
{
	while (input[i] && is_whitespace(input[i]))
		i++;
	return (i);
}
