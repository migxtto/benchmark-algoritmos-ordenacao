#include "lista_dupla.h" // Inclui nosso cabeçalho com as definições da lista
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

extern double get_high_res_time(void);

// Troca real de dois nós na lista
// Esta função não troca valores, mas troca os nós inteiros
// Isso deixa o desempenho mais fiel ao esperado para listas
static void trocar_nos(ListaDupla *lista, NoLista *a, NoLista *b) {
    if (a == b || a == NULL || b == NULL) return; // Se são iguais ou nulos, não faz nada

// Guarda os vizinhos de cada nó
    NoLista *pa = a->anterior;
    NoLista *na = a->proximo;
    NoLista *pb = b->anterior;
    NoLista *nb = b->proximo;

    // Caso 1: A e b sãoo vizinhos (a antes de b)
    if (a->proximo == b) {
        if (pa) pa->proximo = b; // Se a tem anterior, aponta para b
        else lista->inicio = b; // Senão, b é o novo início

        if (nb) nb->anterior = a; // Se b tem próximo, aponta para a
        else lista->fim = a; // Senão, a é o novo fim

        b->anterior = pa; // b aponta para anterior de a
        b->proximo = a; // b aponta para a

        a->anterior = b; // a aponta para b
        a->proximo = nb; // a aponta para próximo de b

        return;
    }

    // Caso 2: B e a são vizinhos (b antes de a)
    if (b->proximo == a) {
        if (pb) pb->proximo = a; // Se b tem anterior, aponta para a
        else lista->inicio = a; // Senão, a é o novo início

        if (na) na->anterior = b; // Se a tem próximo, aponta para b
        else lista->fim = b; // Senão, b é o novo fim

        a->anterior = pb; // a aponta para anterior de b
        a->proximo = b; // a aponta para b

        b->anterior = a; // b aponta para a
        b->proximo = na; // b aponta para próximo de a

        return;
    }

    // Caso 3: Não são vizinhos (Tem outros nós entre eles)
    if (pa) pa->proximo = b; // Anterior de a aponta para b
    else lista->inicio = b; // Senão, b é o novo início

    if (na) na->anterior = b; // Próximo de a aponta para b
    else lista->fim = b; // Senão, b é o novo fim

    if (pb) pb->proximo = a; // Anterior de b aponta a
    else lista->inicio = a; // Senão, a é o novo início

    if (nb) nb->anterior = a; // Próximo de b aponta para a
    else lista->fim = a; // Senão, a é o novo fim

    a->anterior = pb; // A aponta para anterior de b
    a->proximo = nb; // A aponta para próximo de b

    b->anterior = pa; // B aponta para anterior de a
    b->proximo = na; // B aponta para próximo de a
}


// Cria uma nova lista vazia
ListaDupla* criarListaDupla() {
    ListaDupla *lista = (ListaDupla*)malloc(sizeof(ListaDupla));
    if (lista == NULL) return NULL;
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->quantidade = 0; // Nenhum elemento
    return lista;
}


// Libera toda a memória da lista
void liberarListaDupla(ListaDupla *lista) {
    if (!lista) return; // Se lista por NULL, não faz nada
    NoLista *atual = lista->inicio; // Começa do início
    while (atual) { // Enquanto houver nós
        NoLista *prox = atual->proximo; // Guarda próximo nó
        free(atual); // Libera nó atual
        atual = prox; // E vai para o próximo nó
    }
    free(lista); // Libera a estrutura da lista
}

void inserirNoFim(ListaDupla *lista, int valor) {
    NoLista *novo = (NoLista*)malloc(sizeof(NoLista)); // Cria novo nó
    if (!novo) return;
    novo->valor = valor; // Atribui o valor
    novo->proximo = NULL; // Próximo é NULL (Vai ser o último)
    novo->anterior = lista->fim; // Anterior é o antigo fim

    if (lista->fim) // Se já tinha fim
        lista->fim->proximo = novo; // Antigo fim aponta para novo
    else
        lista->inicio = novo; // Senão, novo é também início

    lista->fim = novo; // Novo agora é o fim
    lista->quantidade++;
}


