#ifndef GENEROS_H
#define GENEROS_H
#include "estruturas.h"


Livro* criarNoLivro(char ISBN[], char titulo[], char autor[], char editora[], int ano, char edicao[]);

Livro* inserirLivro(Livro* raiz, char ISBN[], char titulo[], char autor[], char editora[], int ano, char edicao[]);

void mostrarLivrosEmOrdem(Livro* raiz);

int buscarIndiceGenero(Genero lista[], int total, int codigo_genero);

int inserirGenero(Genero lista[], int *total, int codigo_genero, char nome_genero[], char ISBN[], char titulo[], char autor[], char editora[], int ano, char edicao[]);

void mostrarTodosGenerosELivros(Genero lista[], int total);

#endif