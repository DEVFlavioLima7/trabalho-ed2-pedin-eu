#include "assinaturasAVL.h"
#include "avl_utils.h"
#include "formas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int dataVencida(char data_venc[], char data_hoje[]) {
    int d_v, m_v, a_v;
    int d_h, m_h, a_h;

    if (sscanf(data_venc, "%d/%d/%d", &d_v, &m_v, &a_v) != 3) return 0;
    if (sscanf(data_hoje, "%d/%d/%d", &d_h, &m_h, &a_h) != 3) return 0;

    if (a_h > a_v) return 1;
    if (a_h < a_v) return 0;
    if (m_h > m_v) return 1;
    if (m_h < m_v) return 0;
    
    return (d_h >= d_v);
}

static Assinatura* noMinimo(Assinatura* no) {
    Assinatura* atual = no;
    while (atual->esq != NULL) atual = atual->esq;
    return atual;
}


Assinatura* inserirAssinaturaAVL(Assinatura* no, char cpf[], int cod_f, char data_a[], char data_v[], float valor) {
    if (no == NULL) {
        Assinatura* novo = (Assinatura*)malloc(sizeof(Assinatura));
        if (novo == NULL) return NULL;
        strcpy(novo->cpf_assinante, cpf); 
        novo->codigo_forma = cod_f;
        strcpy(novo->data_assinatura, data_a); 
        strcpy(novo->data_vencimento, data_v);
        novo->valor_assinatura = valor; 
        novo->altura = 1; 
        novo->esq = novo->dir = NULL;
        return novo;
    }

    if (strcmp(cpf, no->cpf_assinante) < 0) 
        no->esq = inserirAssinaturaAVL(no->esq, cpf, cod_f, data_a, data_v, valor);
    else if (strcmp(cpf, no->cpf_assinante) > 0) 
        no->dir = inserirAssinaturaAVL(no->dir, cpf, cod_f, data_a, data_v, valor);
    else 
        return no;

    // Atualiza altura
    no->altura = 1 + maximo(alturaAssinatura(no->esq), alturaAssinatura(no->dir));

    // BALANCEAMENTO MODULAR (Chama a função centralizada)
    balancearAssinatura(&no);

    return no;
}

/**
 * ITEM xiv: REMOVER ASSINATURA VENCIDA (Remoção AVL Modular)
 */
Assinatura* removerAssinaturaVencidaAVL(Assinatura* raiz, char cpf[], char data_hoje[]) {
    if (raiz == NULL) return raiz;

    if (strcmp(cpf, raiz->cpf_assinante) < 0)
        raiz->esq = removerAssinaturaVencidaAVL(raiz->esq, cpf, data_hoje);
    else if (strcmp(cpf, raiz->cpf_assinante) > 0)
        raiz->dir = removerAssinaturaVencidaAVL(raiz->dir, cpf, data_hoje);
    else {
        // Encontrou o nó, agora verifica a data
        if (dataVencida(raiz->data_vencimento, data_hoje)) {
            if ((raiz->esq == NULL) || (raiz->dir == NULL)) {
                Assinatura* temp = raiz->esq ? raiz->esq : raiz->dir;
                if (temp == NULL) {
                    temp = raiz;
                    raiz = NULL;
                } else {
                    *raiz = *temp;
                }
                free(temp);
                printf("\n[Sucesso] Assinatura vencida removida!\n");
            } else {
                Assinatura* temp = noMinimo(raiz->dir);
                strcpy(raiz->cpf_assinante, temp->cpf_assinante);
                raiz->dir = removerAssinaturaVencidaAVL(raiz->dir, temp->cpf_assinante, data_hoje);
            }
        } else {
            printf("\n[Aviso] Assinatura %s ainda nao venceu.\n", raiz->data_vencimento);
            return raiz;
        }
    }

    if (raiz == NULL) return raiz;

    // Atualiza altura
    raiz->altura = 1 + maximo(alturaAssinatura(raiz->esq), alturaAssinatura(raiz->dir));

    // BALANCEAMENTO MODULAR
    balancearAssinatura(&raiz);

    return raiz;
}

/**
 * ITEM viii: MOSTRAR ASSINATURAS POR FORMA
 */
void mostrarPorFormaAVL(Assinatura* raiz, int cod_f) {
    if (raiz != NULL) {
        mostrarPorFormaAVL(raiz->esq, cod_f);
        if (raiz->codigo_forma == cod_f) {
            printf("CPF: %s | Valor: %.2f | Vencimento: %s\n", 
                   raiz->cpf_assinante, raiz->valor_assinatura, raiz->data_vencimento);
        }
        mostrarPorFormaAVL(raiz->dir, cod_f);
    }
}


void mostrarGenerosAssinadosAVL(Assinatura* raiz, FormaAssinatura* listaFormas) {
    if (raiz == NULL) return;
    mostrarGenerosAssinadosAVL(raiz->esq, listaFormas);
    
    FormaAssinatura* f = buscarForma(listaFormas, raiz->codigo_forma);
    if (f != NULL) {
        printf("- Genero Ativo: %s (Assinante: %s)\n", f->generos_escolhidos, raiz->cpf_assinante);
    }
    mostrarGenerosAssinadosAVL(raiz->dir, listaFormas);
}


void mostrarVencimentoPorCPFAVL(Assinatura* raiz, char cpf[]) {
    if (raiz == NULL) {
        printf("\n[Aviso] CPF %s nao possui assinatura ativa.\n", cpf);
        return;
    }
    int comp = strcmp(cpf, raiz->cpf_assinante);
    if (comp == 0) {
        printf("\n>>> CPF: %s | Vencimento: %s\n", raiz->cpf_assinante, raiz->data_vencimento);
    } else if (comp < 0) {
        mostrarVencimentoPorCPFAVL(raiz->esq, cpf);
    } else {
        mostrarVencimentoPorCPFAVL(raiz->dir, cpf);
    }
}


Assinatura* buscarAssinaturaPorCPFAVL(Assinatura* raiz, char cpf[]) {
    if (raiz == NULL) return NULL;
    int comp = strcmp(cpf, raiz->cpf_assinante);
    if (comp == 0) return raiz;
    if (comp < 0) return buscarAssinaturaPorCPFAVL(raiz->esq, cpf);
    return buscarAssinaturaPorCPFAVL(raiz->dir, cpf);
}



void mostrarAssinaturasAVL(Assinatura* raiz) {
    if (raiz != NULL) {
        mostrarAssinaturasAVL(raiz->esq);
        printf("CPF: %s | Forma: %d | Vencimento: %s\n", 
                raiz->cpf_assinante, raiz->codigo_forma, raiz->data_vencimento);
        mostrarAssinaturasAVL(raiz->dir);
    }
}

void liberarAssinaturasAVL(Assinatura* raiz) {
    if (raiz != NULL) {
        liberarAssinaturasAVL(raiz->esq);
        liberarAssinaturasAVL(raiz->dir);
        free(raiz);
    }
}