#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    if(argc < 3){
        printf("Uso: munrdprotect addr len\n");
        exit(1);
    }

    uint64 addr = atoi(argv[1]);
    int len = atoi(argv[2]);

    int r = munrdprotect((void*)addr, len);

    if(r < 0)
        printf("munrdprotect fallo (addr=%p len=%d)\n", (void*)addr, len);
    else
        printf("munrdprotect OK (addr=%p len=%d)\n", (void*)addr, len);

    exit(0);
}

