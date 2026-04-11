#ifndef ASSINATURAS_AVL_H
#define ASSINATURAS_AVL_H

#include "estruturas.h"
#include "avl_utils.h"



/**
 * ITEM iii: CADASTRO DE ASSINATURA [cite: 19]
 * Insere em árvore AVL validando se o CPF e a Forma existem[cite: 20].
 */
Assinatura* inserirAssinaturaAVL(Assinatura* raiz, char cpf[], int cod_f, char data_a[], char data_v[], float valor);

/**
 * ITEM vii: RELATÓRIO GERAL [cite: 24]
 */
void mostrarAssinaturasAVL(Assinatura* raiz);

/**
 * ITEM viii: FILTRAR POR FORMA [cite: 25]
 * Mostra assinaturas de uma determinada forma informada pelo usuário.
 */
void mostrarPorFormaAVL(Assinatura* raiz, int cod_f);

Assinatura* buscarAssinaturaPorCPFAVL(Assinatura* raiz, char cpf[]);

/**
 * ITEM xiv: REMOVER VENCIDA [cite: 31]
 * Remove pelo CPF apenas se a data_vencimento < data_hoje.
 */
Assinatura* removerAssinaturaVencidaAVL(Assinatura* raiz, char cpf[], char data_hoje[]);

// --- ITEM viii: Mostrar assinaturas de uma determinada forma (AVL) ---
void mostrarPorFormaAVL(Assinatura* raiz, int cod_f);

// --- ITEM xi: Mostrar gêneros assinados (AVL) ---
void mostrarGenerosAssinadosAVL(Assinatura* raiz, FormaAssinatura* listaFormas);

// --- ITEM xiii: Mostrar data de vencimento por CPF (AVL) ---
void mostrarVencimentoPorCPFAVL(Assinatura* raiz, char cpf[]);

void liberarAssinaturasAVL(Assinatura* raiz);


#endif