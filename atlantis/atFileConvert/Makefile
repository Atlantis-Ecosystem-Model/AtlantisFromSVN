include ../Makefile.inc
WARN +=-Werror

OBJECTS = atManageConvert.o atFileConvert.o atEconConvert.o atBiolConvert.o
SOURCES = $(OBJECTS:.o=.c)

all: libatfileconvert.a

libatfileconvert.a: $(OBJECTS)
	ar cr libatfileconvert.a $(OBJECTS)
	ranlib libatfileconvert.a
	# get rid of the .o files.
	#rm -f *.o

clean:
	rm -f *.o *.a

