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
/*Datos a enviar*/
uint64_t esize;
char ext[10];
hojas freq[256];
uint64_t ubits;
unsigned char *codex = NULL;
/****************/

huff build(huff bosque[]);
void dicgen(huff posicion, unsigned char path[], uint64_t depth, unsigned char *dic[]);
void codif(unsigned char *Aux, int *bitPos, unsigned char *dic[]);
boolean write(FILE *create, uint64_t *csize);
void mins(huff a[], int nodos, int *x, int *y);
int menor(huff a, huff b);
void liberarArbol(huff arbol);

int main(int argc, char const *argv[])
{
    unsigned char *path = malloc(sizeof(unsigned char) * 257);
    unsigned char **dic = calloc(256, sizeof(unsigned char*));
    huff *bosque = (huff *)malloc(sizeof(huff) * 256);
    huff arbol;
    uint64_t csize = 0;
    ubits = 0;
    int nodos = 0;
    int i = 0;
    int j = 0;
    int r = 0;
    unsigned char Aux;
    char resultado[512] = "";

    FILE *mainfile = fopen(argv[1], "rb");
    if (!mainfile)
    {
        printf("Error al abrir el archivo\n");
        exit(-1);
    }

    char *punto = strrchr(argv[1], '.');
    if (punto != NULL)
    {
        int len = punto - argv[1];
        strncpy(nombre, argv[1], len);
        nombre[len] = '\0';
        strncpy(ext, punto + 1, 9);
        ext[9] = '\0';
        esize = strlen(ext);
    }

    strcpy(resultado, nombre);
    strcat(resultado, ".shul");
    FILE *create = fopen(resultado, "wb");

    while (fread(&Aux, 1, 1, mainfile) == 1)
    {
        freq[Aux].rep++;
        freq[Aux].ch = Aux;
    }
    rewind(mainfile);

    arbol = build(bosque);
    free(bosque);

    for (int i = 0; i < 256; i++)
    {
        dic[i] = calloc(257, sizeof(unsigned char));
    }

    dicgen(arbol, path, 0, dic);
    free(path);
    csize = (ubits + 8 - 1) / 8;
    codex = calloc(sizeof(unsigned char) * csize, sizeof(unsigned char));

    while (fread(&Aux, 1, 1, mainfile) == 1)
    {
        codif(&Aux, &r, dic);
    }

    for (int i = 0; i < 256; i++)
    {
        free(dic[i]);
    }
    free(dic);
    liberarArbol(arbol);

    write(create, &csize);
    fclose(mainfile);
    fclose(create);
    return 0;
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

void dicgen(huff posicion, unsigned char path[], uint64_t depth, unsigned char *dic[])
{
    if (posicion == NULL)
    {
        return;
    }
    if (posicion->hijoIzq == NULL && posicion->hijoDer == NULL)
    {
        ubits += (freq[posicion->ch].rep * depth);
        int i = 0;
        while (i < depth)
        {
            dic[posicion->ch][i] = path[i];
            i++;
        }
        dic[posicion->ch][i] = '\0';
        return;
    }
    path[depth] = '0';
    dicgen(posicion->hijoIzq, path, depth + 1, dic);
    path[depth] = '1';
    dicgen(posicion->hijoDer, path, depth + 1, dic);
}

void codif(unsigned char *Aux, int *bitPos, unsigned char *dic[])
{
    for (int i = 0; dic[*(Aux)][i] != '\0'; i++)
    {
        int byteIndex = (*(bitPos)) / 8;
        int bitIndex = 7 - ((*(bitPos)) % 8);
        if(dic[*(Aux)][i] == '1')
        {
            codex[byteIndex] |= (1 << bitIndex);
        }
        (*(bitPos))++;
    }
}

boolean write(FILE *create, uint64_t *csize)
{
    unsigned char shul[4] = {'S', 'H', 'U', 'L'};
    fwrite(shul, sizeof(unsigned char), 4, create);
    fwrite(&esize, sizeof(uint64_t), 1, create);
    fwrite(ext, sizeof(unsigned char), esize, create);
    for (int i = 0; i < 256; i++)
    {
        fwrite(&(freq[i].rep), sizeof(uint64_t), 1, create);
    }
    fwrite(&ubits, sizeof(uint64_t), 1, create);
    fwrite(codex, sizeof(unsigned char), *(csize), create);
    return true;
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