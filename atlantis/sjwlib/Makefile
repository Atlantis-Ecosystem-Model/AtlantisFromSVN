include ../Makefile.inc
#WARN +=-Werror

OBJECTS = cfft.o colourtable.o contour.o datafile.o decay.o dfcoords.o \
	dfeval.o diffusion.o drandom.o ellipt_coord.o geodetic.o \
	gridangle.o gridmetric.o gridmisc.o keyfile.o mapproj.o \
	memory.o netcdf.o pointsourcesink.o polar_coord.o polyline.o \
	ppbfetch.o ptrack.o quit.o rect_coord.o spline.o text_input.o \
	time.o timeseries.o txt_param.o warn.o waterprops.o \
	weight_fn.o xytoij.o

SOURCES = $(OBJECTS:.o=.c)

all: libsjwlib.a

libsjwlib.a: $(OBJECTS)
	ar cr libsjwlib.a $(OBJECTS)
	ranlib libsjwlib.a

clean:
	rm -f *.o *.a
