set term qt

reset
set title "Temporal Density Development"
set xlabel "Step"
set ylabel "Tree Density"
#set xrange [-0.1:9]
#set yrange [-0.1:10] 
f(x)=a*x+b
#fit f(x) "density.dat" using ($1<4?log($1):0/0):($2==0?0/0:(log($2))) via a,b
#plot "density.dat" using (log($1)):($2==0?0/0:(log($2))) notitle,f(x) notitle
plot "density.dat" using 1:2 notitle
pause 0



