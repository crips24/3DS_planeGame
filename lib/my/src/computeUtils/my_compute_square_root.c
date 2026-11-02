/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** computes the square root of nb
*/

static int sqroot(int nb)
{
    int res = 0;

    while (res * res <= nb){
        res++;
    }
    if ((res - 1) * (res - 1) == nb)
        return res - 1;
    else
        return 0;
}

int my_compute_square_root(int nb)
{
    int aretrun = sqroot(nb);

    if (nb <= 0)
        return 0;
    return aretrun;
}
