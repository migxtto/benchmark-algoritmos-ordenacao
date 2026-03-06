#ifndef ALGORITMOS_H // Se algoritmos.h não foi definido:
#define ALGORITMOS_H // Define (Assim evita incluir duas vezes)

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Estrutura para armazenar dados de ordenação
typedef struct {
    int *dados;
    int tamanho;
    long long comparacoes;
    long long trocas;
    double tempo_execucao;
} ConjuntoDados;

// Função de tempo de alta precisão
double get_high_res_time(void);

// Funções de criação e manipulação
ConjuntoDados* criarConjuntoDados(int tamanho); // Cria estrutura
void liberarConjuntoDados(ConjuntoDados *cd); // Libera memória
void gerarDadosAleatorios(ConjuntoDados *cd); // Gera números aleatórios
void copiarConjuntoDados(ConjuntoDados *origem, ConjuntoDados *destino); // Copia dados
void reiniciarContadores(ConjuntoDados *cd); // Zera os contadores

// Algoritmos de ordenação (Cada um recebe ConjuntoDados)
void ordenacaoBolhaMelhorada(ConjuntoDados *cd);
void ordenacaoInsercaoBinaria(ConjuntoDados *cd);
void ordenacaoSelecaoMelhorada(ConjuntoDados *cd);
void ordenacaoRapidaAleatoria(ConjuntoDados *cd);
void ordenacaoMesclagemIterativa(ConjuntoDados *cd);

// Funções auxiliares internas (Usadas dentro dos algoritmos)
void ordenacaoRapidaRecursiva(ConjuntoDados *cd, int inicio, int fim); // Parte do Quick
int particionarAleatorio(ConjuntoDados *cd, int inicio, int fim); // Particiona no Quick Sort
void mesclarSubarrays(ConjuntoDados *cd, int esquerda, int meio, int direita); // Junta partes no Merge Sort

// Funções de utilidade
void mostrarProgresso(int atual, int total); // Mostra barra de progresso
void salvarResultadoCSV(const char *nomeArquivo, int tamanho, double tempo, 
                       long long comp, long long trocas); // Salva em arquivo

#endif