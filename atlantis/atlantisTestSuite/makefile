include ../Makefile.inc

OBJECTS = atlantisTest.o outputEcologyData.o outputEconomicData.o  \
	outputManageData.o outputAssessData.o outputBM.o  testReadRunParams.o \
	atEcologyTest.o atlantisTestUtil.o

LIBS +=  -latlantisutil -latassess -latphysics -latecology -lateconomic -latmanage \
	-latphysics -latlantisutil  -lcunit -lsjwlib  -lnanohttp -latfileconvert -latConvertAtlantis\
	-lnetcdf -lm -lgcov


DEPLIBS = ../atassess/libatassess.a ../atphysics/libatphysics.a \
	../atecology/libatecology.a ../ateconomic/libateconomic.a \
	../atmanage/libatmanage.a  ../atFileConvert/libatfileconvert.a \
	 ../atlantisUtil/libatlantisutil.a   ../sjwlib/libsjwlib.a \
	

SOURCES = $(OBJECTS:.o=.c)

all: atlantisTestSuite

atlantisTestSuite: $(OBJECTS) $(DEPLIBS)
	$(CC) $(LDFLAGS) -o atlantisTestSuite $(OBJECTS) $(LIBS)

clean:
	rm -f *.o *.a
