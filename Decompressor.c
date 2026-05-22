#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define true 1
#define false 0
typedef unsigned char boolean;
typedef struct hojas
{
    unsigned char ch;
    uint64_t rep;
} hojas;

typedef struct nodo
{
    unsigned char ch;
    uint64_t peso;
    struct nodo *hijoIzq;
    struct nodo *hijoDer;
} nodo;
typedef nodo *huff;
/*Nombre de archivo .shul*/
char nombre[257];
/*************************/

/*Datos a leer*/
char nombre[257];
uint64_t esize;
char ext[10];
hojas freq[256];
uint64_t ubits;
unsigned char *codex = NULL;
/**************/

huff build(huff bosque[]);
boolean read(FILE *source, uint64_t *csize);
void write(FILE *create, huff arbol);
void mins(huff a[], int nodos, int *x, int *y);
int menor(huff a, huff b);
void liberarArbol(huff arbol);

int main(int argc, char const *argv[])
{
    huff *bosque = (huff *)malloc(sizeof(huff) * 256);
    huff arbol;
    uint64_t csize = 0;
    ubits = 0;
    char resultado[512] = "";

    FILE *mainfile = fopen(argv[1], "rb");
    if (!mainfile)
    {
        printf("Error al abrir el archivo\n");
        exit(-1);
    }
    if (!read(mainfile, &csize))
    {
        printf("Error: El archivo no tiene formato .shul\n");
        fclose(mainfile);
        exit(-1);
    }

    arbol = build(bosque);
    free(bosque);

    char *punto = strrchr(argv[1], '.');
    if (punto != NULL)
    {
        int len = punto - argv[1];
        strncpy(nombre, argv[1], len);
        nombre[len] = '\0';
    }

    strcpy(resultado, nombre);
    strcat(resultado, "_descomprimido.");
    strcat(resultado, ext);

    FILE *create = fopen(resultado, "wb");

    write(create, arbol);

    liberarArbol(arbol);
    free(codex);
    fclose(mainfile);
    fclose(create);
    return 0;
}

void write(FILE *create, huff arbol)
{
    huff node = arbol;
    uint64_t csize = (ubits + 7) / 8;
    uint64_t bitsLeidos = 0;

    for (uint64_t i = 0; i < csize && bitsLeidos < ubits; i++)
    {
        unsigned char byteActual = codex[i];
        for (int bit = 7; bit >= 0 && bitsLeidos < ubits; bit--)
        {
            int bitValue = (byteActual >> bit) & 1;

            if (bitValue == 0)
            {
                node = node->hijoIzq;
            }
            else
            {
                node = node->hijoDer;
            }
            if (node->hijoIzq == NULL && node->hijoDer == NULL)
            {
                fwrite(&(node->ch), sizeof(unsigned char), 1, create);
                node = arbol;
            }
            bitsLeidos++;
        }
    }
}

boolean read(FILE *source, uint64_t *csize)
{
    unsigned char shul[4];
    if (fread(shul, sizeof(unsigned char), 4, source) != 4 || memcmp(shul, "SHUL", 4) != 0)
    {
        return false;
    }
    fread(&esize, sizeof(uint64_t), 1, source);
    fread(ext, sizeof(unsigned char), esize, source);
    ext[esize] = '\0';

    for (int i = 0; i < 256; i++)
    {
        fread(&(freq[i].rep), sizeof(uint64_t), 1, source);
        freq[i].ch = i;
    }
    fread(&ubits, sizeof(uint64_t), 1, source);
    *csize = (ubits + 7) / 8;
    codex = malloc(sizeof(unsigned char) * (*csize));
    fread(codex, sizeof(unsigned char), *csize, source);
    return true;
}

huff build(huff bosque[])
{
    int nodos = 0;
    for (int i = 0; i < 256; i++)
    {
        if (freq[i].rep > 0)
        {
            huff hoja = (huff)malloc(sizeof(nodo));
            hoja->peso = freq[i].rep;
            hoja->ch = freq[i].ch;
            hoja->hijoIzq = NULL;
            hoja->hijoDer = NULL;
            bosque[nodos++] = hoja;
        }
    }

    if (nodos == 0)
    {
        printf("Error: El archivo se encuentra limpio o es un archivo .shul\n");
        exit(-1);
    }

    if (nodos == 1)
    {
        huff padre = (huff)malloc(sizeof(nodo));
        padre->ch = '\0';
        padre->peso = bosque[0]->peso;
        padre->hijoIzq = bosque[0];
        padre->hijoDer = NULL;
        bosque[0] = padre;
    }

    else
    {
        int x, y;
        while (nodos > 1)
        {
            mins(bosque, nodos, &x, &y);
            huff padre = (huff)malloc(sizeof(nodo));
            padre->ch = '\0';
            padre->peso = bosque[x]->peso + bosque[y]->peso;
            padre->hijoIzq = bosque[y];
            padre->hijoDer = bosque[x];
            if (x > y)
            {
                int tmp = x;
                x = y;
                y = tmp;
            }
            bosque[x] = padre;
            bosque[y] = bosque[nodos - 1];
            nodos--;
        }
    }
    return bosque[0];
}

void mins(huff a[], int nodos, int *x, int *y)
{
    int primero = 0;
    int segundo = 1;

    if (menor(a[segundo], a[primero]))
    {
        primero = 1;
        segundo = 0;
    }

    for (int i = 2; i < nodos; i++)
    {
        if (menor(a[i], a[primero]))
        {
            segundo = primero;
            primero = i;
        }
        else if (menor(a[i], a[segundo]))
        {
            segundo = i;
        }
    }
    *x = primero;
    *y = segundo;
}

int menor(huff a, huff b)
{
    if (a->peso != b->peso)
    {
        return a->peso < b->peso;
    }

    return a->ch < b->ch;
}

void liberarArbol(huff arbol)
{
    if (arbol == NULL)
    {
        return;
    }
    liberarArbol(arbol->hijoIzq);
    liberarArbol(arbol->hijoDer);
    free(arbol);
}