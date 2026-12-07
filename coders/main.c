#include "codex.h"

int main(int ac, char **av)
{
    t_store  *store;
	int		status;

    if (ac != 9)
        return (print_parse_err());
    store = ft_calloc(sizeof(t_store));
    if (!store)
        return (EC_MEM_RES_ERR);
	status = check_args(av, store);
    if (status)
        return (free(store), status);
    free_store(store);
}
