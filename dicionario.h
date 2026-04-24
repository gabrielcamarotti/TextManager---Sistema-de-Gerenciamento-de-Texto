#ifndef DICIONARIO_H
#define DICIONARIO_H

/* Definimos apenas o nome da estrutura para a main.c não acessar os ponteiros. */
typedef struct PalavraNode PalavraNode;

/* Insere uma palavra mantendo a lista sempre em ordem alfabética */
void dicionario_inserir(PalavraNode **inicio, const char *palavra);

/* Remove uma palavra específica da lista */
void dicionario_remover(PalavraNode **inicio, const char *palavra);

/* Busca se uma palavra já existe (retorna 1 para sim, 0 para não) */
int dicionario_buscar(PalavraNode *inicio, const char *palavra);

/* Exibe do início ao fim (A-Z) */
void dicionario_listar_az(PalavraNode *inicio);

/* Exibe do fim para o início (Z-A) - Requisito: Travessia reversa */
void dicionario_listar_za(PalavraNode *inicio);

/* Limpa toda a memória da lista */
void dicionario_limpar(PalavraNode **inicio);

#endif