// main.c

#include "conta.h" // Inclui as definições de Conta e os protótipos de funções
#include <stdlib.h>
#include <stdio.h>

// --- Variáveis de estado globais (vetor de contas) ---
// Estas variáveis gerenciam o estado do sistema.
Conta contas[MAX_CONTAS];
int quantidade_contas = 0;
int proximo_numero_conta = 1001;


// --- Funções de Leitura Auxiliares ---
// Funções para garantir que a entrada do usuário seja lida corretamente
void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void ler_string(const char* prompt, char* buffer, int max_len) {
    printf("%s", prompt);
    // Leitura segura da string
    if (fgets(buffer, max_len, stdin) != NULL) {
        // Remove o '\n' final (quebra de linha) se presente
        buffer[strcspn(buffer, "\n")] = 0;
    } else {
        buffer[0] = '\0'; // Limpa em caso de erro
    }
}


// --- Main ---

int main() {
    int opcao;

    printf("--- Sistema Bancario Simples ---\n");

    /* laço principal */
    do {
        printf("\n--------------------------------\n");
        printf("## Menu Principal ##\n");
        printf("1. Abrir conta\n");
        printf("2. Depositar\n");
        printf("3. Sacar\n");
        printf("4. Transferir\n");
        printf("5. Consultar saldo e dados\n");
        printf("6. Atualizar telefone e agencia\n");
        printf("7. Listar contas\n");
        printf("8. Encerrar conta\n");
        printf("9. Sair\n");
        printf("Escolha: ");

        // Limpa o buffer de entrada ANTES de ler o número, para evitar problemas
        limpar_buffer();
        
        // Tenta ler a opção do menu
        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida. Tente novamente.\n");
            continue; // Recomeça o loop
        }
        
        // Chamada das funções conforme a escolha
        switch (opcao) {
            case 1: { // Abrir conta
                char nome[TAM_NOME], cpf[TAM_CPF], agencia[TAM_AGENCIA], telefone[TAM_TELEFONE];

                // Os prompts de leitura agora usam a função segura 'ler_string'
                limpar_buffer(); // Limpa buffer antes da leitura de strings
                ler_string("Nome do Cliente: ", nome, TAM_NOME);
                ler_string("CPF: ", cpf, TAM_CPF);
                ler_string("Agencia: ", agencia, TAM_AGENCIA);
                ler_string("Telefone: ", telefone, TAM_TELEFONE);

                if (abrir_conta(contas, &quantidade_contas, proximo_numero_conta, nome, cpf, agencia, telefone)) {
                    printf("Sucesso! Conta %d aberta.\n", proximo_numero_conta);
                    proximo_numero_conta++;
                } else {
                    printf("Falha ao abrir a conta. Verifique os dados.\n");
                }
                break;
            }
            // Inclua os cases 2, 3, 4, 5, 6, 7 e 8 aqui, chamando as respectivas funções
            case 9: { // Sair
                printf("Programa encerrado. Ate mais!\n");
                break;
            }
            default:
                if (opcao != 9) {
                    printf("Opcao nao implementada ou invalida. Tente novamente.\n");
                }
                break;
        }

    } while (opcao != 9);

    return 0;
}
