passwords: main.o vault.o crypto.o password.o ui.o
	gcc -o passwords main.o vault.o crypto.o password.o ui.o

main.o: main.c vault.h ui.h
	gcc -c main.c -o main.o

vault.o: vault.c vault.h
	gcc -c vault.c -o vault.o

crypto.o: crypto.c crypto.h
	gcc -c crypto.c -o crypto.o

password.o: password.c password.h
	gcc -c password.c -o password.o

ui.o: ui.c ui.h vault.h crypto.h password.h
	gcc -c ui.c -o ui.o

clean:
	rm -f *.o passwords