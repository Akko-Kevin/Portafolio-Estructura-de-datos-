cflags = -std=c99 -O2 
dflags = -std=c99 -g
includes = -I ../iostring -I ../datastructures/nodo -I ../datastructures/lista -I ../datastructures/arbol -I ../datastructures/tablashash
libs = ../../lib -lHashQ -lArbol -liostring
source = $(wildcard *.c) 
output = ../../bin/practica8

build :
	gcc $(cflags) $(source) -o $(output) $(includes) -L $(libs)
	@echo "Compilo Exitosamente!!!"
run :
	$(output).exe
rebuild:
	make -C ..\datastructures\arbol
	make -C ..\datastructures\tablashash\cuadratica
	gcc $(cflags) $(source) -o $(output) $(includes) -L $(libs)
	@echo "Compilo Exitosamente!!!"
