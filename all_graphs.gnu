set terminal png size 1200,800 enhanced font "Arial,12"

# График ускорения для всех кластеров
set output "speedup_comparison.png"
set title "Сравнение ускорения для разного количества кластеров"
set xlabel "Количество потоков"
set ylabel "Ускорение (раз)"
set grid
set key left top
set xrange [0:21]
set yrange [0:4]
set xtics 2

plot '-' with linespoints lw 2 pt 7 ps 1.2 title "4 кластера", \
     '-' with linespoints lw 2 pt 9 ps 1.2 title "10 кластеров", \
     '-' with linespoints lw 2 pt 5 ps 1.2 title "20 кластеров", \
     '-' with linespoints lw 2 pt 13 ps 1.2 title "30 кластеров"
# 4 кластера
1 1.00
2 0.95
4 1.40
8 1.69
12 1.89
16 2.00
20 2.01
e
# 10 кластеров
1 1.00
2 1.22
4 1.75
8 2.28
12 2.71
16 2.91
20 2.96
e
# 20 кластеров
1 1.00
2 1.30
4 1.97
8 2.65
12 3.15
16 3.49
20 3.44
e
# 30 кластеров
1 1.00
2 1.30
4 1.97
8 2.65
12 3.15
16 3.49
20 3.44
e

# График эффективности для всех кластеров
set output "efficiency_comparison.png"
set title "Сравнение эффективности для разного количества кластеров"
set ylabel "Эффективность (%)"
set yrange [0:110]
set key right top

plot '-' with linespoints lw 2 pt 7 ps 1.2 title "4 кластера", \
     '-' with linespoints lw 2 pt 9 ps 1.2 title "10 кластеров", \
     '-' with linespoints lw 2 pt 5 ps 1.2 title "20 кластеров", \
     '-' with linespoints lw 2 pt 13 ps 1.2 title "30 кластеров"
# 4 кластера
1 100.0
2 47.4
4 35.0
8 21.1
12 15.8
16 12.5
20 10.1
e
# 10 кластеров
1 100.0
2 60.8
4 43.9
8 28.5
12 22.6
16 18.2
20 14.8
e
# 20 кластеров
1 100.0
2 65.0
4 49.2
8 33.1
12 26.3
16 21.8
20 17.2
e
# 30 кластеров
1 100.0
2 65.0
4 49.2
8 33.1
12 26.3
16 21.8
20 17.2
e

# График времени выполнения
set output "time_comparison.png"
set title "Время выполнения для разного количества кластеров"
set ylabel "Время (секунды)"
set yrange [0:90]
set key right top

plot '-' with linespoints lw 2 pt 7 ps 1.2 title "4 кластера", \
     '-' with linespoints lw 2 pt 9 ps 1.2 title "10 кластеров", \
     '-' with linespoints lw 2 pt 5 ps 1.2 title "20 кластеров", \
     '-' with linespoints lw 2 pt 13 ps 1.2 title "30 кластеров"
# 4 кластера
1 20.9
2 22.0
4 14.9
8 12.4
12 11.0
16 10.4
20 10.4
e
# 10 кластеров
1 47.7
2 39.2
4 27.2
8 20.9
12 17.6
16 16.4
20 16.1
e
# 20 кластеров
1 84.4
2 64.9
4 42.9
8 31.8
12 26.8
16 24.2
20 24.6
e
# 30 кластеров
1 84.4
2 64.9
4 42.9
8 31.8
12 26.8
16 24.2
20 24.6
e