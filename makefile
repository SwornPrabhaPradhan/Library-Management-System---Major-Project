lms: main.o common.o book.o issue.o search.o display.o file.o
	cc main.o common.o book.o issue.o search.o display.o file.o -o lms

main.o: main.c
	cc -c main.c

common.o: common.c
	cc -c common.c

book.o: book.c
	cc -c book.c

issue.o: issue.c
	cc -c issue.c

search.o: search.c
	cc -c search.c

display.o: display.c
	cc -c display.c

file.o: file.c
	cc -c file.c

clean:
	rm -f *.o lms

