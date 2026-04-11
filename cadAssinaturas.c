#include "cadAssinaturas.h"
#include "formas.h" // ADICIONADO para reconhecer buscarForma
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> 

// --- FUNÇÃO AUXILIAR DE DATA ---
int dataVencida(char dataVenc[], char dataHoje[]) {
    return (strcmp(dataVenc, dataHoje) < 0);
}

Assinatura* criarNoAssinatura(char cpf_assinante[], int codigo_forma, char data_assinatura[], char data_vencimento[], float valor_assinatura) {
    Assinatura* novo = (Assinatura*)malloc(sizeof(Assinatura));
    if (novo != NULL) {
        strcpy(novo->cpf_assinante, cpf_assinante);
        novo->codigo_forma = codigo_forma;
        strcpy(novo->data_assinatura, data_assinatura);
        strcpy(novo->data_vencimento, data_vencimento);
        novo->valor_assinatura = valor_assinatura;
        novo->esq = NULL;
        novo->dir = NULL;
    }
    return novo;
}

Assinatura* inserirAssinatura(Assinatura* raiz, char cpf_assinante[], int codigo_forma, char data_assinatura[], char data_vencimento[], float valor_assinatura, Assinante* raizAssinantes, FormaAssinatura* listaFormas) {
    Assinante* auxA = buscarAssinante(raizAssinantes, cpf_assinante);
    FormaAssinatura* auxF = buscarForma(listaFormas, codigo_forma);

    if (auxA == NULL) {
        printf("\n[Erro] Assinante com CPF %s nao encontrado!\n", cpf_assinante);
    } 
    else if (auxF == NULL) {
        printf("\n[Erro] Forma de Assinatura %d nao encontrada!\n", codigo_forma);
    } 
    else {
        if (raiz == NULL) {
            raiz = criarNoAssinatura(cpf_assinante, codigo_forma, data_assinatura, data_vencimento, valor_assinatura);
            printf("\nAssinatura realizada com sucesso para: %s\n", auxA->nome);
        } else {
            if (strcmp(cpf_assinante, raiz->cpf_assinante) < 0)
                raiz->esq = inserirAssinatura(raiz->esq, cpf_assinante, codigo_forma, data_assinatura, data_vencimento, valor_assinatura, raizAssinantes, listaFormas);
            else
                raiz->dir = inserirAssinatura(raiz->dir, cpf_assinante, codigo_forma, data_assinatura, data_vencimento, valor_assinatura, raizAssinantes, listaFormas);
        }
    }
    return raiz;
}

Assinatura* buscarAssinaturaPorCPF(Assinatura* raiz, char cpf[]) {
    if (raiz == NULL) return NULL;
    int comp = strcmp(cpf, raiz->cpf_assinante);
    if (comp == 0) return raiz;
    if (comp < 0) return buscarAssinaturaPorCPF(raiz->esq, cpf);
    return buscarAssinaturaPorCPF(raiz->dir, cpf);
}

void mostrarAssinaturasEfetuadas(Assinatura* raiz) {
    if (raiz != NULL) {
        mostrarAssinaturasEfetuadas(raiz->esq);
        printf("\nCPF Assinante: %s | Plano: %d | Vencimento: %s | Valor: %.2f", 
               raiz->cpf_assinante, raiz->codigo_forma, raiz->data_vencimento, raiz->valor_assinatura);
        mostrarAssinaturasEfetuadas(raiz->dir);
    }
}

Assinatura* menorNo(Assinatura* no) {
    Assinatura* atual = no;
    while (atual && atual->esq != NULL)
        atual = atual->esq;
    return atual;
}


void mostrarPorForma(Assinatura* raiz, int cod_f) {
    if (raiz == NULL) return;

    mostrarPorForma(raiz->esq, cod_f);
    if (raiz->codigo_forma == cod_f) {
        printf("\nCPF: %s | Vencimento: %s | Valor: %.2f", 
               raiz->cpf_assinante, raiz->data_vencimento, raiz->valor_assinatura);
    }
    mostrarPorForma(raiz->dir, cod_f);
}

// --- ITEM xi: Mostrar gêneros assinados ---
void mostrarGenerosAssinados(Assinatura* raiz, FormaAssinatura* listaFormas) {
    if (raiz == NULL) return;

    mostrarGenerosAssinados(raiz->esq, listaFormas);
    
    // CORREÇÃO: Busca a forma e usa o campo 'generos_escolhidos'
    FormaAssinatura* f = buscarForma(listaFormas, raiz->codigo_forma);
    if (f != NULL) {
        printf("\n- Genero Assinado: %s (Assinante: %s)", f->generos_escolhidos, raiz->cpf_assinante);
    }

    mostrarGenerosAssinados(raiz->dir, listaFormas);
}

// --- ITEM xiii: Mostrar data de vencimento por CPF ---
void mostrarVencimentoPorCPF(Assinatura* raiz, char cpf[]) {
    if (raiz == NULL) {
        printf("\n[Aviso] Nenhuma assinatura ativa encontrada para o CPF: %s", cpf);
        return;
    }
    
    int comp = strcmp(cpf, raiz->cpf_assinante);
    if (comp == 0) {
        printf("\n>>> CPF: %s | Data de Vencimento: %s", raiz->cpf_assinante, raiz->data_vencimento);
    } else if (comp < 0) {
        mostrarVencimentoPorCPF(raiz->esq, cpf);
    } else {
        mostrarVencimentoPorCPF(raiz->dir, cpf);
    }
}

// --- ITEM xiv: REMOÇÃO ---
Assinatura* removerAssinaturaVencida(Assinatura* raiz, char cpf[], char dataAtual[]) {
    if (raiz == NULL) {
        printf("\nAssinatura nao encontrada ou ja removida.\n");
        return raiz;
    }

    if (strcmp(cpf, raiz->cpf_assinante) < 0) {
        raiz->esq = removerAssinaturaVencida(raiz->esq, cpf, dataAtual);
    } else if (strcmp(cpf, raiz->cpf_assinante) > 0) {
        raiz->dir = removerAssinaturaVencida(raiz->dir, cpf, dataAtual);
    } 
    else {
        if (!dataVencida(raiz->data_vencimento, dataAtual)) {
            printf("\n[Erro] Assinatura do CPF %s ainda esta dentro da validade (Vence em: %s).\n", 
                   cpf, raiz->data_vencimento);
            return raiz;
        }
        
        if (raiz->esq == NULL) {
            Assinatura* temp = raiz->dir;
            free(raiz);
            printf("\nAssinatura removida com sucesso!\n");
            return temp;
        } else if (raiz->dir == NULL) {
            Assinatura* temp = raiz->esq;
            free(raiz);
            printf("\nAssinatura removida com sucesso!\n");
            return temp;
        }

        Assinatura* temp = menorNo(raiz->dir);
        strcpy(raiz->cpf_assinante, temp->cpf_assinante);
        raiz->codigo_forma = temp->codigo_forma;
        strcpy(raiz->data_assinatura, temp->data_assinatura);
        strcpy(raiz->data_vencimento, temp->data_vencimento);
        raiz->valor_assinatura = temp->valor_assinatura;

        raiz->dir = removerAssinaturaVencida(raiz->dir, temp->cpf_assinante, dataAtual);
    }
    return raiz;
}

void liberarAssinaturasABB(Assinatura* raiz) {
    if (raiz != NULL) {
        liberarAssinaturasABB(raiz->esq);
        liberarAssinaturasABB(raiz->dir);
        free(raiz);
    }
}