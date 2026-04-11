#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Importando as bibliotecas do projeto
#include "livrosABB.h"
#include "livrosAVL.h"
#include "avl_utils.h"

// Mantendo os 15 mil elementos para garantir que a ABB fique lenta
#define QTD_ELEMENTOS 15000  
#define REPETICOES_BUSCA 30  

int main() {
    LivroABB* raizABB = NULL;
    Livro* raizAVL = NULL;
    clock_t t_ini, t_fim;
    double tempo_ins_abb, tempo_ins_avl;
    double tempo_busca_abb = 0, tempo_busca_avl = 0;
    char isbn_busca[20];

    printf("\n===============================================");
    printf("\n   EXPERIMENTO DE PERFORMANCE: ABB vs AVL");
    printf("\n   Quantidade de elementos: %d", QTD_ELEMENTOS);
    printf("\n===============================================\n");

    // --- (A) TESTE DE INSERÇÃO ---
    // Inserindo dados de forma SEQUENCIAL para forçar a lentidão da ABB

    // 1. Inserindo na ABB (Pior caso: O(n^2) total)
    t_ini = clock();
    for (int i = 0; i < QTD_ELEMENTOS; i++) {
        char isbn[20]; sprintf(isbn, "%05d", i);
        // A ABB percorre todos os 'i' nós anteriores antes de inserir o novo
        raizABB = inserirLivroABB(raizABB, isbn, "Titulo", "Autor");
    }
    t_fim = clock();
    tempo_ins_abb = ((double)(t_fim - t_ini)) / CLOCKS_PER_SEC;

    // 2. Inserindo na AVL (Mantém O(n log n) total devido às rotações)
    t_ini = clock();
    for (int i = 0; i < QTD_ELEMENTOS; i++) {
        char isbn[20]; sprintf(isbn, "%05d", i);
        // A AVL rotaciona e mantém a altura baixa, por isso termina muito antes
        raizAVL = inserirLivroAVL(raizAVL, isbn, "Titulo", "Autor", "Editora", 2026, "1a");
    }
    t_fim = clock();
    tempo_ins_avl = ((double)(t_fim - t_ini)) / CLOCKS_PER_SEC;

    // --- (B) TESTE DE BUSCA (Média de 30 repetições) ---

    // 1. Busca na ABB
    t_ini = clock();
    for (int r = 0; r < REPETICOES_BUSCA; r++) {
        for (int i = QTD_ELEMENTOS - 10; i < QTD_ELEMENTOS; i++) {
            sprintf(isbn_busca, "%05d", i);
            buscarLivroABB(raizABB, isbn_busca);
        }
    }
    t_fim = clock();
    tempo_busca_abb = (((double)(t_fim - t_ini)) / CLOCKS_PER_SEC) / REPETICOES_BUSCA;

    // 2. Busca na AVL
    t_ini = clock();
    for (int r = 0; r < REPETICOES_BUSCA; r++) {
        for (int i = QTD_ELEMENTOS - 10; i < QTD_ELEMENTOS; i++) {
            sprintf(isbn_busca, "%05d", i);
            buscarLivroAVL(raizAVL, isbn_busca);
        }
    }
    t_fim = clock();
    tempo_busca_avl = (((double)(t_fim - t_ini)) / CLOCKS_PER_SEC) / REPETICOES_BUSCA;

    // --- RELATÓRIO FINAL ---
    printf("\n--- RESULTADOS DO TESTE ---");
    printf("\nINSERCAO:");
    printf("\n  - Tempo ABB: %f segundos", tempo_ins_abb);
    printf("\n  - Tempo AVL: %f segundos", tempo_ins_avl);
    
    printf("\n\nBUSCA (Media de %d rodadas):", REPETICOES_BUSCA);
    printf("\n  - Tempo ABB: %f segundos", tempo_busca_abb);
    printf("\n  - Tempo AVL: %f segundos", tempo_busca_avl);
    printf("\n-----------------------------------------------\n");

    // Liberação de memória
    liberarABB(raizABB);
    liberarLivrosAVL(raizAVL);

    return 0;
}