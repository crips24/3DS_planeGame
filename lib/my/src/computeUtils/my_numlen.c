/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** returns the number of digits in an int
*/

int my_numlen(int nb)
{
    if (nb < 0)
        nb *= -1;
    if (nb < 10)
        return 1;
    return 1 + my_numlen(nb / 10);
}
