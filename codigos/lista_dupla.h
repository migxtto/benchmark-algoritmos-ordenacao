#ifndef LISTA_DUPLA_H
#define LISTA_DUPLA_H

// Estrutura de um nó da lista (Cada elemento)
typedef struct NoLista {
    int valor;
    struct NoLista *anterior;
    struct NoLista *proximo;
} NoLista;


// Estrutura da lista completa
typedef struct {
    NoLista *inicio; // Ponteiro para primeiro nó
    NoLista *fim; // Ponteiro para último nó
    int quantidade;
} ListaDupla;

// Funções básicas da lista
ListaDupla* criarListaDupla(); // Cria lista vazia
void liberarListaDupla(ListaDupla *lista); // Libera toda memória
void inserirNoFim(ListaDupla *lista, int valor); // Adiciona no final
ListaDupla* criarListaAleatoria(int tamanho); // Cria lista com números aleatórios
void exibirLista(ListaDupla *lista); // Mostra elementos
int verificarOrdenacaoLista(ListaDupla *lista); // Verifica se está ordenada

// Algoritmos de ordenação para listas
void ordenacaoBolhaLista(ListaDupla *lista); // Buble Sort para listas
void ordenacaoRapidaLista(ListaDupla *lista); // Quick Sort para Listas

#endif