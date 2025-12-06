#include <stdio.h>
#include <string.h>
#include "funciones.h"

void leerCadena(char *cadena, int n)
{
    fflush(stdin);
    fgets(cadena, n, stdin);
    int len = strlen(cadena) - 1;
    cadena[len] = '\0';
}

int validarEntero()
{
    int num;
    int aux;
    do
    {
        fflush(stdin);
        aux = scanf("%d", &num);
        if (aux!=1 || num < 0)
        {
            printf("Dato invalido. Intente de nuevo\n");
        }
    } while (aux!=1 || num < 0);

    return num;
}

int validarIntervalo(int min, int max)
{
    int num;
    do
    {
        num = validarEntero();
        if (num < min || num > max)
        {
            printf("Dato invalido. Intente de nuevo\n");
        }
    } while (num < min || num > max);

    return num;
}

int menu()
{
    int opcion;
    printf("\n-----MENU DE OPCIONES-----\n");
    printf("1. Registrar libro\n");
    printf("2. Mostrar libros\n");
    printf("3. Buscar libro por ID\n");
    printf("4. Eliminar libro por ID\n");
    printf("5. Actualizar estado del libro\n");
    
    do
    {
        opcion = validarIntervalo(1, 5);
        if (opcion < 1 || opcion > 5)
        {
            printf("Opcion invalida. Intente de nuevo\n");
        }
    } while (opcion < 1 || opcion > 5);
    

    return opcion;
}

int idExistente(Libros *libro, int cont, int idBuscado)
{
    for (int i = 0; i < cont; i++)
    {
        if (libro[i].id == idBuscado)
        {
            return i;
        }
    }
    return -1;
}

void registrarLibro(Libros *libro, int *cont)
{
    printf("ID del libro: ");
    do
    {
        libro[*cont].id = validarEntero();
        if (idExistente(libro, *cont, libro[*cont].id) != -1)
        {
            printf("El ID ya existe. Intente de nuevo\n");
        }
    } while (idExistente(libro, *cont, libro[*cont].id) != -1);

    printf("Nombre del libro: ");
    leerCadena(libro[*cont].titulo, 100);

    printf("Autor del libro: ");
    leerCadena(libro[*cont].autor, 50);

    printf("Anio de publicacion: ");
    libro[*cont].anio = validarEntero();

    printf("Estado del libro (1: disponible / 0: no disponible): ");
    libro[*cont].estado = validarIntervalo(0, 1);

    (*cont)++;
}

void mostrarLibros(Libros *libros, int cont)
{
    if (cont == 0)
    {
        printf("No hay libros registrados.\n");
        return;
    }
    else
    {
        printf("Libros registrados:\n");
        printf("ID \t Titulo\t Autor \t Anio \t Estado\n");
        for (int i = 0; i < cont; i++)
        {
            printf("%d\t%s\t%s\t%d\t%s\n", libros[i].id, libros[i].titulo, libros[i].autor, libros[i].anio, libros[i].estado == 1 ? "Disponible" : "No disponible");
        }
    }
}

void buscarLibro(Libros *libro, int cont)
{
    printf("Ingrese el ID del libro a buscar: ");
    int idBuscado;
    int indice;
    do
    {
        idBuscado = validarEntero();
        indice = idExistente(libro, cont, idBuscado);
        if (indice == -1)
        {
            printf("El ID no existe. Intente de nuevo\n");
        }
    } while (indice == -1);

    printf("Libro encontrado:\n");
    printf("ID \t Titulo \t Autor \t Anio \t Estado\n");
    printf("%d \t %s \t %s \t %d \t %s \n", libro[indice].id, libro[indice].titulo, libro[indice].autor, libro[indice].anio, libro[indice].estado == 1 ? "Disponible" : "No disponible");

}

void eliminarLibro(Libros *libro, int *cont)
{
    int idBuscado;
    int indice;
    mostrarLibros(libro, *cont);
    printf("Ingrese el ID del libro a eliminar: ");
    do
    {
        idBuscado = validarEntero();
        indice = idExistente(libro, *cont, idBuscado);
        if (indice == -1)
        {
            printf("El ID no existe. Intente de nuevo\n");
        }
    } while (indice == -1);

    for(int i = indice; i < *cont - 1; i++)
    {
        libro[i].id = libro[i + 1].id;
        strcpy(libro[i].titulo, libro[i + 1].titulo);
        strcpy(libro[i].autor, libro[i + 1].autor);
        libro[i].anio = libro[i + 1].anio;
        libro[i].estado = libro[i + 1].estado;
    }
    (*cont)--;
    printf("Libro eliminado exitosamente\n");

}

void actualizarLibro(Libros *libro, int *cont)
{
    int idBuscado;
    int indice;
    mostrarLibros(libro, *cont);
    printf("Ingrese el ID del libro a actualizar: ");
    do
    {
        idBuscado = validarEntero();
        indice = idExistente(libro, *cont, idBuscado);
        if (indice == -1)
        {
            printf("El ID no existe. Intente de nuevo\n");
        }
    } while (indice == -1);

    printf("Nuevo estado del libro (1: disponible / 0: no disponible): ");
    libro[indice].estado = validarIntervalo(0, 1);
}
