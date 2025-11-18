// conta.c

#include "conta.h"
#include <stdlib.h> // Para EXIT_SUCCESS/FAILURE (se for usar)

// --- Implementação das Funções de Busca (Auxiliares) ---

/* Busca uma conta pelo número. Retorna o índice ou -1. */
int encontrar_conta_por_numero(const Conta contas[], int qtd, int numero) {
    for (int i = 0; i < qtd; i++) {
        if (contas[i].numero == numero && contas[i].status == ATIVA) {
            return i;
        }
    }
    return -1;
}

/* Busca uma conta pelo CPF. Retorna o índice ou -1. */
int encontrar_conta_por_cpf(const Conta contas[], int qtd, const char* cpf) {
    if (cpf == NULL) return -1;

    for (int i = 0; i < qtd; i++) {
        // Usa strcmp para comparação de strings (CPF) e verifica se a conta está ATIVA
        if (strcmp(contas[i].cpf, cpf) == 0 && contas[i].status == ATIVA) {
            return i;
        }
    }
    return -1;
}

// --- Implementação da Abertura de Conta ---

/* Cria uma nova conta. Retorna 1 (sucesso) ou 0 (falha). */
int abrir_conta(Conta contas[], int* qtd, int proximo_numero,
                const char* nome, const char* cpf,
                const char* agencia, const char* telefone) {

    // 1. Validação: Vetor cheio?
    if (*qtd >= MAX_CONTAS) {
        printf("Erro: Limite maximo de contas atingido. [%d]\n", MAX_CONTAS);
        return 0;
    }

    // 2. Validação: CPF já existe em conta ATIVA?
    if (encontrar_conta_por_cpf(contas, *qtd, cpf) != -1) {
        printf("Erro: CPF ja cadastrado em conta ATIVA.\n");
        return 0;
    }

    // 3. Cadastra a nova conta
    int novo_indice = *qtd;

    contas[novo_indice].numero = proximo_numero;
    contas[novo_indice].saldo = 0.0;
    contas[novo_indice].status = ATIVA;

    // Copia as strings de forma segura
    strncpy(contas[novo_indice].nome, nome, TAM_NOME - 1);
    contas[novo_indice].nome[TAM_NOME - 1] = '\0';

    strncpy(contas[novo_indice].cpf, cpf, TAM_CPF - 1);
    contas[novo_indice].cpf[TAM_CPF - 1] = '\0';

    strncpy(contas[novo_indice].agencia, agencia, TAM_AGENCIA - 1);
    contas[novo_indice].agencia[TAM_AGENCIA - 1] = '\0';

    strncpy(contas[novo_indice].telefone, telefone, TAM_TELEFONE - 1);
    contas[novo_indice].telefone[TAM_TELEFONE - 1] = '\0';


    // 4. Incrementa o contador de contas
    (*qtd)++;
    return 1;
}

// (Implemente as outras funções aqui: depositar, sacar, etc.)
