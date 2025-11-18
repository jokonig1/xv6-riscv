#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    if(argc < 2){
        printf("Uso: tickets num_tickets\n");
        exit(1);
    }

    int n = atoi(argv[1]);
    int r = settickets(n);

    if(r < 0)
        printf("Error: settickets(%d) fallo\n", n);
    else
        printf("Tickets del proceso seteados a %d\n", n);

    exit(0);
}

