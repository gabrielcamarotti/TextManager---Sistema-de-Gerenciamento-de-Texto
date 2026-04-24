# 🧠 TextManager

Sistema de gerenciamento de processamento de texto desenvolvido em C, com foco na aplicação prática de estruturas de dados e manipulação de memória.

---

## 🚀 Visão Geral

O **TextManager** é um simulador de editor de texto via linha de comando, capaz de gerenciar frases digitadas, desfazer ações, controlar um buffer de salvamento e manter um dicionário de palavras-chave.

O projeto foi desenvolvido com ênfase em organização de código, uso eficiente de memória e implementação de estruturas de dados utilizando o conceito de TAD (Tipo Abstrato de Dados).

---

## 🏗️ Arquitetura do Sistema

O sistema é dividido em três componentes principais:

### 1) Editor de Texto (Pilha Encadeada)
- Armazena as frases inseridas pelo usuário
- Implementado como uma **pilha dinâmica**
- Permite a operação de **desfazer (undo)** através de remoção do elemento mais recente

---

### 2) Buffer de Salvamento (Fila Circular)
- Gerencia as frases enviadas para salvamento
- Implementado como uma **fila circular com vetor dinâmico**
- Suporta redimensionamento automático com `realloc`

---

### 3) Dicionário (Lista Duplamente Encadeada)
- Armazena palavras-chave relevantes
- Permite:
  - Inserção ordenada
  - Remoção
  - Busca
- Navegação nos dois sentidos (início ↔ fim)

---

## ⚙️ Funcionalidades

- Inserção de frases
- Desfazer última ação (Undo)
- Envio de conteúdo para fila de salvamento
- Processamento de salvamento
- Gerenciamento de palavras-chave
- Interface interativa via terminal

---

## 🧩 Tecnologias e Conceitos

- Linguagem C
- Estruturas de Dados:
  - Pilha
  - Fila
  - Lista Duplamente Encadeada
- TAD (Tipo Abstrato de Dados)
- Alocação dinâmica de memória (`malloc`, `realloc`, `free`)
- Manipulação de ponteiros

---

## 📌 Destaques Técnicos

- Separação clara entre interface (.h) e implementação (.c)
- Uso de ponteiros para controle de estruturas dinâmicas
- Gerenciamento de memória sem vazamentos
- Organização modular do código
