// conta.h

#ifndef CONTA_H
#define CONTA_H

#include <stdio.h>
#include <string.h>

// --- Constantes para o sistema ---
#define MAX_CONTAS 100
#define TAM_NOME 100
#define TAM_CPF 15
#define TAM_AGENCIA 10
#define TAM_TELEFONE 20

#define ATIVA 1
#define ENCERRADA 0

// --- Estrutura da Conta Corrente ---
typedef struct {
    int numero;
    char nome[TAM_NOME];
    char cpf[TAM_CPF];
    char agencia[TAM_AGENCIA];
    char telefone[TAM_TELEFONE];
    double saldo;
    int status;
} Conta;

// --- Protótipos das Funções ---
int encontrar_conta_por_numero(const Conta contas[], int qtd, int numero);
int encontrar_conta_por_cpf(const Conta contas[], int qtd, const char* cpf);
int abrir_conta(Conta contas[], int* qtd, int proximo_numero,
                const char* nome, const char* cpf,
                const char* agencia, const char* telefone);

// (Outros protótipos como depositar, sacar, etc.)

#endif
