#include "algoritmos.h" // inclui nosso cabeçalho
#include <math.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <sys/time.h>
#endif

// ============== FUNÇÃO DE TEMPO DE ALTA PRECISÃO ==============
double get_high_res_time(void) {
#ifdef _WIN32
    LARGE_INTEGER frequency, time; 
    QueryPerformanceFrequency(&frequency); // Pega frequência do contador
    QueryPerformanceCounter(&time); // Pega contador atual
    return (double)time.QuadPart / frequency.QuadPart; // calcula tempo em segundos
#else // para Linux/Mac
    struct timeval time; // Estruturas para tempo
    gettimeofday(&time, NULL); // Pega tempo atual
    return (double)time.tv_sec + (double)time.tv_usec / 1000000.0; // Segundos + microssegundos
#endif
}

// ============== IMPLEMENTAÇÕES ==============

ConjuntoDados* criarConjuntoDados(int tamanho) { // Cria estrutura para armazenar dados
    ConjuntoDados *cd = (ConjuntoDados*)malloc(sizeof(ConjuntoDados));
    if (cd == NULL) return NULL;
    
    cd->dados = (int*)malloc(tamanho * sizeof(int)); // Aloca array de inteiros
    if (cd->dados == NULL) {
        free(cd);
        return NULL;
    }
    
    cd->tamanho = tamanho;
    reiniciarContadores(cd); // Zera contadores
    cd->tempo_execucao = 0; // Zera tempo 
    return cd; // Retorna estrutura criada
}

void liberarConjuntoDados(ConjuntoDados *cd) { // Libera memória da estrutura
    if (cd) {
        free(cd->dados);
        free(cd);
    }
}

void gerarDadosAleatorios(ConjuntoDados *cd) { // Função para gerar números aleatórios no array
    for (int i = 0; i < cd->tamanho; i++) {
        cd->dados[i] = rand() % 1001; // 0 a 1000
    }
}

void copiarConjuntoDados(ConjuntoDados *origem, ConjuntoDados *destino) { // Copia dados de uma estrutura para outra
    if (origem->tamanho != destino->tamanho) { // Verifica se tamanhos são iguais
        printf("Erro: Tamanhos diferentes!\n");
        return;
    }
    for (int i = 0; i < origem->tamanho; i++) {
        destino->dados[i] = origem->dados[i]; // Copia cada elemento
    }
}

void reiniciarContadores(ConjuntoDados *cd) { // Zera contadores de operações
    cd->comparacoes = 0;
    cd->trocas = 0;
    cd->tempo_execucao = 0;
}

// ============== ALGORITMOS COM TEMPO DE ALTA PRECISÃO ==============

void ordenacaoBolhaMelhorada(ConjuntoDados *cd) { // Bubble Sort melhorado (Para quando já está ordenado, para mais cedo)
    double inicio = get_high_res_time();
    int n = cd->tamanho;
    int trocou; // Flag para saber se houve troca
    
    for (int i = 0; i < n - 1; i++) {
        trocou = 0; // Começa sem trocas
        for (int j = 0; j < n - i - 1; j++) {
            cd->comparacoes++; // Conta uma comparação
            if (cd->dados[j] > cd->dados[j + 1]) { // Se fora de ordem
            // Troca elementos
                int temp = cd->dados[j];
                cd->dados[j] = cd->dados[j + 1];
                cd->dados[j + 1] = temp;
                cd->trocas++; // Conta uma troca
                trocou = 1; // Marca que houve troca
            }
        }
        if (!trocou) break; // Se não houver troca, array já está ordenado
    }
    
    cd->tempo_execucao = get_high_res_time() - inicio; // Calcula tempo total
    if (cd->tempo_execucao < 0.000001) cd->tempo_execucao = 0.000001;
}

void ordenacaoInsercaoBinaria(ConjuntoDados *cd) { // Insertion Sort com busca binária (Encontra posição mais rápido)
    double inicio = get_high_res_time();
    
    for (int i = 1; i < cd->tamanho; i++) {
        int chave = cd->dados[i]; // Elemento a ser inserido
        int esquerda = 0;
        int direita = i;
        
        while (esquerda < direita) { // Busca binária para encontrar posição correta
            cd->comparacoes++; // Conta comparação
            int meio = esquerda + (direita - esquerda) / 2; // Ponto Médio
            
            if (chave < cd->dados[meio]) {
                direita = meio; // Procura na metade esquerda
            } else {
                esquerda = meio + 1; // Procura na metade direita
            }
        }
        
        for (int j = i; j > esquerda; j--) { // Desloca elementos para abrir espaço
            cd->dados[j] = cd->dados[j - 1];
            cd->trocas++;
        }
        
        cd->dados[esquerda] = chave; // Insere elemento na posição correta
    }
    
    cd->tempo_execucao = get_high_res_time() - inicio;
    if (cd->tempo_execucao < 0.000001) cd->tempo_execucao = 0.000001;
}

