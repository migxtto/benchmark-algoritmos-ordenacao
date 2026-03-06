# GNUPlot Script para grafico de operacoes

set terminal png size 1200,800 enhanced
set output 'grafico_operacoes.png'

set multiplot layout 2,1

set title 'Numero de Comparacoes por Algoritmo'
set xlabel 'Tamanho do Array (n)'
set ylabel 'Numero de Comparacoes'
set logscale xy
set grid
set key left top

plot '../dados/resultados_operacoes.csv' using 1:2 with lines lw 2 title 'Bubble Sort', \
     '' using 1:4 with lines lw 2 title 'Insertion Sort', \
     '' using 1:6 with lines lw 2 title 'Selection Sort', \
     '' using 1:8 with lines lw 2 title 'Quick Sort', \
     '' using 1:10 with lines lw 2 title 'Merge Sort'

set title 'Numero de Trocas por Algoritmo'
set ylabel 'Numero de Trocas'

plot '../dados/resultados_operacoes.csv' using 1:3 with lines lw 2 title 'Bubble Sort', \
     '' using 1:5 with lines lw 2 title 'Insertion Sort', \
     '' using 1:7 with lines lw 2 title 'Selection Sort', \
     '' using 1:9 with lines lw 2 title 'Quick Sort', \
     '' using 1:11 with lines lw 2 title 'Merge Sort'

unset multiplot
print "Grafico salvo como grafico_operacoes.png"
