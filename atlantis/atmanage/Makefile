include ../Makefile.inc

OBJECTS = atannualmanage.o atfisheriests.o atharvest.o atmanage.o \
	atmanagesetup.o athmindx.o atmpats.o atmanageio.o


SOURCES = $(OBJECTS:.o=.c)

all: libatmanage.a

libatmanage.a: $(OBJECTS)
	ar cr libatmanage.a $(OBJECTS)
	ranlib libatmanage.a

clean:
	rm -f *.o *.a