void ordenacaoSelecaoMelhorada(ConjuntoDados *cd) { // Selection Sort Otimizado (Encontra mínimo e máximo ao mesmo tempo)
    double inicio = get_high_res_time();
    int n = cd->tamanho;
    
    for (int i = 0; i < n / 2; i++) { // Metade das iterações (encontra 2 elementos por vez)
        int indice_minimo = i; // Índice do menor elemento
        int indice_maximo = i; // Índice do maior elemento
        
        for (int j = i + 1; j < n - i; j++) { // Encontra mínimo e máximo no trecho não ordenado
            cd->comparacoes++; // Conta comparação
            if (cd->dados[j] < cd->dados[indice_minimo]) {
                indice_minimo = j; // Atualiza mínimo
            }
            cd->comparacoes++; // Conta outra comparação
            if (cd->dados[j] > cd->dados[indice_maximo]) {
                indice_maximo = j; // Atualiza máximo
            }
        }
        
        // Troca mínimo
        if (indice_minimo != i) {
            int temp = cd->dados[i];
            cd->dados[i] = cd->dados[indice_minimo];
            cd->dados[indice_minimo] = temp;
            cd->trocas++; // Conta troca
        }
        
        // Se o máximo estava na posição i, atualiza
        if (indice_maximo == i) {
            indice_maximo = indice_minimo;
        }
        
        // Troca máximo para posição final
        if (indice_maximo != n - i - 1) {
            int temp = cd->dados[n - i - 1];
            cd->dados[n - i - 1] = cd->dados[indice_maximo];
            cd->dados[indice_maximo] = temp;
            cd->trocas++; // Conta troca
        }
    }
    
    cd->tempo_execucao = get_high_res_time() - inicio;
    if (cd->tempo_execucao < 0.000001) cd->tempo_execucao = 0.000001;
}

void ordenacaoRapidaAleatoria(ConjuntoDados *cd) { // Quick Sort com pivô aleatório (Evita pior caso)
    double inicio = get_high_res_time();
    ordenacaoRapidaRecursiva(cd, 0, cd->tamanho - 1); // Chama função recursiva
    cd->tempo_execucao = get_high_res_time() - inicio;
    if (cd->tempo_execucao < 0.000001) cd->tempo_execucao = 0.000001;
}

int particionarAleatorio(ConjuntoDados *cd, int inicio, int fim) { // Função auxiliar para Quick Sort (Particiona array)
    int indice_pivo = inicio + rand() % (fim - inicio + 1); // Escolhe pivô aleatório (Evita pior caso quando array já está ordenado)
    int pivo = cd->dados[indice_pivo];
    
    // Move pivô para o final (Padroniza Algoritmo)
    int temp = cd->dados[indice_pivo];
    cd->dados[indice_pivo] = cd->dados[fim];
    cd->dados[fim] = temp;
    cd->trocas++; // Conta troca
    
    int i = inicio - 1; // Índice do menor elemento
    
    for (int j = inicio; j < fim; j++) {
        cd->comparacoes++; // Conta comparação
        if (cd->dados[j] <= pivo) { // Se elemento <= pivô:
            i++; // Incrimenta índice do menor elemento
            // Troca elementos
            temp = cd->dados[i];
            cd->dados[i] = cd->dados[j];
            cd->dados[j] = temp;
            cd->trocas++; // Conta troca
        }
    }
    
    // Coloca pivô na posição correta
    temp = cd->dados[i + 1];
    cd->dados[i + 1] = cd->dados[fim];
    cd->dados[fim] = temp;
    cd->trocas++; // Conta troca
    
    return i + 1; // Retorna posição do pivô
}

