README - Sistema de Benchmark de Algoritmos de Ordenação

Este projeto em C implementa um sistema completo de benchmark para comparar diferentes algoritmos de ordenação aplicados tanto em
arrays quanto em listas duplamente encadeadas.
O sistema realiza:
	- Benchmark completo de todos algoritmos
	- Teste individual de algoritmos
	- Comparação entre dois algoritmos
	- Testes com tamanhos personalizados 
	- Benchmark e comparação usando listas duplamente encadeadas
	- Geração automática de scripts de gráficos via Gnuplot
	- Exportação dos resultados em arquivos .csv


/ Onde encontrar cada parte do projeto:
1. O executável do programa (benchmark.exe):
O executável está localizado na pasta raiz, pois o programa acessa arquivos e gera saídas usando caminhos como: "dados/resultados_tempo.csv" e
"graficos/grafico_tempos.plt".

2. Códigos-fonte:
Todos os arquivos ".c" e ".h" usados no projeto estão dentro da pasta "codigos"

3. Arquivos de saída:
Todos os resultados de benchmark são salvos automaticamente na pasta "dados"

4. Scripts e gráficos do Gnuplot
A opção 6 do menu interativo do programa gera automaticamente dois scripts: "grafico_tempos.plt" e "grafico_operacoes.plt" na pasta "graficos"


/ Como gerar os gráficos com os dados obtidos:
1. No CMD entre na pasta graficos e execute o gnuplot
2. então digite: set datafile separator ";"
3. agora: load "grafico_tempos.plt"
4. depois: load "grafico_operacoes.plt"
5. Agora o Script irá gerar dois arquivos ".png" na pasta graficos usando os dados coletados anteriormente.

				
