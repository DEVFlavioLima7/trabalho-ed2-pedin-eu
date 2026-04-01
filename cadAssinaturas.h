#ifndef CADASSINATURAS_H
#define CADASSINATURAS_H
#include "estruturas.h"
#include "assinantes.h"
#include "formas.h"

Assinatura* criarNoAssinatura(char cpf_assinante[], int codigo_forma, char data_assinatura[], char data_vencimento[], float valor_assinatura);

Assinatura* inserirAssinatura(Assinatura* raiz, char cpf_assinante[], int codigo_forma, char data_assinatura[], char data_vencimento[], float valor_assinatura, Assinante* raizAssinantes, FormaAssinatura* listaFormas);

// Protótipo para o Item (xiv)
Assinatura* removerAssinaturaVencida(Assinatura* raiz, char cpf[], char dataAtual[]);

void mostrarAssinaturasEfetuadas(Assinatura* raiz);

#endif