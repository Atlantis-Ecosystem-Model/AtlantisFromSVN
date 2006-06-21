include ../Makefile.inc

OBJECTS = atannualbiology.o atbiolmessage.o atbiology.o atbiolsetup.o \
	atbiophysics.o atcalibtools.o atecology.o atecologyts.o \
	atfluxbreakdown.o atmovement.o atprocess.o atq10.o attime.o \
	atvertprocesses.o

SOURCES = $(OBJECTS:.o=.c)

all: libatecology.a

libatecology.a: $(OBJECTS)
	ar cr libatecology.a $(OBJECTS)
	ranlib libatecology.a

clean:
	rm -f *.o *.a
