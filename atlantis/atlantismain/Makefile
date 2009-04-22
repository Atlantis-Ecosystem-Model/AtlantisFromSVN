include ../Makefile.inc
#WARN +=-Werror

OBJECTS = atlantismain.o

#LIBS +=  -latlantisutil -latassess -latphysics -latecology -lateconomic -latmanage \
#	-latphysics -latlantisutil  -lsjwlib  -latfileconvert -latConvertAtlantis \
#	-lnetcdf -latlink $(shell pkg-config --libs libcsoap)-lnanohttp -lm -lgcov

LIBS +=  -latlantisutil -latassess -latphysics -latecology -lateconomic -latmanage \
	-latphysics -latlantisutil  -lsjwlib  -latfileconvert -latConvertAtlantis \
	-lnetcdf -latlink $(shell pkg-config --libs libcsoap) -lnanohttp -lproj -lm 
	
DEPLIBS = ../atassess/libatassess.a ../atphysics/libatphysics.a \
	../atecology/libatecology.a ../ateconomic/libateconomic.a \
	../atmanage/libatmanage.a  ../atFileConvert/libatfileconvert.a ../ConvertAtlantis/libatConvertAtlantis.a \
	../atlantisUtil/libatlantisutil.a   ../sjwlib/libsjwlib.a  
	

SOURCES = $(OBJECTS:.o=.c)

all: atlantis #atlantis-ef

atlantis: $(OBJECTS) $(DEPLIBS)
	$(CC) $(LDFLAGS) -o atlantis $(OBJECTS) $(LIBS)
	# get rid of the .o files.
	#rm -f *.o
	
atlantis-ef: atlantismain.o unix.o $(DEPLIBS)
	$(CC) $(LDFLAGS) -o atlantis-ef atlantismain.o  $(LIBS) -lefence

clean:
	rm -f *.o *.a
	rm atlantis
