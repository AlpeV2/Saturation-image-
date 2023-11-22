prog.exe :main.o graphe.o pixel.o
	g++ -Wall -o prog.exe main.o graphe.o pixel.o

graphe.o : graphe.cpp
	g++ -Wall -c graphe.cpp

main.o:	main.cpp
	g++ -Wall -c main.cpp

pixel.o : pixel.cpp
	g++ -Wall -c pixel.cpp

clean :
	rm -f *.o ; rm -f *.exe