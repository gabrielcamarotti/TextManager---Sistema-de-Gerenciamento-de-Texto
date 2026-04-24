#ifndef EDITOR_H
#define EDITOR_H

// Criamos um apelido para a estrutura. 
// O conteúdo dela fica escondido no .c para proteger os dados (Encapsulamento).
typedef struct EditorNode EditorNode;

// Adiciona uma frase ao topo do editor (o texto que o usuário acabou de digitar)
void editor_push(EditorNode **topo, const char *frase);

// Remove a última frase do editor (Ação de Desfazer/Undo)
// Retorna 1 se deu certo ou 0 se não havia nada para remover
int editor_undo(EditorNode **topo, char *destino);

// Verifica se o editor está vazio
int editor_is_empty(EditorNode *topo);

// Limpa toda a memória do editor (importante para não ter Memory Leak)
void editor_clear(EditorNode **topo);

#endif