void ordenacaoRapidaRecursiva(ConjuntoDados *cd, int inicio, int fim) { // Função recursiva do Quick Sort
    if (inicio < fim) { // Condição de Parada
        int pi = particionarAleatorio(cd, inicio, fim); // Particiona
        // Ordena recursivamente as duas partes:
        ordenacaoRapidaRecursiva(cd, inicio, pi - 1); // Parte esquerda
        ordenacaoRapidaRecursiva(cd, pi + 1, fim); // Parte direita
    }
}

void ordenacaoMesclagemIterativa(ConjuntoDados *cd) { // Merge Sort iterativo (Não usa recursão)
    double inicio = get_high_res_time();
    int n = cd->tamanho;
    
    // Começa com subarrays de tamanho 1, depois 2, 4, 8...
    for (int tamanho_atual = 1; tamanho_atual < n; tamanho_atual = 2 * tamanho_atual) {
    	// Percorre Array mesclando Subarrays
        for (int inicio_esquerda = 0; inicio_esquerda < n; inicio_esquerda += 2 * tamanho_atual) {
            int meio = inicio_esquerda + tamanho_atual - 1; // Ponto médio
            // Calcula fim direto (não passa do final do array)
            int fim_direita = (inicio_esquerda + 2 * tamanho_atual - 1) < (n - 1) ? 
                            (inicio_esquerda + 2 * tamanho_atual - 1) : (n - 1);
            
            if (meio < n) { // Se há elementos para mesclar:
                mesclarSubarrays(cd, inicio_esquerda, meio, fim_direita); // Mescla
            }
        }
    }
    
    cd->tempo_execucao = get_high_res_time() - inicio;
    if (cd->tempo_execucao < 0.000001) cd->tempo_execucao = 0.000001;
}

void mesclarSubarrays(ConjuntoDados *cd, int esquerda, int meio, int direita) { // Função auxiliar para Merge Sort - mescla dois subarrays ordenados
    int i, j, k;
    int n1 = meio - esquerda + 1; // Tamanho Subarray esquerdo
    int n2 = direita - meio; // Tamanho subarray direito 
    
    // Cria arrays temporários
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    
    // Copia dados para arrays temporários
    for (i = 0; i < n1; i++)
        L[i] = cd->dados[esquerda + i];
    for (j = 0; j < n2; j++)
        R[j] = cd->dados[meio + 1 + j];
    
    i = 0; // Índice do subarray esquerdo
    j = 0; // Índice do subarray direito
    k = esquerda; // Índice do array original
    
    // Mescla os dois subarrays
    while (i < n1 && j < n2) {
        cd->comparacoes++; // Conta comparação
        if (L[i] <= R[j]) { // Se elemento da esquerda <= elemento da direita
            cd->dados[k] = L[i]; // Copia da esquerda 
            i++;
        } else {
            cd->dados[k] = R[j]; // Copia da direita
            j++;
        }
        k++;
    }
    
    // Copia elementos restantes da esquerda (se houver)
    while (i < n1) {
        cd->dados[k] = L[i];
        i++;
        k++;
    }
    
    // Mesma coisa, mas da direita (se houver)
    while (j < n2) {
        cd->dados[k] = R[j];
        j++;
        k++;
    }
    
    
    // Libera arrays temporários
    free(L);
    free(R);
}

void mostrarProgresso(int atual, int total) { // Função apenas para mostrar barra de progresso no terminal
    int largura = 50;
    float porcentagem = (float)atual / total; // Porcentagem concluida
    int pos = (int)(largura * porcentagem); // Posição atual na barra 
    
    printf("["); // Inicio da barra
    for (int i = 0; i < largura; i++) {
        if (i < pos) printf("="); // Concluido 
        else if (i == pos) printf(">"); // Atual
        else printf(" "); // Por fazer
    }
    printf("] %d%%\r", (int)(porcentagem * 100)); // Mostra a porcentagem
    fflush(stdout); // Força a exibição (Sem esperar nova linha)
}

// Salva os resultados em arquivo .csv
void salvarResultadoCSV(const char *nomeArquivo, int tamanho, double tempo, 
                       long long comp, long long trocas) {
    FILE *arquivo = fopen(nomeArquivo, "a"); // Abre pra adicionar
    if (arquivo) {
    	// Escreve no formato: tamanho;tempo;comparacoes;trocas
        fprintf(arquivo, "%d;%.6f;%lld;%lld\n", tamanho, tempo, comp, trocas);
        fclose(arquivo);
    }
}