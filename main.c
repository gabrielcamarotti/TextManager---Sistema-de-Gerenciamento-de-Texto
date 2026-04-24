#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Incluindo os novos nomes de arquivos que definimos */
#include "editor.h"
#include "buffer.h"
#include "dicionario.h"

/* Função auxiliar para remover o \n que o fgets pega do teclado */
void limpar_quebra_linha(char *str) {
    str[strcspn(str, "\n")] = 0;
}

int main() {
    // 1. Inicialização das estruturas (Conforme o Projeto )
    EditorNode *meuEditor = NULL;        // Pilha para frases
    BufferSalvamento meuBuffer;         // Fila para salvar
    PalavraNode *meuDicionario = NULL;  // Lista para palavras-chave

    buffer_inicializar(&meuBuffer, 2);  // Começa com capacidade 2 [cite: 18]

    int opcao;
    char buffer_texto[100];

    do {
        printf("\n========= TEXT MANAGER =========\n");
        printf("1 - Inserir Frase (Editor)\n");
        printf("2 - Desfazer (Undo)\n");
        printf("3 - Enviar para Buffer de Salvamento\n");
        printf("4 - Processar Salvamento (Disco)\n");
        printf("5 - Gerenciar Dicionario (Inserir)\n");
        printf("6 - Listar Dicionario (A-Z)\n");
        printf("0 - Sair\n");
        printf("================================\n");
        printf("Escolha: ");
        
        scanf("%d", &opcao);
        getchar(); // Limpa o buffer do teclado

        switch (opcao) {
            case 1:
                printf("Digite a frase: ");
                fgets(buffer_texto, 100, stdin);
                limpar_quebra_linha(buffer_texto);
                editor_push(&meuEditor, buffer_texto);
                break;

            case 2:
                if (editor_undo(&meuEditor, buffer_texto)) {
                    printf("Desfeito: \"%s\"\n", buffer_texto);
                } else {
                    printf("Nada para desfazer.\n");
                }
                break;

            case 3:
                /* Requisito: A frase sai da Pilha e entra na Fila  */
                if (editor_undo(&meuEditor, buffer_texto)) {
                    buffer_enqueue(&meuBuffer, buffer_texto);
                    printf("Frase enviada para fila de salvamento.\n");
                } else {
                    printf("O editor esta vazio.\n");
                }
                break;

            case 4:
                if (buffer_dequeue(&meuBuffer, buffer_texto)) {
                    printf("SALVANDO NO DISCO: %s\n", buffer_texto);
                } else {
                    printf("Nao ha nada no buffer de salvamento.\n");
                }
                break;

            case 5:
                printf("Digite a palavra-chave: ");
                fgets(buffer_texto, 50, stdin);
                limpar_quebra_linha(buffer_texto);
                dicionario_inserir(&meuDicionario, buffer_texto);
                break;

            case 6:
                printf("\n--- Palavras no Dicionario ---\n");
                dicionario_listar_az(meuDicionario);
                break;
                
            case 0:
                printf("Limpando memoria e encerrando...\n");
                break;
                
            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);

    // 2. Gerenciamento de Memória (Requisito Crítico [cite: 31, 42])
    editor_clear(&meuEditor);
    buffer_clear(&meuBuffer);
    dicionario_limpar(&meuDicionario);

    return 0;
}