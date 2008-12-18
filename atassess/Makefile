include ../Makefile.inc
OBJECTS = atclassical.o atindices.o atsample.o atsurvey.o \
	atassessprmIO.o atdatareading.o atmemory.o atsamplesetup.o \
	atwriting.o atattribute.o atdiet.o atnetwork.o atsolve.o  \
	outputAssessArrays.o atAssessStructure.o
	
SOURCES = $(OBJECTS:.o=.c)

all: libatassess.a

libatassess.a: $(OBJECTS)
	ar cr libatassess.a $(OBJECTS)
	ranlib libatassess.a
	# get rid of the .o files.
	#rm -f *.o

clean:
	rm -f *.o *.a

