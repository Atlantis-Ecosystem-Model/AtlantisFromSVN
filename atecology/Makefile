include ../Makefile.inc

OBJECTS = atannualbiology.o atbiolmessage.o atbiology.o atbiolsetup.o \
	atbiophysics.o atcalibtools.o atecology.o atecologyts.o \
	atfluxbreakdown.o atmovement.o atprocess.o atq10.o attime.o \
	atvertprocesses.o atbiolParamIO.o atbiolIOCheck.o atbiolSpeciesParamIO.o \
	outputEcologyArrays.o atbiolUtil.o

SOURCES = $(OBJECTS:.o=.c)

LIBS += -latlantisUtil -lsjwlib -lnetcdf -lm

DEPLIBS = ../atlantisUtil/libatlantisUtil.a 

all: libatecology.a

libatecology.a: $(OBJECTS)
	ar cr libatecology.a $(OBJECTS)
	ranlib libatecology.a
	# get rid of the .o files.
	#rm -f *.o

clean:
	rm -f *.o *.a
