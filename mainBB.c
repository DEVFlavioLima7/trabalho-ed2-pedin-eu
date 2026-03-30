#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assinantes.h"
#include "formas.h"
#include "cadAssinaturas.h" // Novo include para o Item III

int main() {
    // Cabeças das estruturas (Raízes e Início da Lista)
    Assinante* raizAssinantes = NULL; 
    FormaAssinatura* listaFormas = NULL; 
    Assinatura* raizVendas = NULL; // Árvore de Assinaturas (Item III)
    
    int opcao, total_generos = 1; // Temporário para testes

    // Variáveis auxiliares de leitura
    char cpf[15], nome[100], endereco[150], data_nasc[11];
    int cod_f, liv_m, gen_m;
    char gen_esc[100], encad[20];
    float v_men, v_anu;
    
    // Auxiliares específicas para a Venda (Item III)
    char data_venc[11];
    float valor_pago;

    do {
        printf("\n--- CLUBE DO LIVRO (UFPI) ---");
        printf("\n1 - Cadastrar Assinante (ABB)");
        printf("\n2 - Cadastrar Forma de Assinatura (Lista)");
        printf("\n3 - EFETUAR ASSINATURA/VENDA (ABB - Item III)");
        printf("\n4 - Relatorios (Mostrar Tudo)");
        printf("\n0 - Sair");
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);
        setbuf(stdin, NULL); 

        switch(opcao) {
            case 1:
                printf("\n--- Novo Assinante ---");
                printf("CPF: "); fgets(cpf, 15, stdin); cpf[strcspn(cpf, "\n")] = 0;
                printf("Nome: "); fgets(nome, 100, stdin); nome[strcspn(nome, "\n")] = 0;
                // ... (restante da leitura do assinante)
                raizAssinantes = inserirAssinante(raizAssinantes, cpf, nome, "Rua Exemplo", "01/01/2000");
                break;

            case 2:
                printf("\n--- Nova Forma de Assinatura ---");
                printf("Codigo: "); scanf("%d", &cod_f);
                printf("Valor Mensal: "); scanf("%f", &v_men);
                setbuf(stdin, NULL);
                listaFormas = inserirForma(listaFormas, cod_f, 1, 1, "Geral", "Capa Dura", v_men, v_men*12);
                break;

            case 3:
                printf("\n--- Efetuar Assinatura (Venda) ---");
                printf("CPF do Assinante: ");
                fgets(cpf, 15, stdin); cpf[strcspn(cpf, "\n")] = 0;
                
                printf("Codigo da Forma Escolhida: ");
                scanf("%d", &cod_f);
                setbuf(stdin, NULL);
                
                printf("Data Vencimento (dd/mm/aaaa): ");
                fgets(data_venc, 11, stdin); data_venc[strcspn(data_venc, "\n")] = 0;
                
                printf("Valor a Pagar: ");
                scanf("%f", &valor_pago);

                // Chama a função que valida CPF e Código da Forma
                raizVendas = inserirAssinatura(raizVendas, cpf, cod_f, "26/03/2026", data_venc, valor_pago, raizAssinantes, listaFormas);
                break;

            case 4:
                printf("\n--- EXIBINDO DADOS DO SISTEMA ---");
                printf("\n[ASSINANTES]:"); mostrarAssinantes(raizAssinantes);
                printf("\n[FORMAS]:"); mostrarFormas(listaFormas);
                printf("\n[VENDAS ATIVAS]:"); mostrarAssinaturasEfetuadas(raizVendas);
                break;

            case 0: printf("Saindo...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 0);                                   

    return 0;
}