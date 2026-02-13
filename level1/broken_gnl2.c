#include "broken_gnl.h"

char *ft_strchr(char *s, int c)
{
  int i = 0;
  if (!s)
    return (NULL);
  while(s[i] != c && s[i])
    i++;
  if (s[i] == c)
    return s + i;
  else
    return NULL;
}

void *ft_memcpy(void *dest, const void *src, size_t n)
{
  while(n-- > 0)
    ((char *)dest)[n] = ((char *)src)[n];
  return dest;
}

size_t ft_strlen(char *s)
{
  size_t res = 0;
  if (!s)
    return (res);
  while (*s)
  {
    s++;
    res++;
  }
  return res;
}

int str_append_mem(char **s1, char *s2, size_t size2)
{
  size_t size1 = ft_strlen(*s1);
  char *tmp = malloc(size2 + size1 + 1);
  if (!tmp)
    return 0;
  ft_memcpy(tmp, *s1, size1);
  ft_memcpy(tmp + size1, s2, size2);
  tmp[size1 + size2] = '\0';
  if (!*s1)
     free(*s1);
  *s1 = tmp;
  return 1; 
}

int str_append_str(char **s1, char *s2)
{
  return str_append_mem(s1, s2, ft_strlen(s2));
}

char *get_next_line(int fd)
{
  static char b[BUFFER_SIZE + 1] = "";
  char *ret = NULL;
  int read_ret = 0;
  int bindex = 0;
  int index = 1;
  char *tmp = ft_strchr(b, '\n');

  while(!tmp)
  {
    if (!str_append_str(&ret, b))
      return (NULL);
    read_ret = read(fd, b, BUFFER_SIZE);
    if (read_ret == -1)
      return (NULL);
    if (read_ret == 0)
      break ;
    b[read_ret] = 0;
    tmp = ft_strchr(b, '\n');
  }
  if (ret && ret[0] != '\0' && read_ret == 0)
    return (free(ret), NULL);
  if (!str_append_mem(&ret, b, ft_strlen(b) - ft_strlen(tmp) + 1))
  {
    free(ret);
    return NULL;
  }
  while (tmp[index])
    b[bindex++] = tmp[index++];
  b[bindex] = '\0';
  return ret;
}

int main(int ac, char **av)
{
    char *line;
    int i = 0;
    int times = atoi(av[2]);
    int fd;

    fd = open(av[1], O_RDONLY);
    (void)ac;
    while (i < times)
    {
        line = get_next_line(fd);
        printf("%s", line);
        free(line);
        i++;
    }
    close(fd);
    return (0);
}