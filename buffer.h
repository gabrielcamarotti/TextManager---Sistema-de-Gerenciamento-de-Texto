#ifndef BUFFER_H
#define BUFFER_H

// Estrutura que gerencia o buffer de salvamento
typedef struct {
    char **frases;    // Vetor de ponteiros (strings)
    int inicio;       // Índice do primeiro elemento
    int fim;          // Índice de onde será inserido o próximo
    int total;        // Quantidade atual de frases no buffer
    int capacidade;   // Tamanho máximo atual do vetor
} BufferSalvamento;

// Cria o buffer com um tamanho inicial (ex: 2)
void buffer_inicializar(BufferSalvamento *b, int capacidade_inicial);

// Adiciona uma frase na fila de espera para salvar
void buffer_enqueue(BufferSalvamento *b, const char *frase);

// Retira a frase mais antiga para "salvar no disco"
int buffer_dequeue(BufferSalvamento *b, char *destino);

// Verifica se não há nada para salvar
int buffer_is_empty(BufferSalvamento *b);

// Limpa toda a memória do buffer e o vetor de dados
void buffer_clear(BufferSalvamento *b);

#endif