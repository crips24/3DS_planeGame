#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>
#include "libmy/printf.h"
#include "libmy/pututils.h"


int main(void)
{
    int test = 42;
    int ret = my_printf("%10hrty\n", 12.5);
    my_printf("RETURN: %d\n", ret);

    ret = printf("%10hrty\n", 12.5);
    my_printf("RETURN: %d\n", ret);
    /*
    my_printf("[%d]\n",test);
    my_printf("[%1s]\n","test");
    my_printf("[%15s]\n","test");
    my_printf("[%s]\n","test");
    my_printf("[%2c]\n",'c');
    my_printf("[%5c]\n",'c');
    my_printf("[%+5d]\n",4200);*/
    return 0;
}
