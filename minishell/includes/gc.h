/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 23:24:11 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 23:24:12 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GC_H
# define GC_H

# include <stdlib.h>

typedef struct s_gc
{
	void	**items;
	size_t	count;
	size_t	cap;
}			t_gc;

/* lifecycle */
void		gc_init(t_gc *gc);
void		gc_free_all(t_gc *gc);

/* register / unregister */
int			gc_add(t_gc *gc, void *ptr);
int			gc_remove(t_gc *gc, void *ptr);
/* helpers (use these for long-lived allocations) */
void		*gc_malloc(t_gc *gc, size_t size);
char		*gc_strdup(t_gc *gc, const char *s);
char		*gc_strjoin(t_gc *gc, char *s1, char *s2);
char		**gc_split(t_gc *gc, char const *s, char c);
char		*gc_substr(char const *s, unsigned int start, size_t len, t_gc *gc);
size_t		gc_strlen(const char *s);
#endif
