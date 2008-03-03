include ../Makefile.inc

OBJECTS = atlantisTest.o outputEcologyData.o outputEconomicData.o outputManageData.o testReadRunParams.o

LIBS +=  -latlantisutil -latassess -latphysics -latecology -lateconomic -latmanage \
	-latphysics -latlantisutil -lcunit -lsjwlib \
	-lnetcdf -lm

DEPLIBS = ../atassess/libatassess.a ../atphysics/libatphysics.a \
	../atecology/libatecology.a ../ateconomic/libateconomic.a \
	../atmanage/libatmanage.a  ../atlantisUtil/libatlantisutil.a   ../sjwlib/libsjwlib.a

SOURCES = $(OBJECTS:.o=.c)

all: atlantisTestSuite

atlantisTestSuite: $(OBJECTS) $(DEPLIBS)
	$(CC) $(LDFLAGS) -o atlantisTestSuite $(OBJECTS) $(LIBS)
	mkdir -p debug
	mv atlantisTestSuite debug
	# get rid of the .o files.
	#rm -f *.o

clean:
	rm -f *.o *.a
