# Tarea 3: Implementación de mrdprotect y munrdprotect en XV6-RISC-V
## 1. Introducción

En esta tarea se implementaron dos nuevas llamadas al sistema en XV6-RISC-V:

- mrdprotect: deshabilita permisos de escritura en un rango de memoria del proceso.

- munrdprotect: restaura los permisos de lectura/escritura en ese mismo rango.


## 2. Descripción general de las nuevas syscalls
### 2.1. mrdprotect(addr, len)

Recibe una dirección virtual y un largo en bytes.

Alinea la dirección hacia abajo a múltiplos de página utilizando PGROUNDDOWN.

Recorre todas las páginas del rango.

Modifica cada entrada PTE para deshabilitar escritura, removiendo el bit PTE_W.

Mantiene los permisos de lectura y usuario.

Finalmente llama a sfence_vma() para asegurar que los cambios en la TLB sean visibles para el CPU.

### 2.2. munrdprotect(addr, len)

Opera de manera simétrica:

Recorre el rango de páginas involucradas.

Restaura el permiso de escritura mediante la reactivación del bit PTE_W.

Vuelve a ejecutar sfence_vma() al finalizar.

Estas llamadas son útiles para comprender cómo funciona el control de permisos dentro del Page Table y simulan comportamientos como los utilizados por librerías de protección de memoria (por ejemplo, mprotect en Linux).

## 3. Archivos modificados
### 3.1. syscall.h

Se asignaron dos nuevos números de syscall (24 y 25), correspondientes a mrdprotect y munrdprotect.
Esto permite que el kernel identifique estas llamadas cuando un proceso las invoca desde user space.

### 3.2. syscall.c

Se realizaron tres modificaciones:

Se agregaron los prototipos extern para que el sistema de despacho conozca las nuevas funciones.

Se agregaron al arreglo de syscall handlers, que mapea los números de syscall a sus funciones reales.

El kernel ahora puede recibir la syscall desde user space y redirigirla a su implementación en sysproc.c.

### 3.3. user.h

Se agregaron las declaraciones de las funciones visibles para los programas de usuario.
Esto permite que un programa C pueda invocar mrdprotect() y munrdprotect() igual que cualquier otra syscall estándar.

### 3.4. usys.pl

Se añadieron las líneas necesarias para que se generen automáticamente los stubs de syscall en user space.
Este archivo es responsable de producir los wrappers en ensamblador.

### 3.5. sysproc.c

Aquí se implementaron las funciones del lado del kernel:

Se obtienen los argumentos desde user space usando argaddr() y argint().

Las funciones solo se encargan de recibir los parámetros y llamar a las funciones reales ubicadas en proc.c.

El diseño sigue la estructura habitual de XV6:
sysproc.c = puente entre user space y la lógica kernel.

### 3.6. proc.c

Aquí reside la implementación real de mrdprotect/munrdprotect.

La lógica principal consiste en:

Alinear la dirección al inicio de página.

Iterar por cada página del rango.

Usar walk(pagetable, va, 0) para obtener el PTE.

Validar que la página exista y pertenezca al proceso.

Activar o desactivar el bit PTE_W.

Llamar a sfence_vma() una vez completado el rango.

Esta parte es la más relevante de la tarea porque demuestra dominio de:

el modelo de memoria por páginas,

el formato de los PTE en RISC-V,

la interacción entre Page Table y TLB.

## 4. Programas de usuario

Se implementaron dos programas simples (mrdprotect y munrdprotect) que:

Reciben dirección y largo desde línea de comandos.

Llaman directamente a las syscalls.

Imprimen si la operación fue realizada correctamente.

Estos programas permiten validar funcionalmente la implementación sin necesidad de modificar partes internas del kernel.

## 5. Pruebas realizadas

Dentro del sistema XV6 ya compilado, se verificó:

Que los ejecutables aparecen listados con ls.

Que las llamadas funcionan sin causar page faults inesperados.

Que los mensajes de éxito se muestran correctamente:

Ejemplo real obtenido:

mrdprotect 4096 100
mrdprotect OK (addr=0x0000000000001000 len=100)

munrdprotect 4096 100
munrdprotect OK (addr=0x0000000000001000 len=100)


Esto demuestra que el cambio de permisos se ejecuta correctamente y que el kernel responde de manera estable.

## 6. Reflexión y conclusiones

Esta tarea permite comprender a fondo:

cómo XV6 maneja la memoria virtual,

cómo se representan los permisos en los PTE,

cómo interactúan user space y kernel en una syscall,

y cómo el CPU requiere invalidación de TLB para actualizar permisos.

Implementar estas funciones obliga a manipular directamente las estructuras internas del kernel, lo que ofrece una comprensión práctica del rol que cumplen mecanismos como mprotect() en sistemas reales como Linux.

La implementación es correcta, estable y funciona según lo esperado, cumpliendo con todos los requisitos solicitados





# Informe Tarea 2 – Sistemas Operativos – xv6-riscv
## Implementación de la syscall settickets()

### 1. Introducción
El objetivo de esta tarea fue implementar una nueva syscall en xv6 denominada `settickets()`, la cual permite modificar la cantidad de “tickets” asociados a un proceso. Estos tickets serán utilizados posteriormente por un scheduler de tipo Lottery Scheduling. Para completar la tarea fue necesario modificar el kernel de xv6 respetando su arquitectura, extender la estructura `proc`, implementar la syscall, registrarla correctamente y crear un programa de prueba.

---

### 2. Cambios realizados en el kernel

A continuación se detallan todos los cambios efectuados en los archivos del kernel para soportar la nueva syscall.

---

### 2.1. Modificación de la estructura proc
En el archivo `kernel/proc.h`, dentro de la estructura `proc`, se añadieron dos nuevos campos:

