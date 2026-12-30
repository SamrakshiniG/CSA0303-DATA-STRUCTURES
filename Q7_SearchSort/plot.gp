set terminal pngcairo size 1300,720 font "Liberation Serif,18"
set output "graph_gnuplot.png"
set title "Sorting time in ms (log scale)"
set ylabel "Mean time (ms)"
set bmargin 4
set logscale y
set yrange [0.01:100000]
set style data histograms
set style histogram clustered gap 1
set style fill solid border -1
set grid ytics
set key top left
plot "timings.dat" using 2:xtic(1) title "Bubble" lc rgb "#4472c4", "" using 3 title "Selection" lc rgb "#ed7d31", "" using 4 title "Insertion" lc rgb "#70ad47"
