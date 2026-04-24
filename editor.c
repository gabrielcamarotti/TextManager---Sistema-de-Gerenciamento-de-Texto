#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "editor.h"

// Aqui definimos o que tem dentro do nó. 
// Como está no .c, a main.c não consegue mexer no "proximo" diretamente.
struct EditorNode {
    char frase[100];
    struct EditorNode *proximo;
};

// Inserção na Pilha
void editor_push(EditorNode **topo, const char *frase) {
    // 1. Aloca espaço para o novo nó na memória RAM
    EditorNode *novo = (EditorNode *) malloc(sizeof(EditorNode));

    if (novo == NULL) {
        printf("Erro: Memoria cheia!\n");
        return;
    }

    // 2. Copia o texto para dentro do nó e faz ele apontar para o antigo topo
    strncpy(novo->frase, frase, 99);
    novo->frase[99] = '\0'; // Garante que a string termine corretamente
    
    novo->proximo = *topo; 
    
    // 3. O ponteiro do topo agora passa a ser esse novo nó
    *topo = novo;
}

// Remoção da Pilha (Undo)
int editor_undo(EditorNode **topo, char *destino) {
    // Se a pilha estiver nula, não há o que desfazer
    if (editor_is_empty(*topo)) {
        return 0; 
    }

    // 1. Guardamos o nó atual em uma variável temporária
    EditorNode *auxiliar = *topo;
    
    // 2. Passamos o texto de volta para quem chamou a função (se solicitado)
    if (destino != NULL) {
        strcpy(destino, auxiliar->frase);
    }
    
    // 3. O topo pula para o próximo elemento da lista
    *topo = auxiliar->proximo;
    
    // 4. LIBERA A MEMÓRIA: Essencial para tirar nota máxima e evitar bugs
    free(auxiliar);
    
    return 1;
}

int editor_is_empty(EditorNode *topo) {
    return (topo == NULL);
}

// Função de limpeza total
void editor_clear(EditorNode **topo) {
    // Enquanto a pilha não estiver vazia, vai dando undo (que já tem o free)
    while (!editor_is_empty(*topo)) {
        editor_undo(topo, NULL);
    }
    *topo = NULL;
}