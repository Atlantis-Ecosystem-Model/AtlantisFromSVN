include ../Makefile.inc

OBJECTS = atBioltoXML.o atCreateXML.o

SOURCES = $(OBJECTS:.o=.c)

all: libatConvertAtlantis.a

libatConvertAtlantis.a: $(OBJECTS)
	ar cr libatConvertAtlantis.a $(OBJECTS)
	ranlib libatConvertAtlantis.a
	# get rid of the .o files.
	#rm -f *.o

clean:
	rm -f *.o *.a
