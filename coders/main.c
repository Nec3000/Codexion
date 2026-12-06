#include "codex.h"

int main(int ac, char **av)
{
    t_info  *info;
	int		status;

    if (ac != 9)
        return (print_parse_err());
    info = ft_calloc(sizeof(t_info));
    if (!info)
        return (EC_MEM_RES_ERR);
	status = check_args(av, info);
    if (status)
        return (free(info), status);
    free_info(info);
}