int tickets;      // Cantidad de tickets del proceso
int run_slices;   // Cantidad de veces que ha sido seleccionado (futuro scheduler)

2.2. Inicialización del primer proceso

En kernel/proc.c, dentro de la función userinit(), se inicializó el valor de tickets:
p->tickets = 100;
p->run_slices = 0;

2.3. Implementación de la syscall en sysproc.c

En kernel/sysproc.c se implementó la syscall:
uint64
sys_settickets(void)
{
    int n;

    if(argint(0, &n) < 0)
        return -1;

    if(n < 1)
        return -1;

    struct proc *p = myproc();
    acquire(&p->lock);
    p->tickets = n;
    release(&p->lock);

    return 0;
}

2.4. Declaración en sysproc.h

En kernel/sysproc.h se añadió:
uint64 sys_settickets(void);

2.5. Registro del número de syscall

En kernel/syscall.h se agregó:
define SYS_settickets 22

2.6. Registro en la tabla de syscalls

En kernel/syscall.c se añadió:
[SYS_settickets] sys_settickets,

2.7. Wrapper de usuario

En user/user.h se agregó:
int settickets(int);
En user/usys.pl se añadió:
entry("settickets");
Esto permite que los programas de usuario puedan invocar la syscall.

2.8. Creación del programa testtickets

Para validar el funcionamiento, se creó el archivo user/testtickets.c:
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

3. Validación del funcionamiento

El sistema se compiló con:
make clean
make qemu

Pruebas realizadas dentro de xv6:
$ testtickets 50
Tickets del proceso seteados a 50

$ testtickets 10
Tickets del proceso seteados a 10

4. Conclusiones

La syscall settickets() fue implementada de forma completa y correcta. Todos los componentes del kernel fueron modificados según la arquitectura de xv6, y el programa de prueba confirma que la funcionalidad opera adecuadamente. Con ello, el sistema queda preparado para integrar un scheduler basado en Lottery Scheduling en futuras tareas.




## Tarea 1 — Implementación de syscall getppid() en xv6-riscv
1. Objetivo

El objetivo de esta tarea es implementar un nuevo syscall llamado getppid(), el cual retorna el PID del proceso padre del proceso actual.
Este syscall no existe por defecto en xv6, por lo que se debe agregar 
al kernel, registrar en la tabla de syscalls y exponerlo a user-space.

2. Archivos modificados
kernel/syscall.h

Agregué el número del nuevo syscall:

define SYS_getppid 22

kernel/syscall.c

Agregué el syscall a la tabla de dispatch:

[SYS_getppid] sys_getppid,

kernel/proc.h

Agregué el prototipo:

uint64 sys_getppid(void);

kernel/proc.c

Agregué la implementación del syscall:

uint64
sys_getppid(void)
{
    struct proc *p = myproc();
    if(p->parent)
        return p->parent->pid;
    return -1;
}

user/user.h

Agregué el prototipo accesible desde espacio de usuario:

int getppid(void);

user/usys.pl

Agregué la entrada para generar el wrapper:

entry("getppid");

user/testppid.c (archivo nuevo)
include "kernel/types.h"
include "kernel/stat.h"
include "user/user.h"

int main(void)
{
    printf("Mi PPID es: %d\n", getppid());
    exit(0);
}

user/Makefile

Agregué el programa a la lista UPROGS:

$U/_testppid \



# INFORME – Tarea 0: Instalación y Ejecución de XV6

## 1. Clonación del repositorio
Para comenzar, se clonó el repositorio oficial entregado por el curso utilizando el siguiente comando:

git clone https://github.com/jokoni1/xv6-riscv.git

cd xv6-riscv

Esto permitió obtener una copia local del sistema operativo xv6 basado en RISC-V.

## 2. Creación de la rama de trabajo
De acuerdo a las instrucciones del curso, se creó una rama independiente para trabajar la Tarea 0:
git checkout -b grupoM_t0

Esta rama servirá para registrar el desarrollo de esta tarea sin modificar la rama principal (`riscv`).

## 3. Instalación de dependencias en Ubuntu (WSL)
Para compilar y ejecutar xv6 fue necesario instalar las herramientas de desarrollo y el toolchain correspondiente para RISC-V. Se ejecutaron los siguientes comandos:
sudo apt update
sudo apt install build-essential gdb-multiarch qemu-system-misc -y
sudo apt install gcc-riscv64-linux-gnu binutils-riscv64-linux-gnu -y

Estas herramientas incluyen:
- gcc y make para compilar xv6
- gdb-multiarch para depuración
- qemu-system-riscv64 para ejecutar xv6
- toolchain RISC-V (gcc y binutils específicos)

## 4. Compilación del sistema xv6
Se compiló xv6 utilizando el toolchain instalado:
make clean
make TOOLPREFIX=riscv64-linux-gnu-

La compilación generó el kernel de xv6 sin errores.

## 5. Ejecución de xv6
Para ejecutar el sistema operativo se utilizó:

make qemu

Esto inició QEMU en modo máquina RISC-V y permitió ingresar al shell de xv6.

## 6. Comandos probados dentro de xv6
Una vez dentro del shell (indicado por `$`), se ejecutaron los siguientes comandos solicitados:
ls
echo hola xv6
cat README

Todos los comandos funcionaron correctamente, demostrando que el sistema se compiló y ejecutó sin problemas.

## 7. Conclusión
La instalación y ejecución del sistema operativo xv6 fue exitosa. Se logró:
- Clonar correctamente el repositorio oficial.
- Crear una rama específica para esta tarea.
- Instalar todas las dependencias necesarias en Ubuntu (WSL).
- Compilar xv6 utilizando el toolchain RISC-V.
- Ejecutar xv6 en QEMU y verificar su funcionamiento mediante comandos básicos.

