#include <stdio.h>
#include <string.h>
#include "funciones.h"

int main(int argc, char *argv[])
{
    Libros libro[10];
    int opc = 0, opc2 = 0, opc3 = 0, cont = 0;

    do
    {
        opc = menu();
        
        switch (opc)
        {
        case 1:
            registrarLibro(libro, &cont);
            break;

        case 2:
            mostrarLibros(libro, cont);
            break;

        case 3:
            buscarLibro(libro, cont);
            break;
    
        case 4:
            eliminarLibro(libro, &cont);
            break;
        
        case 5: 
            actualizarLibro(libro, &cont);
            break;
        
        default:
            break;
        }

        printf("Desea realizar otra operacion? (1: Si / 0: No): ");
        opc2 = validarIntervalo(0, 1);
    } while (opc2 == 1);
    
    return 0;
}