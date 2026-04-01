#include "generos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- IMPLEMENTAÇÃO DOS LIVROS (ABB) ---

Livro* criarNoLivro(char ISBN[], char titulo[], char autor[], char editora[], int ano, char edicao[]) {
    Livro* novo = (Livro*)malloc(sizeof(Livro));
    if (novo != NULL) {
        strcpy(novo->ISBN, ISBN);
        strcpy(novo->titulo, titulo);
        strcpy(novo->autor, autor);
        strcpy(novo->editora, editora);
        novo->ano_publicacao = ano;
        strcpy(novo->edicao, edicao);
        novo->esq = NULL;
        novo->dir = NULL;
    }
    return novo;
}

Livro* inserirLivro(Livro* raiz, char ISBN[], char titulo[], char autor[], char editora[], int ano, char edicao[]) {
    if (raiz == NULL) {
        raiz = criarNoLivro(ISBN, titulo, autor, editora, ano, edicao);
    } else {
        if (strcmp(ISBN, raiz->ISBN) < 0) {
            raiz->esq = inserirLivro(raiz->esq, ISBN, titulo, autor, editora, ano, edicao);
        } else if (strcmp(ISBN, raiz->ISBN) > 0) {
            raiz->dir = inserirLivro(raiz->dir, ISBN, titulo, autor, editora, ano, edicao);
        }
    }
    return raiz;
}

// --- IMPLEMENTAÇÃO DOS GÊNEROS (LISTA ESTÁTICA) ---

int buscarIndiceGenero(Genero lista[], int total, int codigo_genero) {
    int indice = -1;
    for (int i = 0; i < total && indice == -1; i++) {
        if (lista[i].codigo_genero == codigo_genero) {
            indice = i;
        }
    }
    return indice;
}

int inserirGenero(Genero lista[], int *total, int codigo_genero, char nome_genero[], char ISBN[], char titulo[], char autor[], char editora[], int ano, char edicao[]) {
    int sucesso = 0;

    if (*total >= 10) {
        printf("\n[Erro] Vetor de generos lotado.\n");
    } else if (buscarIndiceGenero(lista, *total, codigo_genero) != -1) {
        printf("\n[Erro] Genero %d ja existe.\n", codigo_genero);
    } else {
        // Preenchimento da posição
        lista[*total].codigo_genero = codigo_genero;
        strcpy(lista[*total].nome_genero, nome_genero);
        lista[*total].raiz_livros = NULL;
        lista[*total].raiz_livros = inserirLivro(lista[*total].raiz_livros, ISBN, titulo, autor, editora, ano, edicao);

        (*total)++; 
        sucesso = 1;
        printf("\nGenero e Livro cadastrados com sucesso!\n");
    }
    return sucesso;
}

void mostrarTodosGenerosELivros(Genero lista[], int total) {
    if (total == 0) {
        printf("\nNenhum genero no sistema.\n");
    } else {
        for (int i = 0; i < total; i++) {
            printf("\nGENERO: %s (Cod: %d)", lista[i].nome_genero, lista[i].codigo_genero);
            mostrarLivrosEmOrdem(lista[i].raiz_livros);
        }
    }

}

void mostrarLivrosEmOrdem(Livro* raiz) {
    if (raiz != NULL) {
        mostrarLivrosEmOrdem(raiz->esq);
        printf("   > ISBN: %s | Titulo: %s\n", raiz->ISBN, raiz->titulo);
        mostrarLivrosEmOrdem(raiz->dir);
    }
}