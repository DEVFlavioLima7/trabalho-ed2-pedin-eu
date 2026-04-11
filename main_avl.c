#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "estruturas.h"
#include "avl_utils.h"
#include "assinantesAVL.h"
#include "assinaturasAVL.h"
#include "livrosAVL.h"
#include "formas.h" 

// Função auxiliar para limpar o buffer com segurança
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Função para limpar espaços, tabs e enters do final da string
void limparString(char *str) {
    str[strcspn(str, " \n\r\t")] = 0;
}

int main() {
    Assinante* raizAssinantes = NULL; 
    Assinatura* raizVendas = NULL; 
    FormaAssinatura* listaFormas = NULL; 
    
    Genero listaGeneros[10];
    int total_generos = 0;

    int opcao, cod_f, cod_g, ano_p;
    char cpf[15], nome[100], data_venc[11], data_hoje[11];
    char nome_g[50], isbn[20], titulo[100];
    float v_men, valor_pago;

    do {
        printf("\n--- CLUBE DO LIVRO (UFPI) - VERSAO AVL ---");
        printf("\n1 - Cadastrar Assinante (AVL)");
        printf("\n2 - Cadastrar Forma de Assinatura (Lista)");
        printf("\n3 - EFETUAR ASSINATURA/VENDA (AVL - Item III)");
        printf("\n4 - Relatorios (Mostrar Tudo)");
        printf("\n5 - Cadastrar Genero e Livro (Item IV)");
        printf("\n6 - Remover Assinatura Vencida (Item XIV)");
        printf("\n7 - Mostrar Assinaturas por Forma (Item viii)");
        printf("\n8 - Mostrar Generos Assinados Ativos (Item xi)");
        printf("\n9 - Consultar Vencimento por CPF (Item xiii)");
        printf("\n10 - Remover Assinante (Trava Item xv)");
        printf("\n0 - Sair");
        printf("\nEscolha uma opcao: ");
        
        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            continue;
        }
        limparBuffer();

        switch(opcao) {
            case 1:
                printf("\n--- Novo Assinante (AVL) ---");
                printf("CPF: "); fgets(cpf, 15, stdin); limparString(cpf);
                printf("Nome: "); fgets(nome, 100, stdin); nome[strcspn(nome, "\n")] = 0;
                raizAssinantes = inserirAssinanteAVL(raizAssinantes, cpf, nome, "Endereco UFPI", "01/01/2000");
                break;

            case 2:
                if (total_generos == 0) {
                    printf("\n[Erro] Bloqueado: Cadastre um genero primeiro.\n");
                } else {
                    printf("\n--- Nova Forma de Assinatura ---");
                    printf("Codigo: "); scanf("%d", &cod_f);
                    printf("Valor Mensal: "); scanf("%f", &v_men);
                    limparBuffer();
                    listaFormas = inserirForma(listaFormas, cod_f, 1, 1, "Plano Base", "Capa Dura", v_men, v_men*12);
                    printf("Forma cadastrada com sucesso!\n");
                }
                break;

            case 3:
                printf("\n--- Efetuar Assinatura (Venda AVL) ---");
                printf("CPF do Assinante: "); fgets(cpf, 15, stdin); limparString(cpf);
                printf("Codigo da Forma: "); scanf("%d", &cod_f); limparBuffer();
                printf("Data Vencimento (DD/MM/AAAA): "); fgets(data_venc, 11, stdin); limparString(data_venc);
                printf("Valor a Pagar: "); scanf("%f", &valor_pago); limparBuffer();
                raizVendas = inserirAssinaturaAVL(raizVendas, cpf, cod_f, "06/04/2026", data_venc, valor_pago);
                break;

            case 4: 
                printf("\n=== RELATORIOS DO SISTEMA (AVL) ===");
                printf("\n[ASSINANTES]:"); mostrarAssinantesAVL(raizAssinantes);
                printf("\n[FORMAS]:"); mostrarFormas(listaFormas);
                printf("\n[ASSINATURAS]:\n"); mostrarAssinaturasAVL(raizVendas);
                printf("\n[GENEROS E LIVROS]:");
                for(int i = 0; i < total_generos; i++) {
                    printf("\n\nGenero: %s", listaGeneros[i].nome_genero);
                    mostrarLivrosEmOrdemAVL(listaGeneros[i].raiz_livros);
                }
                break;

            case 5:
                printf("\n--- Cadastro de Genero e Livro ---");
                printf("Cod Genero: "); scanf("%d", &cod_g); limparBuffer();
                
                int indice = -1;
                for(int i=0; i<total_generos; i++) {
                    if(listaGeneros[i].codigo_genero == cod_g) indice = i;
                }

                printf("ISBN: "); fgets(isbn, 20, stdin); limparString(isbn);
                printf("Titulo: "); fgets(titulo, 100, stdin); titulo[strcspn(titulo, "\n")] = 0;
                printf("Ano: "); scanf("%d", &ano_p); limparBuffer();
                
                if (indice != -1) {
                    listaGeneros[indice].raiz_livros = inserirLivroAVL(listaGeneros[indice].raiz_livros, isbn, titulo, "Autor", "Editora", ano_p, "1a");
                } else if (total_generos < 10) {
                    printf("Nome do Novo Genero: "); fgets(nome_g, 50, stdin); nome_g[strcspn(nome_g, "\n")] = 0;
                    listaGeneros[total_generos].codigo_genero = cod_g;
                    strcpy(listaGeneros[total_generos].nome_genero, nome_g);
                    listaGeneros[total_generos].raiz_livros = inserirLivroAVL(NULL, isbn, titulo, "Autor", "Editora", ano_p, "1a");
                    total_generos++;
                }
                break;

            case 6:
                printf("\n--- Remover Assinatura Vencida ---");
                printf("CPF: "); fgets(cpf, 15, stdin); limparString(cpf);
                printf("Data de Hoje (DD/MM/AAAA): "); fgets(data_hoje, 11, stdin); limparString(data_hoje);
                raizVendas = removerAssinaturaVencidaAVL(raizVendas, cpf, data_hoje);
                break;

            case 7:
                printf("\n--- Filtrar Assinaturas por Forma ---");
                printf("Digite o Codigo da Forma: "); scanf("%d", &cod_f); limparBuffer();
                mostrarPorFormaAVL(raizVendas, cod_f);
                break;

            case 8:
                printf("\n--- Generos Assinados Ativos ---");
                mostrarGenerosAssinadosAVL(raizVendas, listaFormas);
                break;

            case 9:
                printf("\n--- Consultar Vencimento por CPF ---");
                printf("CPF: "); fgets(cpf, 15, stdin); limparString(cpf);
                mostrarVencimentoPorCPFAVL(raizVendas, cpf);
                break;

            case 10:
                printf("\n--- Remover Assinante (Trava Item xv) ---");
                printf("CPF para exclusao: "); fgets(cpf, 15, stdin); limparString(cpf);
                // Chama a função da AVL que verifica se há assinaturas ativas
                raizAssinantes = removerAssinanteComTravaAVL(raizAssinantes, raizVendas, cpf);
                break;

            case 0:
                printf("\nEncerrando e liberando memoria...");
                liberarAssinantesAVL(raizAssinantes);
                liberarAssinaturasAVL(raizVendas);
                liberarFormas(listaFormas);
                for(int i = 0; i < total_generos; i++) {
                    liberarLivrosAVL(listaGeneros[i].raiz_livros);
                }
                printf("\nMemoria limpa. Ate logo!\n");
                break;
                
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 0);

    return 0;
}