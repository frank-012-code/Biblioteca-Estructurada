#include <stdio.h>
#include <string.h>

typedef struct
{
    int id;
    char titulo[100];
    char autor[50];
    int anio;
    int estado;
} Libros;

void leerCadena(char *cadena, int n);
int validarEntero();
int menu();
int idExistente(Libros *libro, int cont, int idBuscado);
void registrarLibro(Libros *libro, int *cont);
void mostrarLibros(Libros *libros, int cont);
void buscarLibro(Libros *libro, int cont);
void eliminarLibro(Libros *libro, int *cont);
void actualizarLibro(Libros *libro, int *cont);
int validarIntervalo(int min, int max);