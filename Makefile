prog.exe :main.o graphe.o element.o
	g++ -Wall -o prog.exe main.o graphe.o element.o

graphe.o : graphe.cpp
	g++ -Wall -c graphe.cpp

main.o:	main.cpp
	g++ -Wall -c main.cpp

element.o : element.cpp
	g++ -Wall -c element.cpp

clean :
	rm -f *.o ; rm -f *.exe