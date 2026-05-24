# IMS Projekt - Modelovani pozaru pomoci celularniho automatu
# Autori: Pavel Sklenar (xsklen12), Matej Hlavka (xhlavk08)

all: wildfire

run: experiment1 experiment2 experiment3 experiment4 experiment5 experiment6 experiment7 experiment8 experiment9

wildfire:	main.o cellsAreaMap.o singleCell.o
		g++ main.o cellsAreaMap.o singleCell.o -o wildfire -g -lGLU -lGL -lglut

main.o: main.cpp cellsAreaMap.h singleCell.h
	g++ -o main.o -c main.cpp -g -lGLU -lGL -lglut

cellsAreaMap.o: cellsAreaMap.cpp cellsAreaMap.h
	g++ -o cellsAreaMap.o -c cellsAreaMap.cpp -g -lGLU -lGL -lglut

singleCell.o: singleCell.cpp singleCell.h
	g++ -o singleCell.o -c singleCell.cpp -g -lGLU -lGL -lglut

experiment1:
	./wildfire -o experiment1.txt

experiment2:
	./wildfire --speed 11 --windspeed 1 -o experiment2.txt

experiment3:
	./wildfire --speed 11 --p0 0.4 --windspeed 1 -o experiment3.txt

experiment4:
	./wildfire --speed 11 -j -o experiment4.txt

experiment5:
	./wildfire --speed 11 -e  -o experiment5.txt

experiment6:
		./wildfire --time 6 -o experiment6.txt

experiment7:
			./wildfire --speed 11 --windspeed 10 -o experiment7.txt

experiment8:
			./wildfire --speed 11 --windspeed 1 --c1 0.15 --c2 0.4 --as 0.47 --p0 0.6  -o experiment8.txt

experiment9:
			./wildfire --speed 11 --windspeed 1 --c1 0.15 --p0 0.0 -j -e -o experiment9.txt

clean:
	rm -f *.o wildfire
