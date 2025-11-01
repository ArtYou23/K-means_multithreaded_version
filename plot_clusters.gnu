set terminal png size 1200,900 enhanced font "Arial,14"
set xrange [0:100]
set yrange [0:100]
set xlabel "X coordinate"
set ylabel "Y coordinate" 
set key outside right top
set grid

# Палитра из 12 ярких цветов (можно добавить больше)
set palette defined (0 "red", 1 "blue", 2 "green", 3 "orange", \
                     4 "purple", 5 "brown", 6 "pink", 7 "cyan", \
                     8 "magenta", 9 "gold", 10 "dark-green", 11 "navy")

# Стиль для центроидов
set style line 100 lc rgb "#000000" pt 9 ps 3.0

do for [i=1:20] {
    set output sprintf("cluster_iteration_%d.png", i)
    set title sprintf("K-Means Clustering - Iteration %d", i)
    
    # Динамическое построение для любого количества кластеров
    plot for [j=0:7] sprintf("iteration_%d.dat", i) index (j+1) \
         using 1:2:(column(3)) with points pt 7 ps 1.2 lc palette title sprintf("Cluster %d", j), \
         sprintf("iteration_%d.dat", i) index 0 using 1:2 with points ls 100 title "Centroids"
}