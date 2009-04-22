include ../Makefile.inc
#WARN +=-Werror

OBJECTS = atbioirrig.o atbioturb.o atboundary.o atdecay.o atdeposition.o \
	atdiagIO.o atepiIO.o atfishstatIO.o atgas.o atgeomIO.o \
	athydromod.o atindex.o atparamIO.o atphysIO.o atphysics.o \
	atprofile.o atreadbm.o atsaturation.o atsedprops.o atsettle.o \
	atsourcesink.o atsummaryIO.o atsuspension.o attempsalt.o \
	attracerIO.o attransport.o atvdiff.o atvertgeom.o atvmix.o \
	athdiff.o atPhysicsModule.o

SOURCES = $(OBJECTS:.o=.c)

all: libatphysics.a

libatphysics.a: $(OBJECTS)
	ar cr libatphysics.a $(OBJECTS)
	ranlib libatphysics.a
	#get rid of the .o files
	#rm -f *.o

clean:
	rm -f *.o *.a
