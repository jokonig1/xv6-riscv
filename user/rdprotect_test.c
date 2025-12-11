#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  char *addr;

  // Obtener la dirección actual del heap
  addr = sbrk(0);

  // Reservar una página (4096 bytes)
  if(sbrk(4096) == (void*)-1){
    printf("sbrk fallo\n");
    exit(1);
  }

  // Escritura inicial: debe funcionar
  addr[0] = 'Z';

  // Proteger contra lectura (1 página)
  if (mrdprotect(addr, 1) < 0) {
    printf("mrdprotect fallo\n");
    exit(1);
  }

  // Escritura aun permitida
  addr[0] = 'A';

  // Este intento de lectura DEBERIA provocar un fallo (page fault)
  char c = addr[0];
  printf("Valor leido: %c (esto NO deberia imprimirse)\n", c);

  // Si el proceso sigue vivo hasta aqui, significa que la proteccion NO funciono.
  // Aun asi intentamos revertir.
  if (munrdprotect(addr, 1) < 0) {
    printf("munrdprotect fallo\n");
    exit(1);
  }

  printf("Proteccion revertida correctamente.\n");
  exit(0);
}

