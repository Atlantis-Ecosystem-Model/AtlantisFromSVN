include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libsjwlib.a

libsjwlib_adir=$(includedir)/sjwlib

libsjwlib_a_SOURCES = cfft.c colourtable.c contour.c datafile.c decay.c dfcoords.c \
	dfeval.c diffusion.c drandom.c ellipt_coord.c geodetic.c \
	gridangle.c gridmetric.c gridmisc.c keyfile.c mapproj.c \
	memory.c netcdf.c pointsourcesink.c polar_coord.c polyline.c \
	ppbfetch.c ptrack.c quit.c rect_coord.c spline.c text_input.c \
	time.c timeseries.c txt_param.c warn.c waterprops.c \
	weight_fn.c xytoij.c atPhysics.h atPhysicsModule.h
    
#libsjwlib_a_HEADERS = atPhysics.h atPhysicsModule.h


# overide the -O2 flag
CFLAGS=
