include ../Makefile.inc


OBJECTS = atlantisutil.o unix.o arrayUtil.o


SOURCES = $(OBJECTS:.o=.c)

all: libatlantisutil.a


libatlantisutil.a: $(OBJECTS)
	ar cr libatlantisutil.a $(OBJECTS)
	ranlib libatlantisutil.a
	# get rid of the .o files.
	#rm -f *.o

clean:
	rm -f *.o *.a
