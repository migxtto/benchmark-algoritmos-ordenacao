# GNUPlot Script para grafico de tempos

set terminal png size 1200,800 enhanced
set output 'grafico_tempos.png'

set title 'Comparacao de Tempos de Execucao'
set xlabel 'Tamanho do Array (n)'
set ylabel 'Tempo (segundos)'
set logscale xy
set grid
set key left top

plot '../dados/resultados_tempo.csv' using 1:2 with lines lw 2 title 'Bubble Sort', \
     '' using 1:3 with lines lw 2 title 'Insertion Sort', \
     '' using 1:4 with lines lw 2 title 'Selection Sort', \
     '' using 1:5 with lines lw 2 title 'Quick Sort', \
     '' using 1:6 with lines lw 2 title 'Merge Sort'

print "Grafico salvo como grafico_tempos.png"
