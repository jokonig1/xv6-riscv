#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    if(argc < 3){
        printf("Uso: mrdprotect addr len\n");
        exit(1);
    }

    uint64 addr = atoi(argv[1]);   // xv6 SI tiene atoi
    int len = atoi(argv[2]);

    int r = mrdprotect((void*)addr, len);

    if(r < 0)
        printf("mrdprotect fallo (addr=%p len=%d)\n", (void*)addr, len);
    else
        printf("mrdprotect OK (addr=%p len=%d)\n", (void*)addr, len);

    exit(0);
}


