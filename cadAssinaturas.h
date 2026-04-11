#ifndef CADASSINATURAS_H
#define CADASSINATURAS_H

#include "estruturas.h"
#include "assinantes.h"
#include "formas.h"

// --- Funções Básicas de Árvore ---
Assinatura* criarNoAssinatura(char cpf_assinante[], int codigo_forma, char data_assinatura[], char data_vencimento[], float valor_assinatura);

Assinatura* inserirAssinatura(Assinatura* raiz, char cpf_assinante[], int codigo_forma, char data_assinatura[], char data_vencimento[], float valor_assinatura, Assinante* raizAssinantes, FormaAssinatura* listaFormas);

void mostrarAssinaturasEfetuadas(Assinatura* raiz);

void liberarAssinaturasABB(Assinatura* raiz);

Assinatura* buscarAssinaturaPorCPF(Assinatura* raiz, char cpf[]);

// Função auxiliar para remoção (Busca o sucessor)
Assinatura* menorNo(Assinatura* no);

// --- ITEM viii: Mostrar assinaturas de uma determinada forma ---
void mostrarPorForma(Assinatura* raiz, int cod_f);

// --- ITEM xi: Mostrar gêneros assinados ---
void mostrarGenerosAssinados(Assinatura* raiz, FormaAssinatura* listaFormas);

// --- ITEM xiii: Mostrar data de vencimento por CPF ---
void mostrarVencimentoPorCPF(Assinatura* raiz, char cpf[]);

// --- ITEM xiv: Remover assinatura se estiver vencida ---
Assinatura* removerAssinaturaVencida(Assinatura* raiz, char cpf[], char dataAtual[]);

#endif