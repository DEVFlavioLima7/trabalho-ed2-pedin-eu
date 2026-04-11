#include "livrosAVL.h"
#include "avl_utils.h" // Importante: aqui estão as ferramentas de balanceamento
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * ITEM v: CADASTRAR LIVROS (Inserção AVL Modularizada)
 * Note como o código ficou limpo seguindo o padrão da aula.
 */
Livro* inserirLivroAVL(Livro* no, char isbn[], char titulo[], char autor[], char edit[], int ano, char edic[]) {
    
    // 1. Inserção padrão de Árvore Binária de Busca (BST)
    if (no == NULL) {
        Livro* novo = (Livro*)malloc(sizeof(Livro));
        if (novo == NULL) return NULL;

        strcpy(novo->ISBN, isbn);
        strcpy(novo->titulo, titulo);
        strcpy(novo->autor, autor);
        strcpy(novo->editora, edit);
        novo->ano_publicacao = ano;
        strcpy(novo->edicao, edic);
        
        novo->altura = 1; 
        novo->esq = novo->dir = NULL;
        return novo;
    }

    if (strcmp(isbn, no->ISBN) < 0) {
        no->esq = inserirLivroAVL(no->esq, isbn, titulo, autor, edit, ano, edic);
    } else if (strcmp(isbn, no->ISBN) > 0) {
        no->dir = inserirLivroAVL(no->dir, isbn, titulo, autor, edit, ano, edic);
    } else {
        return no; // ISBN já existe, não insere duplicado
    }

    // 2. Atualiza a altura do nó pai usando a função do avl_utils
    no->altura = 1 + maximo(alturaLivro(no->esq), alturaLivro(no->dir));

    // 3. BALANCEAMENTO (Chamada modular conforme o quadro da professora)
    // Passamos o endereço do nó (&no) para que a função altere a raiz se houver rotação
    balancearLivro(&no);

    return no;
}

/**
 * ITEM xii: MOSTRAR LIVROS (Percurso em Ordem)
 */
void mostrarLivrosEmOrdemAVL(Livro* raiz) {
    if (raiz != NULL) {
        mostrarLivrosEmOrdemAVL(raiz->esq);
        printf("   ISBN: %s | Titulo: %s | Autor: %s\n", raiz->ISBN, raiz->titulo, raiz->autor);
        mostrarLivrosEmOrdemAVL(raiz->dir);
    }
}

/**
 * BUSCA: Localiza um livro pelo ISBN
 */
Livro* buscarLivroAVL(Livro* raiz, char isbn[]) {
    if (raiz == NULL || strcmp(isbn, raiz->ISBN) == 0)
        return raiz;

    if (strcmp(isbn, raiz->ISBN) < 0)
        return buscarLivroAVL(raiz->esq, isbn);

    return buscarLivroAVL(raiz->dir, isbn);
}

/**
 * LIBERAÇÃO: Limpa a memória da árvore (Pós-Ordem)
 */
void liberarLivrosAVL(Livro* raiz) {
    if (raiz != NULL) {
        liberarLivrosAVL(raiz->esq);
        liberarLivrosAVL(raiz->dir);
        free(raiz);
    }
}