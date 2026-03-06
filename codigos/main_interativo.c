#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "algoritmos.h" // Inlcui nosso arquivo de algoritmos
#include "lista_dupla.h" // Inclui nosso arquivo de listas 

// Declaração das funções do menu (Implementadas abaixo)
void apresentarTitulo();
void limparTela();
void pausarExecucao();
void exibirMenuPrincipal();
void exibirMenuAlgoritmos();

// Declaração das funções do benchmark
void executarBenchmarkCompleto(); // Testa todos algoritmos
void executarBenchmarkIndividual(); // Testa um algoritmo
void compararDoisAlgoritmos(); // Compara dois algoritmos
void testarComDadosEspecificos(); // Testa com tamanhos personalizados
void executarTestesListas(); // Testa com listas encadeadas
void gerarGraficosAutomaticamente(); // Gera scripts GNUPlot
void visualizarOrdenacaoInterativa(); // Mostra ordenação passo a passo

// Função auxiliar para verificar se array está ordenado
int verificarOrdenacaoArray(int arr[], int n);

int main() {
    srand(time(NULL)); // Inicializa gerador de números aleatórios
    apresentarTitulo(); // Mostra título do programa
    
    int opcao; // Variável para armazenar escolha do usuário
    do {
        exibirMenuPrincipal(); // Mostra o menu
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);
        limparTela();
        
        // Executa ação conforme escolha
        switch(opcao) {
            case 1:
                executarBenchmarkCompleto(); // Opção 1
                break;
            case 2:
                executarBenchmarkIndividual(); // Opção 2
                break;
            case 3:
                compararDoisAlgoritmos(); // Opção 3
                break;
            case 4:
                testarComDadosEspecificos(); // Opção 4
                break;
            case 5:
                executarTestesListas(); // Opção 5
                break;
            case 6:
                gerarGraficosAutomaticamente(); // Opção 6
                break;
            case 7:
                visualizarOrdenacaoInterativa(); // Opção 7
                break;
            case 0:
                printf("\nObrigado por usar o Sistema de Benchmark de Algoritmos!\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
        
        if (opcao != 0) { // Se não escolheu sair
            pausarExecucao(); // Pausa antes de mostrar menu novamente
        }
    } while(opcao != 0); // Repete até o usuário escolher 0 (para sair)
    
    return 0;
}

// ============== FUNÇÕES DE INTERFACE ==============

// Mostrar título do programa
void apresentarTitulo() {
    printf("===============================================\n");
    printf("    SISTEMA DE BENCHMARK DE ALGORITMOS DE     \n");
    printf("          ORDENACAO - ESTRUTURA DE DADOS      \n");
    printf("===============================================\n\n");
}

// Limpa a tela do terminal
void limparTela() {
    #ifdef _WIN32 // Se for windows
        system("cls");
    #else // Se for Linux/Mac
        system("clear");
    #endif
}

// Pausa execução até o usuário pressionar Enter
void pausarExecucao() {
    printf("\nPressione Enter para continuar...");
    while (getchar() != '\n');  // Limpa buffer do teclado
    getchar();  // Espera Enter ser pressionado
}

// Mostra menu principal
void exibirMenuPrincipal() {
    limparTela();
    apresentarTitulo();
    
    printf("MENU PRINCIPAL:\n");
    printf("1. Executar Benchmark Completo (todos algoritmos)\n");
    printf("2. Testar Algoritmo Individual\n");
    printf("3. Comparar Dois Algoritmos Especificos\n");
    printf("4. Testar com Tamanhos Especificos\n");
    printf("5. Testar com Listas Duplamente Encadeadas\n");
    printf("6. Gerar Graficos Automaticamente\n");
    printf("7. Visualizar Ordenacao em Tempo Real\n");
    printf("0. Sair do Sistema\n");
}

// Mostra menu com algoritmos disponíveis
void exibirMenuAlgoritmos() {
    printf("\n=== ALGORITMOS DISPONIVEIS ===\n");
    printf("1. Bubble Sort Melhorado\n");
    printf("2. Insertion Sort com Busca Binaria\n");
    printf("3. Selection Sort Otimizado\n");
    printf("4. Quick Sort com Pivo Aleatorio\n");
    printf("5. Merge Sort Iterativo\n");
}

// ============== FUNÇÕES DE BENCHMARK ==============

// Testa com todos algoritmos com vários tamanhos
void executarBenchmarkCompleto() {
    printf("=== BENCHMARK COMPLETO ===\n");
    printf("Este teste executara todos os algoritmos com multiplos tamanhos.\n");
    printf("Os resultados serao salvos em 'dados/resultados_tempo.csv' e\n");
    printf("'dados/resultados_operacoes.csv'\n\n");
    
    // Tamanhos para teste
    int tamanhos[] = {10, 20, 30, 40, 50, 100, 200, 500, 1000, 
                      2000, 5000, 10000, 20000, 50000};
    int num_tamanhos = sizeof(tamanhos) / sizeof(tamanhos[0]); // Calcula quantos tamanhos
    
    // Abre arquivos para salvar resultados
    FILE *arquivo_tempo = fopen("dados/resultados_tempo.csv", "w");
    FILE *arquivo_operacoes = fopen("dados/resultados_operacoes.csv", "w");
    
    // Verifica se abriu os arquivos
    if (!arquivo_tempo || !arquivo_operacoes) {
        printf("Erro ao criar arquivos de resultados!\n");
        printf("Certifique-se que a pasta 'dados' existe.\n");
        return;
    }
    
    // Escreve cabeçalhos nos arquivos CSV
    fprintf(arquivo_tempo, "Tamanho;Bubble;Insertion;Selection;Quick;Merge\n");
    fprintf(arquivo_operacoes, "Tamanho;Bubble_Comp;Bubble_Trocas;Insertion_Comp;Insertion_Trocas;Selection_Comp;Selection_Trocas;Quick_Comp;Quick_Trocas;Merge_Comp;Merge_Trocas\n");
    
    // Testa cada tamanho
    for (int i = 0; i < num_tamanhos; i++) {
        int tamanho = tamanhos[i];
        printf("Testando com tamanho: %d", tamanho);
        mostrarProgresso(i + 1, num_tamanhos);
        
        // Array de ponteiros para funções (cada função é um algoritmo)
        void (*algoritmos[5])(ConjuntoDados*) = {
            ordenacaoBolhaMelhorada,
            ordenacaoInsercaoBinaria,
            ordenacaoSelecaoMelhorada,
            ordenacaoRapidaAleatoria,
            ordenacaoMesclagemIterativa
        };
        
        double tempos[5]; // Armazena tempos
        long long comparacoes[5], trocas[5]; // Armazena operações
        
        // Executa cada algoritmo
        for (int j = 0; j < 5; j++) {
            ConjuntoDados *cd = criarConjuntoDados(tamanho); // Cria dados
            if (cd == NULL) {
                printf("Erro ao alocar memoria!\n");
                fclose(arquivo_tempo);
                fclose(arquivo_operacoes);
                return;
            }
            
            gerarDadosAleatorios(cd);
            reiniciarContadores(cd);
            
            algoritmos[j](cd); // Executa algoritmo j
            
            // Guarda resultados
            tempos[j] = cd->tempo_execucao;
            comparacoes[j] = cd->comparacoes;
            trocas[j] = cd->trocas;
            
            liberarConjuntoDados(cd); // Libera memória
        }
        
        // Salva resultados de tempo no arquivo CSV
        fprintf(arquivo_tempo, "%d", tamanho);
        for (int j = 0; j < 5; j++) {
            fprintf(arquivo_tempo, ";%.6f", tempos[j]);
        }
        fprintf(arquivo_tempo, "\n");
        
        // Gera resultados de operações no arquivo CSV
        fprintf(arquivo_operacoes, "%d", tamanho);
        for (int j = 0; j < 5; j++) {
            fprintf(arquivo_operacoes, ";%lld;%lld", comparacoes[j], trocas[j]);
        }
        fprintf(arquivo_operacoes, "\n");
    }
    
    // Fecha arquivos
    fclose(arquivo_tempo);
    fclose(arquivo_operacoes);
    
    printf("\n\nBenchmark completo concluido!\n");
    printf("Arquivos gerados na pasta 'dados/':\n");
    printf("- resultados_tempo.csv\n");
    printf("- resultados_operacoes.csv\n");
}

// Testa um algoritmo específico 
void executarBenchmarkIndividual() {
    int opcao; // Algoritmo escolhido
    int tamanho; // Tamanho do array
    
    exibirMenuAlgoritmos(); // Mostra algoritmos
    printf("\nEscolha o algoritmo (1-5): ");
    scanf("%d", &opcao);
    
    // Verifica se opção é válida
    if (opcao < 1 || opcao > 5) {
        printf("Opcao invalida!\n");
        return;
    }
    
    printf("Digite o tamanho do array para teste: ");
    scanf("%d", &tamanho);
    
    void (*algoritmo_escolhido)(ConjuntoDados*); // Ponteiro para função
    char nome_algoritmo[50]; // Nome do algoritmo
    
    // Seleciona algoritmo conforme escolha
    switch(opcao) {
        case 1:
            algoritmo_escolhido = ordenacaoBolhaMelhorada;
            strcpy(nome_algoritmo, "Bubble Sort Melhorado");
            break;
        case 2:
            algoritmo_escolhido = ordenacaoInsercaoBinaria;
            strcpy(nome_algoritmo, "Insertion Sort com Busca Binaria");
            break;
        case 3:
            algoritmo_escolhido = ordenacaoSelecaoMelhorada;
            strcpy(nome_algoritmo, "Selection Sort Otimizado");
            break;
        case 4:
            algoritmo_escolhido = ordenacaoRapidaAleatoria;
            strcpy(nome_algoritmo, "Quick Sort com Pivo Aleatorio");
            break;
        case 5:
            algoritmo_escolhido = ordenacaoMesclagemIterativa;
            strcpy(nome_algoritmo, "Merge Sort Iterativo");
            break;
    }
    
    printf("\n=== TESTE INDIVIDUAL: %s ===\n", nome_algoritmo);
    
    // Executa 3 vezes para ter média mais precisa
    double tempo_total = 0;
    long long comp_total = 0, trocas_total = 0;
    int num_testes = 3;
    
    for (int i = 0; i < num_testes; i++) {
        ConjuntoDados *cd = criarConjuntoDados(tamanho);
        if (cd == NULL) {
            printf("Erro ao alocar memoria!\n");
            return;
        }
        
        gerarDadosAleatorios(cd); // Gera dados
        reiniciarContadores(cd); // Zera contadores 
        
        algoritmo_escolhido(cd); // Executa algoritmo
        
        // Soma resultados
        tempo_total += cd->tempo_execucao;
        comp_total += cd->comparacoes;
        trocas_total += cd->trocas;
        
        printf("Teste %d: %.6f segundos, %lld comparacoes, %lld trocas\n", 
               i+1, cd->tempo_execucao, cd->comparacoes, cd->trocas);
        
        liberarConjuntoDados(cd); // Libera memória
    }
    
    // Mostra médias
    printf("\n=== RESULTADOS FINAIS ===\n");
    printf("Media de tempo: %.6f segundos\n", tempo_total / num_testes);
    printf("Media de comparacoes: %.2f\n", (double)comp_total / num_testes);
    printf("Media de trocas: %.2f\n", (double)trocas_total / num_testes);
}

// Compara dois algoritmos lado a lado
void compararDoisAlgoritmos() {
    int alg1, alg2; // Dois algoritmos para comparar
    int tamanho; // Tamanho do array
    
    printf("=== COMPARACAO DE DOIS ALGORITMOS ===\n");
    exibirMenuAlgoritmos(); // Mostra algoritmos
    
    printf("\nEscolha o primeiro algoritmo (1-5): ");
    scanf("%d", &alg1);
    printf("Escolha o segundo algoritmo (1-5): ");
    scanf("%d", &alg2);
    
    // Verifica opções
    if (alg1 < 1 || alg1 > 5 || alg2 < 1 || alg2 > 5) {
        printf("Opcao invalida!\n");
        return;
    }
    
    printf("Digite o tamanho do array para teste: ");
    scanf("%d", &tamanho);
    
    // Array de ponteiros para funções (Algoritmos)
    void (*algoritmos[5])(ConjuntoDados*) = {
        ordenacaoBolhaMelhorada,
        ordenacaoInsercaoBinaria,
        ordenacaoSelecaoMelhorada,
        ordenacaoRapidaAleatoria,
        ordenacaoMesclagemIterativa
    };
    
    // Nomes dos algoritmos
    char *nomes_algoritmos[] = {
        "Bubble Sort Melhorado",
        "Insertion Sort com Busca Binaria",
        "Selection Sort Otimizado",
        "Quick Sort com Pivo Aleatorio",
        "Merge Sort Iterativo"
    };
    
    // Cria dois conjuntos de dados
    ConjuntoDados *cd1 = criarConjuntoDados(tamanho);
    ConjuntoDados *cd2 = criarConjuntoDados(tamanho);
    
    if (cd1 == NULL || cd2 == NULL) {
        printf("Erro ao alocar memoria!\n");
        if (cd1) liberarConjuntoDados(cd1);
        if (cd2) liberarConjuntoDados(cd2);
        return;
    }
    
    // Gera os mesmos dados para ambos (Para comparação justa)
    gerarDadosAleatorios(cd1);
    copiarConjuntoDados(cd1, cd2);
    
    reiniciarContadores(cd1);
    reiniciarContadores(cd2);
    
    // Executa primeiro algoritmo
    double inicio = get_high_res_time(); // Marca tempo inicial
    algoritmos[alg1-1](cd1); // Executa algoritmo 1
    double tempo1 = get_high_res_time() - inicio; // Calcula o tempo
    if (tempo1 < 0.000001) tempo1 = 0.000001; // Corrige valor muito pequeno
    
    // Executa segundo algoritmo
    inicio = get_high_res_time();
    algoritmos[alg2-1](cd2);
    double tempo2 = get_high_res_time() - inicio;
    if (tempo2 < 0.000001) tempo2 = 0.000001;
    
    // Mostra os resultados
    printf("\n=== RESULTADOS DA COMPARACAO ===\n");
    printf("\n%s:\n", nomes_algoritmos[alg1-1]);
    printf("- Tempo: %.6f segundos\n", tempo1);
    printf("- Comparacoes: %lld\n", cd1->comparacoes);
    printf("- Trocas: %lld\n", cd1->trocas);
    
    printf("\n%s:\n", nomes_algoritmos[alg2-1]);
    printf("- Tempo: %.6f segundos\n", tempo2);
    printf("- Comparacoes: %lld\n", cd2->comparacoes);
    printf("- Trocas: %lld\n", cd2->trocas);
    
    printf("\n=== DIFERENCA RELATIVA ===\n");
    
    // Calcula e mostra diferença (Correção de erro)
    if (tempo1 < 0.000001 && tempo2 < 0.000001) {
        printf("Ambos algoritmos foram muito rapidos (tempo < 1 microsegundo)\n");
    } else if (tempo2 > tempo1) {
        double razao = tempo2 / tempo1;
        printf("%s e %.2fx mais rapido que %s\n", 
               nomes_algoritmos[alg1-1], razao, nomes_algoritmos[alg2-1]);
    } else {
        double razao = tempo1 / tempo2;
        printf("%s e %.2fx mais rapido que %s\n", 
               nomes_algoritmos[alg2-1], razao, nomes_algoritmos[alg1-1]);
    }
    
    // Libera memória
    liberarConjuntoDados(cd1);
    liberarConjuntoDados(cd2);
}

// Testa com tamanhos específicos fornecidos pelo usuário
void testarComDadosEspecificos() {
    printf("=== TESTE COM TAMANHOS ESPECIFICOS ===\n");
    
    printf("\nDigite os tamanhos que deseja testar (separados por espaco):\n");
    printf("Exemplo: 100 500 1000 5000 10000\n");
    printf("Tamanhos: ");
    
    // Limpa o buffer do teclado
    while (getchar() != '\n');
    
    char linha[1000];
    fgets(linha, sizeof(linha), stdin); // Lê linha inteira
    
    int tamanhos[50]; // Array para armazenar tamanhos
    int num_tamanhos = 0; // Contador de tamanhos
    char *token = strtok(linha, " "); // Separa por espaços
    
    // Processa cada número
    while (token != NULL && num_tamanhos < 50) {
        tamanhos[num_tamanhos++] = atoi(token); // Converte para inteiro
        token = strtok(NULL, " "); // Próximo token
    }
    
    if (num_tamanhos == 0) {
        printf("Nenhum tamanho valido fornecido!\n");
        return;
    }
    
    printf("\n=== EXECUTANDO TESTES COM %d TAMANHOS ===\n", num_tamanhos);
    
    // Abre arquivo para salvar resultados
    FILE *arquivo = fopen("dados/teste_personalizado.csv", "w");
    if (!arquivo) {
        printf("Erro ao criar arquivo! Verifique a pasta 'dados'.\n");
        return;
    }
    
    // Cabeçalho do CSV
    fprintf(arquivo, "Tamanho;Tempo_Bubble;Tempo_Insertion;Tempo_Selection;Tempo_Quick;Tempo_Merge\n");
    
    // Testa cada tamanho
    for (int i = 0; i < num_tamanhos; i++) {
        int tamanho = tamanhos[i];
        if (tamanho <= 0) continue; // Ignora tamanhos inválidos
        
        printf("Testando tamanho %d...", tamanho);
        
        // Array de algoritmos
        void (*algoritmos[5])(ConjuntoDados*) = {
            ordenacaoBolhaMelhorada,
            ordenacaoInsercaoBinaria,
            ordenacaoSelecaoMelhorada,
            ordenacaoRapidaAleatoria,
            ordenacaoMesclagemIterativa
        };
        
        double tempos[5]; // Tempos de cada algoritmo
        
        // Executa cada algoritmo
        for (int j = 0; j < 5; j++) {
            ConjuntoDados *cd = criarConjuntoDados(tamanho);
            if (cd == NULL) {
                printf("Erro de memoria para tamanho %d\n", tamanho);
                fclose(arquivo);
                return;
            }
            
            gerarDadosAleatorios(cd);
            reiniciarContadores(cd);
            
            double inicio = get_high_res_time(); // Marca tempo
            algoritmos[j](cd); // Executa
            tempos[j] = get_high_res_time() - inicio; // Calcula o tempo
            if (tempos[j] < 0.000001) tempos[j] = 0.000001;
            
            liberarConjuntoDados(cd);
        }
        
        // Salva no arquivo
        fprintf(arquivo, "%d", tamanho);
        for (int j = 0; j < 5; j++) {
            fprintf(arquivo, ";%.6f", tempos[j]);
        }
        fprintf(arquivo, "\n");
        
        printf(" concluido!\n");
    }
    
    fclose(arquivo);
    printf("\nArquivo 'dados/teste_personalizado.csv' gerado com sucesso!\n");
}

// Testa algoritmos em listas encadeadas
void executarTestesListas() {
    printf("=== TESTES COM LISTAS DUPLAMENTE ENCADEADAS ===\n");
    
    int tamanho;
    printf("Digite o tamanho da lista para teste (recomendado: 1000-10000): ");
    scanf("%d", &tamanho);
    
    if (tamanho <= 0) {
        printf("Tamanho invalido!\n");
        return;
    }
    
    // Cria e preenche lista com números aleatórios
    ListaDupla *lista = criarListaAleatoria(tamanho);
    if (lista == NULL) {
        printf("Erro ao criar lista!\n");
        return;
    }
    
    // Testa Bubble Sort na Lista
    printf("\n=== TESTANDO BUBBLE SORT NA LISTA ===\n");
    double inicio = get_high_res_time(); // Marca tempo
    ordenacaoBolhaLista(lista); // Ordena lista com Bubble Sort
    double tempo_bubble = get_high_res_time() - inicio; // Calcula tempo
    if (tempo_bubble < 0.000001) tempo_bubble = 0.000001;
    
    printf("Bubble Sort na lista: %.6f segundos\n", tempo_bubble);
    
    // Verifica se ordenou corretamente
    if (verificarOrdenacaoLista(lista)) {
        printf("Lista ordenada corretamente!\n");
    } else {
        printf("ERRO: Lista nao ordenada corretamente!\n");
    }
    
    // Recria lista para Quick Sort
    liberarListaDupla(lista);
    lista = criarListaAleatoria(tamanho);
    
    // Testa Quick Sort na lista
    printf("\n=== TESTANDO QUICK SORT NA LISTA ===\n");
    inicio = get_high_res_time(); // Marca tempo
    ordenacaoRapidaLista(lista); // Ordena lista com Quick Sort
    double tempo_quick = get_high_res_time() - inicio; // Calcula tempo
    if (tempo_quick < 0.000001) tempo_quick = 0.000001;
    
    printf("Quick Sort na lista: %.6f segundos\n", tempo_quick);
    
    // Verifica se ordenou corretamente
    if (verificarOrdenacaoLista(lista)) {
        printf("Lista ordenada corretamente!\n");
    } else {
        printf("ERRO: Lista nao ordenada corretamente!\n");
    }
    
    printf("\n=== COMPARACAO COM ARRAYS ===\n");
    
    // Testa com arrays para comparação
    ConjuntoDados *cd = criarConjuntoDados(tamanho);
    if (cd == NULL) {
        printf("Erro ao criar array para comparacao!\n");
        liberarListaDupla(lista);
        return;
    }
    
    gerarDadosAleatorios(cd);
    reiniciarContadores(cd);
    
    inicio = get_high_res_time(); // Marca tempo
    ordenacaoBolhaMelhorada(cd); // Ordena array com Bubble Sort
    double tempo_bubble_array = cd->tempo_execucao; // Pega tempo
    
    printf("Bubble Sort no array: %.6f segundos\n", tempo_bubble_array);
    
    // CORREÇÃO DO ERRO DE CÁLCULO (-1.#Jx)
    if (tempo_bubble_array > 0.000001) {
        printf("Razao lista/array: %.2fx mais lento\n", tempo_bubble/tempo_bubble_array);
    } else {
        printf("Tempo do array muito rapido para comparacao precisa\n");
        printf("Tempo lista: %.6f segundos, Tempo array: %.6f segundos\n", 
               tempo_bubble, tempo_bubble_array);
    }
    
    // Libera memória
    liberarListaDupla(lista);
    liberarConjuntoDados(cd);
}

// Gera scripts para criar gráficos com GNUPlot
void gerarGraficosAutomaticamente() {
    printf("=== GERACAO DE GRAFICOS COM GNUPLOT ===\n");

    printf("\nGerando scripts para o gnuplot...\n");

    // Script de tempos
    FILE *script1 = fopen("graficos/grafico_tempos.plt", "w");
    if (script1) {
        fprintf(script1, "# GNUPlot Script para grafico de tempos\n\n");
        fprintf(script1, "set terminal png size 1200,800 enhanced\n"); // Define saída como PNG
        fprintf(script1, "set output 'grafico_tempos.png'\n\n"); // Nome do arquivo

        fprintf(script1, "set title 'Comparacao de Tempos de Execucao'\n"); // Título
        fprintf(script1, "set xlabel 'Tamanho do Array (n)'\n"); // Rótulo eixo X
        fprintf(script1, "set ylabel 'Tempo (segundos)'\n"); // Rótulo eixo Y
        fprintf(script1, "set logscale xy\n"); // Escala logarítmica
        fprintf(script1, "set grid\n"); // Grade
        fprintf(script1, "set key left top\n\n"); // Legenda no canto superior esquerdo

	// Comando para plotar (Usar dados obtidos no .CSV)
        fprintf(script1, "plot '../dados/resultados_tempo.csv' using 1:2 with lines lw 2 title 'Bubble Sort', \\\n");
        fprintf(script1, "     '' using 1:3 with lines lw 2 title 'Insertion Sort', \\\n");
        fprintf(script1, "     '' using 1:4 with lines lw 2 title 'Selection Sort', \\\n");
        fprintf(script1, "     '' using 1:5 with lines lw 2 title 'Quick Sort', \\\n");
        fprintf(script1, "     '' using 1:6 with lines lw 2 title 'Merge Sort'\n\n");

        fprintf(script1, "print \"Grafico salvo como grafico_tempos.png\"\n");
        fclose(script1);
    }

    // Script para gráfico de operações
    FILE *script2 = fopen("graficos/grafico_operacoes.plt", "w");
    if (script2) {
        fprintf(script2, "# GNUPlot Script para grafico de operacoes\n\n");
        fprintf(script2, "set terminal png size 1200,800 enhanced\n"); // Define saída
        fprintf(script2, "set output 'grafico_operacoes.png'\n\n"); // Nome do arquivo

        fprintf(script2, "set multiplot layout 2,1\n\n"); // Divide em 2 gráficos ( 2 linhas, 1 coluna)

        // Parte superior - Comparações
        fprintf(script2, "set title 'Numero de Comparacoes por Algoritmo'\n");
        fprintf(script2, "set xlabel 'Tamanho do Array (n)'\n");
        fprintf(script2, "set ylabel 'Numero de Comparacoes'\n");
        fprintf(script2, "set logscale xy\n");
        fprintf(script2, "set grid\n");
        fprintf(script2, "set key left top\n\n");

        fprintf(script2, "plot '../dados/resultados_operacoes.csv' using 1:2 with lines lw 2 title 'Bubble Sort', \\\n");
        fprintf(script2, "     '' using 1:4 with lines lw 2 title 'Insertion Sort', \\\n");
        fprintf(script2, "     '' using 1:6 with lines lw 2 title 'Selection Sort', \\\n");
        fprintf(script2, "     '' using 1:8 with lines lw 2 title 'Quick Sort', \\\n");
        fprintf(script2, "     '' using 1:10 with lines lw 2 title 'Merge Sort'\n\n");

        // Parte inferior - Trocas
        fprintf(script2, "set title 'Numero de Trocas por Algoritmo'\n");
        fprintf(script2, "set ylabel 'Numero de Trocas'\n\n");

        fprintf(script2, "plot '../dados/resultados_operacoes.csv' using 1:3 with lines lw 2 title 'Bubble Sort', \\\n");
        fprintf(script2, "     '' using 1:5 with lines lw 2 title 'Insertion Sort', \\\n");
        fprintf(script2, "     '' using 1:7 with lines lw 2 title 'Selection Sort', \\\n");
        fprintf(script2, "     '' using 1:9 with lines lw 2 title 'Quick Sort', \\\n");
        fprintf(script2, "     '' using 1:11 with lines lw 2 title 'Merge Sort'\n\n");

        fprintf(script2, "unset multiplot\n");
        fprintf(script2, "print \"Grafico salvo como grafico_operacoes.png\"\n");

        fclose(script2);
    }

    printf("Scripts gerados na pasta 'graficos/':\n");
    printf("- grafico_tempos.plt\n");
    printf("- grafico_operacoes.plt\n\n");

    printf("Para gerar os graficos:\n");
    printf("1. cd graficos\n");
    printf("2. gnuplot grafico_tempos.plt\n");
    printf("3. gnuplot grafico_operacoes.plt\n\n");
}

// Mostra Visualização interativa da ordenação
void visualizarOrdenacaoInterativa() {
    printf("=== VISUALIZACAO DE ORDENACAO EM TEMPO REAL ===\n");
    
    printf("\nEste modo demonstra visualmente como cada algoritmo funciona.\n");
    printf("Vamos mostrar uma pequena amostra de 20 elementos:\n\n");
    
    ConjuntoDados *cd = criarConjuntoDados(20); // Cria array pequeno
    if (cd == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }
    
    gerarDadosAleatorios(cd); // Gera números aleatórios
    
    printf("Array original: ");
    for (int i = 0; i < cd->tamanho; i++) {
        printf("%d ", cd->dados[i]); // Mostra array original
    }
    printf("\n\n");
    
    printf("Escolha o algoritmo para visualizar:\n");
    exibirMenuAlgoritmos(); // Mostra opções
    printf("\nOpcao: ");
    
    int opcao;
    scanf("%d", &opcao);
    
    void (*algoritmo)(ConjuntoDados*); // Ponteiro para função
    char nome[50]; // Nome do algoritmo
    
// Seleciona algoritmo
    switch(opcao) {
        case 1:
            algoritmo = ordenacaoBolhaMelhorada;
            strcpy(nome, "Bubble Sort Melhorado");
            break;
        case 2:
            algoritmo = ordenacaoInsercaoBinaria;
            strcpy(nome, "Insertion Sort com Busca Binaria");
            break;
        case 3:
            algoritmo = ordenacaoSelecaoMelhorada;
            strcpy(nome, "Selection Sort Otimizado");
            break;
        case 4:
            algoritmo = ordenacaoRapidaAleatoria;
            strcpy(nome, "Quick Sort com Pivo Aleatorio");
            break;
        case 5:
            algoritmo = ordenacaoMesclagemIterativa;
            strcpy(nome, "Merge Sort Iterativo");
            break;
        default: 
            printf("Opcao invalida!\n");
            liberarConjuntoDados(cd);
            return;
    }
    
    printf("\nExecutando %s...\n", nome);
    algoritmo(cd); // Executa algoritmo escolhido
    
    printf("\nArray ordenado: ");
    for (int i = 0; i < cd->tamanho; i++) {
        printf("%d ", cd->dados[i]); // Mostra array ordenado
    }
    printf("\n\n");
    
    // Mostra estatísticas
    printf("Estatisticas:\n");
    printf("- Tempo de execucao: %.6f segundos\n", cd->tempo_execucao);
    printf("- Comparacoes realizadas: %lld\n", cd->comparacoes);
    printf("- Trocas realizadas: %lld\n", cd->trocas);
    
    liberarConjuntoDados(cd); // Libera memória
}

// Verifica se o array está ordenado
int verificarOrdenacaoArray(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) { // Se o elemento for maior que próximo
            return 0; // Não está ordenado
        }
    }
    return 1; // Está ordenado
}