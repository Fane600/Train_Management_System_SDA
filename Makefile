build:
	gcc -g -o tema1 functii.c main.c
run:
	./tema1
clean:
	rm tema1
valgrind:
	valgrind --leak-check=yes --track-origins=yes ./tema1