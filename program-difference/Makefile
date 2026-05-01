all: difference

difference: difference.o ../lib/libapplication.a ../lib/libcommands.a ../lib/libaudiofiles.a
	g++ -L../lib -o $@ $< -lcommands -lapplication -laudiofiles

difference.o: difference.cpp ../include/difference_aux.h
	g++ -I../include -o $@ -c $<

install: difference

clean:
	-rm -f *.o difference
