all: derle bagla calistir

derle:
	g++ -c -I "./include" ./src/Dugum.cpp -o ./lib/Dugum.o
	g++ -c -I "./include" ./src/Agac.cpp -o ./lib/Agac.o
	g++ -c -I "./include" ./src/Kuyruk.cpp -o ./lib/Kuyruk.o
	g++ -c -I "./include" ./src/Yonetim.cpp -o ./lib/Yonetim.o
	g++ -c -I "./include" ./src/main.cpp -o ./lib/main.o

bagla:
	g++ ./lib/Dugum.o ./lib/Agac.o ./lib/Kuyruk.o ./lib/Yonetim.o ./lib/main.o -o ./bin/program.exe

calistir:
	./bin/program.exe