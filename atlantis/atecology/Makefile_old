include ../Makefile.inc

#WARN +=-Werror
OBJECTS = atbiolUtil.o atannualbiology.o atbiolmessage.o atbiology.o atbiolsetup.o \
	atbiophysics.o atcalibtools.o atecology.o atecologyts.o \
	atfluxbreakdown.o atmovement.o atprocess.o atq10.o attime.o \
	atvertprocesses.o atbiolSpeciesParamIO.o \
	outputEcologyArrays.o atBuildTracer.o saveEcologyModule.o atGroupProcesses.o \
	atBiologyXMLParamIO.o atEcologyModule.o atNutrient.o atPhysChemIO.o 


HEADERS = atbiology.h atbiolParamIO.h atbiosetup.h atecology.h atecologyModule.h atlog.h atnamelist.h attime.h
SOURCES = $(OBJECTS:.o=.c)

LIBS += -latlantisUtil -latConvertAtlantis -lsjwlib -lnetcdf -lm

DEPLIBS = ../atlantisUtil/libatlantisUtil.a 

all: libatecology.a

libatecology.a: $(OBJECTS) 
	ar cr libatecology.a $(OBJECTS)
	ranlib libatecology.a
	# get rid of the .o files.
	#rm -f *.o

clean:
	rm -f *.o *.a
