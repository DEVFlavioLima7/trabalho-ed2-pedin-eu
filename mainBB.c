#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
#include "assinantes.h"
#include "formas.h"
#include "cadAssinaturas.h"
#include "generos.h"
#include "livrosABB.h" 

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
    // Cabeças das estruturas (ABB e Lista)
    Assinante* raizAssinantes = NULL; 
    FormaAssinatura* listaFormas = NULL; 
    Assinatura* raizVendas = NULL; 
    
    // Lista Estática de Gêneros
    Genero listaGeneros[10];
    int total_generos = 0; 

    int opcao; 
    char cpf[15], nome[100], data_venc[11], data_hoje[11];
    int cod_f, cod_g, ano_p;
    char nome_g[50], isbn[20], titulo[100];
    float v_men, valor_pago;

    do {
        printf("\n--- CLUBE DO LIVRO (UFPI) - VERSAO ABB ---");
        printf("\n1 - Cadastrar Assinante (ABB)");
        printf("\n2 - Cadastrar Forma de Assinatura (Lista)");
        printf("\n3 - EFETUAR ASSINATURA/VENDA (ABB)");
        printf("\n4 - Relatorios (Mostrar Tudo)");
        printf("\n5 - Cadastrar Genero e Primeiro Livro");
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
                printf("\n--- Novo Assinante (ABB) ---");
                printf("CPF: "); fgets(cpf, 15, stdin); limparString(cpf);
                printf("Nome: "); fgets(nome, 100, stdin); nome[strcspn(nome, "\n")] = 0;
                raizAssinantes = inserirAssinante(raizAssinantes, cpf, nome, "Rua Exemplo", "01/01/2000");
                break;

            case 2:
                if (total_generos == 0) {
                    printf("\n[Erro] Bloqueado: Cadastre um Genero primeiro (Opcao 5)!\n");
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
                printf("\n--- Efetuar Assinatura (Venda ABB) ---");
                printf("CPF do Assinante: "); fgets(cpf, 15, stdin); limparString(cpf);
                printf("Codigo da Forma: "); scanf("%d", &cod_f); limparBuffer();
                printf("Data Vencimento (AAAA/MM/DD): "); fgets(data_venc, 11, stdin); limparString(data_venc);
                printf("Valor a Pagar: "); scanf("%f", &valor_pago); limparBuffer();

                raizVendas = inserirAssinatura(raizVendas, cpf, cod_f, "2026/04/06", data_venc, valor_pago, raizAssinantes, listaFormas);
                break;

            case 4:
                printf("\n=== RELATORIOS DO SISTEMA (ABB) ===");
                printf("\n[ASSINANTES]:\n"); mostrarAssinantes(raizAssinantes);
                printf("\n[FORMAS]:\n"); mostrarFormas(listaFormas);
                printf("\n[VENDAS ATIVAS]:\n"); mostrarAssinaturasEfetuadas(raizVendas);
                printf("\n[GENEROS E LIVROS]:\n"); mostrarTodosGenerosELivros(listaGeneros, total_generos);
                break;

            case 5:
                printf("\n--- Cadastro de Genero e Livro (ABB) ---");
                printf("Cod Genero: "); scanf("%d", &cod_g); limparBuffer();
                printf("Nome Genero: "); fgets(nome_g, 50, stdin); nome_g[strcspn(nome_g, "\n")] = 0;
                printf("ISBN Livro: "); fgets(isbn, 20, stdin); limparString(isbn);
                printf("Titulo: "); fgets(titulo, 100, stdin); titulo[strcspn(titulo, "\n")] = 0;
                printf("Ano: "); scanf("%d", &ano_p); limparBuffer();
                
                inserirGenero(listaGeneros, &total_generos, cod_g, nome_g, isbn, titulo, "Autor", "Editora", ano_p, "1a");
                break;

            case 6:
                printf("\n--- Remover Assinatura Vencida (ABB) ---");
                printf("CPF do Assinante: "); fgets(cpf, 15, stdin); limparString(cpf);
                printf("Data Hoje (AAAA/MM/DD): "); fgets(data_hoje, 11, stdin); limparString(data_hoje);
                raizVendas = removerAssinaturaVencida(raizVendas, cpf, data_hoje);
                break;

            case 7:
                printf("\n--- Filtrar Assinaturas por Forma ---");
                printf("Codigo da Forma: "); scanf("%d", &cod_f); limparBuffer();
                mostrarPorForma(raizVendas, cod_f);
                break;

            case 8:
                printf("\n--- Generos com Assinaturas Ativas ---");
                mostrarGenerosAssinados(raizVendas, listaFormas);
                break;

            case 9:
                printf("\n--- Consultar Vencimento por CPF ---");
                printf("CPF: "); fgets(cpf, 15, stdin); limparString(cpf);
                mostrarVencimentoPorCPF(raizVendas, cpf);
                break;

            case 10:
                printf("\n--- Remover Assinante (Trava Item xv) ---");
                printf("CPF para exclusao: "); fgets(cpf, 15, stdin); limparString(cpf);
                // Chama a função que criamos com a busca cruzada
                raizAssinantes = removerAssinanteComTrava(raizAssinantes, raizVendas, cpf);
                break;

            case 0: 
                printf("\nLimpando memoria e encerrando sistema...\n");
                liberarAssinantesABB(raizAssinantes);
                liberarAssinaturasABB(raizVendas);
                liberarFormas(listaFormas);
                for(int i = 0; i < total_generos; i++) {
                    liberarABB((LivroABB*)listaGeneros[i].raiz_livros);
                }
                printf("Saindo com seguranca. Ate logo!\n"); 
                break;
                
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 0);

    return 0;
}