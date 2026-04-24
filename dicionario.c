#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dicionario.h"

struct PalavraNode {
    char palavra[50];
    struct PalavraNode *anterior;
    struct PalavraNode *proximo;
};

void dicionario_inserir(PalavraNode **inicio, const char *palavra) {
    PalavraNode *novo = (PalavraNode *) malloc(sizeof(PalavraNode));
    if (!novo) return;

    strncpy(novo->palavra, palavra, 49);
    novo->palavra[49] = '\0';
    novo->proximo = NULL;
    novo->anterior = NULL;

    // Caso 1: Lista vazia ou nova palavra vem antes do início (Ordem Alfabética)
    if (*inicio == NULL || strcmp((*inicio)->palavra, palavra) > 0) {
        novo->proximo = *inicio;
        if (*inicio != NULL) (*inicio)->anterior = novo;
        *inicio = novo;
        return;
    }

    // Caso 2: Percorrer para achar o ponto exato de inserção
    PalavraNode *atual = *inicio;
    while (atual->proximo != NULL && strcmp(atual->proximo->palavra, palavra) < 0) {
        atual = atual->proximo;
    }

    // Ajuste dos ponteiros duplos (o "coração" da lista dupla)
    novo->proximo = atual->proximo;
    novo->anterior = atual;

    if (atual->proximo != NULL) {
        atual->proximo->anterior = novo;
    }
    atual->proximo = novo;
}

void dicionario_remover(PalavraNode **inicio, const char *palavra) {
    if (*inicio == NULL) return;

    PalavraNode *atual = *inicio;

    // Procura a palavra
    while (atual != NULL && strcmp(atual->palavra, palavra) != 0) {
        atual = atual->proximo;
    }

    if (atual == NULL) return; // Palavra não encontrada

    // Se for o primeiro nó, atualiza o início
    if (atual == *inicio) {
        *inicio = atual->proximo;
    }

    // Ajusta o vizinho da frente
    if (atual->proximo != NULL) {
        atual->proximo->anterior = atual->anterior;
    }

    // Ajusta o vizinho de trás
    if (atual->anterior != NULL) {
        atual->anterior->proximo = atual->proximo;
    }

    free(atual);
}

void dicionario_listar_az(PalavraNode *inicio) {
    PalavraNode *aux = inicio;
    while (aux != NULL) {
        printf("- %s\n", aux->palavra);
        aux = aux->proximo;
    }
}

void dicionario_listar_za(PalavraNode *inicio) {
    if (inicio == NULL) return;

    // 1. Vai até o último nó
    PalavraNode *aux = inicio;
    while (aux->proximo != NULL) {
        aux = aux->proximo;
    }

    // 2. Volta usando o ponteiro 'anterior'
    while (aux != NULL) {
        printf("- %s\n", aux->palavra);
        aux = aux->anterior;
    }
}

void dicionario_limpar(PalavraNode **inicio) {
    PalavraNode *atual = *inicio;
    while (atual != NULL) {
        PalavraNode *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    *inicio = NULL;
}