// Cria lista com números aleatórios
ListaDupla* criarListaAleatoria(int tamanho) {
    ListaDupla *lista = criarListaDupla();
    if (!lista) return NULL;

    for (int i = 0; i < tamanho; i++)
        inserirNoFim(lista, rand() % 1000000);

    return lista;
}


// Mostra os elementos da lista
void exibirLista(ListaDupla *lista) {
    if (!lista || !lista->inicio) {
        printf("Lista vazia!\n");
        return;
    }

    NoLista *atual = lista->inicio;
    int c = 0;
    printf("Lista (primeiros 20 elementos): ");
    while (atual && c < 20) {
        printf("%d ", atual->valor);
        atual = atual->proximo;
        c++;
    }
    if (lista->quantidade > 20)
        printf("... (mais %d elementos)", lista->quantidade - 20);
    printf("\n");
}


// Verifica se lista está ordenada
int verificarOrdenacaoLista(ListaDupla *lista) {
    if (!lista || lista->quantidade <= 1) return 1; // Lista vazia ou com 1 elemento está ordenada
    NoLista *a = lista->inicio;
    while (a->proximo) { // Enquanto houver próximo
        if (a->valor > a->proximo->valor) // Se atual > próximo
            return 0; // Não está ordenada 
        a = a->proximo; // Vai para o próximo
    }
    return 1; // Está ordenada
}

// Bubble Sort trocando nós inteiros
void ordenacaoBolhaLista(ListaDupla *lista) {
    if (!lista || lista->quantidade <= 1) return;

    int trocou; // Flag para saber se houve troca
    NoLista *fim = NULL; // Marca até onde ordenar

    do {
        trocou = 0; // Começa sem trocas 
        NoLista *atual = lista->inicio; // E do início

        while (atual->proximo != fim) { // Até o ponto já ordenado
            if (atual->valor > atual->proximo->valor) { // Se: Fora de ordem
                trocar_nos(lista, atual, atual->proximo); // Troca nós 
                trocou = 1; // Marca que houve troca
            } else {
                atual = atual->proximo; // Avança se não trocou
            }
        }
        fim = atual; // A última posição já está ordenada
    } while (trocou); // Repete enquanto houver trocas
}

// Função auxiliar para particionar a lista
static NoLista* particionar(NoLista *inicio, NoLista *fim) {
    int pivo = fim->valor; // Escolhe último elemento com pivô
    NoLista *i = inicio->anterior; // Ponteiro i começa antes do inicio

    for (NoLista *j = inicio; j != fim; j = j->proximo) { // Percorre do inicio a fim-1
        if (j->valor <= pivo) { // Se elemento <= pivô
            i = (i == NULL) ? inicio : i->proximo; // Avança i
            int tmp = i->valor; // Troca valores
            i->valor = j->valor; // (Não troca nós)
            j->valor = tmp;
        }
    }

    i = (i == NULL) ? inicio : i->proximo; // Posiciona i no lugar certo
    int tmp = i->valor; // Coloca pivô na posição correta
    i->valor = fim->valor; // Troca valor de i com fim
    fim->valor = tmp;

    return i; // Retorna posição do pivô
}

// Função recursiva do Quick Sort
static void quickRec(NoLista *inicio, NoLista *fim) {
    if (!fim || !inicio || inicio == fim || inicio == fim->proximo)
        return; // Condição de parada 

    NoLista *p = particionar(inicio, fim); // Particiona
    quickRec(inicio, p->anterior); // Ordena parte esquerda
    quickRec(p->proximo, fim); // Ordena parte direita
}


// Função principal do Quick Sort
void ordenacaoRapidaLista(ListaDupla *lista) {
    if (!lista || lista->quantidade <= 1) return; // Verifica se precisa ordenar
    quickRec(lista->inicio, lista->fim); // Chama função recursiva
}
