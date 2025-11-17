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

