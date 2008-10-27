include ../Makefile.inc
#WARN +=-Werror
OBJECTS = atlantisutil.o arrayUtil.o hash.o unix.o atIOUtil.o atFunctionGroupIO.o atPhysChemIO.o

SOURCES = $(OBJECTS:.o=.c)

all: libatlantisutil.a

libatlantisutil.a: $(OBJECTS)
	ar cr libatlantisutil.a $(OBJECTS)
	ranlib libatlantisutil.a
	# get rid of the .o files.
	#rm -f *.o

clean:
	rm -f *.o *.a
