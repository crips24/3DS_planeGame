/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** computes x to the power of n using recursion
*/

static double pwis(int x, int n)
{
    if (n == 0)
        return 1;
    if (n == 1)
        return x;
    else
        return pwis(x, n - 1) * x;
}

int my_compute_power_rec(int nb, int p)
{
    double aretrun;

    if (p < 0)
        return 0;
    aretrun = pwis(nb, p);
    if (aretrun > 2147483647)
        return 0;
    return (int)aretrun;
}
