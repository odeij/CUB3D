/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ojamaled <ojamaled@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 19:23:51 by ojamaled          #+#    #+#             */
/*   Updated: 2026/11/15 03:16:10 by ojamaled         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "cub3d.h"

static int  count_lines(char *s)
{
    int i;
    int count;

    if (!s[0])
        return (0);
    count = 1;
    i = 0;
    while (s[i])
    {
        if (s[i] == '\n' && s[i + 1])
            count++;
        i++;
    }
    return (count);
}

static int  line_len(char *s)
{
    int len;

    len = 0;
    while (s[len] && s[len] != '\n')
        len++;
    return (len);
}

static char **split_lines(char *s)
{
    char    **lines;
    int     count;
    int     i;
    int     start;

    count = count_lines(s);
    lines = ft_calloc(count + 1, sizeof(char *));
    if (!lines)
        return NULL;

    i = 0;
    start = 0;

    while (i < count)
    {
        lines[i] = ft_substr(s, start, line_len(s + start));
        if (!lines[i])
        {
            free_split(lines);
            return (NULL);
        }
        start = start + ft_strlen(lines[i]) + 1;
        i++;
    }
    return (lines);
    
}

static char *read_all(int fd)
{
    char    buf[BUF_SIZE + 1];
    char    *content;
    char    *tmp;
    int     n;

    content = ft_strdup("");
    n = 1;
    while (content && n > 0)
    {
        n = read(fd, buf, BUF_SIZE);
        if (n < 0)
        {
            free(content);
            return (NULL);
        }
        buf[n] = '\0';
        tmp = ft_strjoin(content, buf);
        free(content);
        content = tmp;
    }
    return (content);
} // whole file -> one string

char    **read_file(char *path)
{
    int         fd;
    char        *content;
    char        **lines;

    fd = open(path, O_RDONLY); //open the file for reading only. it returns a number (the fd) or  -1 if the file is missing
    if (fd < 0)
        return NULL; //can't open it, so give up there's nothing to close or to free yet
    content = read_all(fd);// the whole file is one string or null if reading failed -> ex a directory
    close(fd);//runs right after reading worked or not
    if (!content)
        return NULL;
    lines = split_lines(content); //cuts the string into lines
    free(content); // the big string is no longer needed because split_lines made copies of each line with ft_substr
    return (lines); // the array or null if split lines ran out of memory
}

