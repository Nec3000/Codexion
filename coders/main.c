#include "coders.h"

int check_args(char **av, t_info info)
{
    int checked;
    int parsed[8];

    checked = 1;
    while(checked < 8)
    {
        parsed[checked - 1] = atoi(av[checked]);
        if (parsed[checked - 1] <= 0)
            return (print_parse_err(av, checked), 0);
        checked++;
    }
    if (strav[checked])
}

int main(int ac, char **av)
{
    t_info  *info;

    if (ac != 8)
    {
        fprintf(stderr, "ERROR, incorrect amount of arguments, expected 8 got %d", ac - 1);
        return (1);
    }
    t_info = malloc(sizeof(t_info));
    if (!t_info)
        return (2);
    if (!check_args(ac, info))
        return (free(info), 2);
}
