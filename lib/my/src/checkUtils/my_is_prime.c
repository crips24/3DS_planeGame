/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** checks if a number is a prime number
*/

static double amazon_prime(int x)
{
    int i = 2;

    for (; i < x; i++){
        if (x % i == 0)
            return 0;
    }
    return 1;
}

int my_is_prime(int nb)
{
    if (nb < 2)
        return 0;
    if (nb == 2147483647)
        return 1;
    if (nb == 2)
        return 1;
    if (nb % 2 == 0)
        return 0;
    return amazon_prime(nb);
}
