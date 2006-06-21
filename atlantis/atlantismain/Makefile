include ../Makefile.inc

OBJECTS = atlantismain.o

LIBS += -latassess -latphysics -latecology -lateconomic -latmanage \
	-latphysics -lsjwlib \
	-lnetcdf -lm

DEPLIBS = ../atassess/libatassess.a ../atphysics/libatphysics.a \
	../atecology/libatecology.a ../ateconomic/libateconomic.a \
	../atmanage/libatmanage.a ../sjwlib/libsjwlib.a

SOURCES = $(OBJECTS:.o=.c)

all: atlantis #atlantis-ef

atlantis: atlantismain.o unix.o $(DEPLIBS)
	$(CC) $(LDFLAGS) -o atlantis atlantismain.o unix.o $(LIBS)

atlantis-ef: atlantismain.o unix.o $(DEPLIBS)
	$(CC) $(LDFLAGS) -o atlantis-ef atlantismain.o unix.o $(LIBS) -lefence

clean:
	rm -f *.o *.a
