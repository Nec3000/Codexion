#include "../codex.h"

void	free_info(t_info *info)
{
	if (info->coders)
		free(info->coders);
	if (info->donglers)
		free(info->donglers);
	free(info);
}

void	*ft_calloc(size_t n)
{
	void	*p;

	p = malloc(n);
	if (!p)
		return (NULL);
	memset(p, 0, n);
	return (p);
}