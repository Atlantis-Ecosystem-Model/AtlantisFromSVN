include ../Makefile.inc

OBJECTS = atlantisTest.o outputEcologyData.o outputEconomicData.o outputManageData.o outputAssessData.o outputBM.o  testReadRunParams.o

LIBS +=  -latlantisutil -latassess -latphysics -latecology -lateconomic -latmanage \
	-latphysics -latlantisutil  -lcunit -lsjwlib  -latfileconvert\
	-lnetcdf -lm


DEPLIBS = ../atassess/libatassess.a ../atphysics/libatphysics.a \
	../atecology/libatecology.a ../ateconomic/libateconomic.a \
	../atmanage/libatmanage.a  ../atFileConvert/libatfileconvert.a \
	outputAssessData.o  ../atlantisUtil/libatlantisutil.a   ../sjwlib/libsjwlib.a \
	
SOURCES = $(OBJECTS:.o=.c)

all: atlantisTestSuite

atlantisTestSuite: $(OBJECTS) $(DEPLIBS)
	$(CC) $(LDFLAGS) -o atlantisTestSuite $(OBJECTS) $(LIBS)
	mv atlantisTestSuite debug
	# get rid of the .o files.
	#rm -f *.o
	
clean:
	rm -f *.o *.a
