#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "buffer.h"

void buffer_inicializar(BufferSalvamento *b, int capacidade_inicial) {
    b->capacidade = capacidade_inicial;
    // Aloca o vetor de ponteiros para strings
    b->frases = (char **) malloc(b->capacidade * sizeof(char *));
    b->inicio = 0;
    b->fim = 0;
    b->total = 0;
}

void buffer_enqueue(BufferSalvamento *b, const char *frase) {
    // REQUISITO: Se a fila atingir o limite, dobrar o tamanho [cite: 21]
    if (b->total == b->capacidade) {
        int antiga_cap = b->capacidade;
        b->capacidade *= 2;
        
        // Alocamos um novo vetor maior para reorganizar os dados
        char **novo_vetor = (char **) malloc(b->capacidade * sizeof(char *));
        
        // Reorganização Circular: Copiamos do 'inicio' antigo para o novo vetor
        for (int i = 0; i < b->total; i++) {
            novo_vetor[i] = b->frases[(b->inicio + i) % antiga_cap];
        }
        
        free(b->frases);      // Libera o vetor antigo e pequeno
        b->frases = novo_vetor; // Aponta para o novo vetor grande
        b->inicio = 0;        // Resetamos os índices para a nova ordem
        b->fim = b->total;
    }

    // Aloca memória para a string dentro do buffer
    b->frases[b->fim] = (char *) malloc(100 * sizeof(char));
    strncpy(b->frases[b->fim], frase, 99);
    b->frases[b->fim][99] = '\0';

    // Aritmética de Ponteiros/Circular: (fim + 1) % capacidade
    b->fim = (b->fim + 1) % b->capacidade;
    b->total++;
}

int buffer_dequeue(BufferSalvamento *b, char *destino) {
    if (buffer_is_empty(b)) {
        return 0; // Buffer vazio [cite: 22]
    }

    // Copia a frase para o destino (simulando a escrita no disco)
    strcpy(destino, b->frases[b->inicio]);

    // LIBERAÇÃO: Remove a string da memória após "processar"
    free(b->frases[b->inicio]);

    // Avança o início de forma circular
    b->inicio = (b->inicio + 1) % b->capacidade;
    b->total--;
    
    return 1;
}

int buffer_is_empty(BufferSalvamento *b) {
    return (b->total == 0);
}

void buffer_clear(BufferSalvamento *b) {
    char lixo[100];
    // Remove todos os elementos ativos
    while (!buffer_is_empty(b)) {
        buffer_dequeue(b, lixo);
    }
    // Libera o vetor de ponteiros em si
    free(b->frases);
    b->frases = NULL;
}