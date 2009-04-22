include ../Makefile.inc
#WARN +=-Werror
OBJECTS = atannualmanage.o atfisheriests.o atharvest.o atmanage.o \
	atmanagesetup.o athmindx.o atmpats.o atmanageio.o atmanageParamIO.o \
	atmanageIOCheck.o outputManageArrays.o atManageModule.o



SOURCES = $(OBJECTS:.o=.c)

all: libatmanage.a

libatmanage.a: $(OBJECTS)
	ar cr libatmanage.a $(OBJECTS)
	ranlib libatmanage.a
	# get rid of the .o files.
	#rm -f *.o

clean:
	rm -f *.o *.a
