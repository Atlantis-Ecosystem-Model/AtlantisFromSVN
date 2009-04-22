include ../Makefile.inc

OBJECTS = atTestCatchOutput.o atTestTracerOutput.o
SOURCES = $(OBJECTS:.o=.c)

all: libattest.a

libattest.a: $(OBJECTS)
	ar cr libattest.a $(OBJECTS)
	ranlib libattest.a
	# get rid of the .o files.
	#rm -f *.o

clean:
	rm -f *.o *.a

