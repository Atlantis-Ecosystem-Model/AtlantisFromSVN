include ../Makefile.inc

OBJECTS = ateconhelp.o ateconindicator.o ateconomic.o ateconomicsetup.o \
	ateconresponse.o ateconts.o atquota.o ateconeffort.o

SOURCES = $(OBJECTS:.o=.c)

all: libateconomic.a

libateconomic.a: $(OBJECTS)
	ar cr libateconomic.a $(OBJECTS)
	ranlib libateconomic.a

clean:
	rm -f *.o *.a
