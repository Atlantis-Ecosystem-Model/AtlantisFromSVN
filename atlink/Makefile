include ../Makefile.inc

OBJECTS = atComms.o atlinkexport.o atlinkimport.o atlinkconversion.o

SOURCES = $(OBJECTS:.o=.c)

all: libatlink.a

libatlink.a: $(OBJECTS)
	ar cr libatlink.a $(OBJECTS)
	ranlib libatlink.a
	# get rid of the .o files.
	#rm -f *.o

clean:
	rm -f *.o *.a
