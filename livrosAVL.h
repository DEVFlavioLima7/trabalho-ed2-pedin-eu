#ifndef LIVROS_AVL_H
#define LIVROS_AVL_H

#include "estruturas.h"
#include "avl_utils.h"

// --- ESTRUTURA E AUXILIARES ---
int alturaLivro(Livro* n);
int FB_Livro(Livro* n);

/**
 * ITEM v: CADASTRAR LIVROS
 * Insere um livro na árvore AVL do gênero correspondente.
 * Organizado pelo ISBN, não permite repetidos[cite: 22].
 */
Livro* inserirLivroAVL(Livro* no, char isbn[], char titulo[], char autor[], char edit[], int ano, char edic[]);

/**
 * ITEM xii: MOSTRAR LIVROS DE UM GÊNERO
 * Percorre a árvore AVL de um gênero específico em ordem[cite: 29].
 */
void mostrarLivrosEmOrdemAVL(Livro* raiz);

/**
 * BUSCA DE LIVROS (Para o Exercício 3)
 * Busca um livro pelo ISBN para medir o tempo de execução[cite: 37].
 */
Livro* buscarLivroAVL(Livro* raiz, char isbn[]);

void liberarLivrosAVL(Livro* raiz);

#endif