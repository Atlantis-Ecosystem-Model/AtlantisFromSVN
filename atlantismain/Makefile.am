include $(top_srcdir)/PreRules.am

bin_PROGRAMS   = atlantisCurrent
atlantisCurrentdir=$(includedir)/atlantismain
atlantisCurrent_SOURCES = atlantismain.c atlantisboxmodel.h
#atlantis_HEADERS = atlantisboxmodel.h

atlantisCurrent_LDADD   = -latlantisutil -latassess -latphysics -latecology -lateconomic -latmanage \
    -latphysics -latlink -latCLAMLink -latlantisutil  -lsjwlib  -latfileconvert \
    -lnetcdf  -lnanohttp -lcsoap -lproj -lm 

LIBDIRS = -L$(top_srcdir)/atassess -L$(top_srcdir)/atecology \
	-L$(top_srcdir)/ateconomic -L$(top_srcdir)/atlantisUtil -L$(top_srcdir)/atlantismain \
	-L$(top_srcdir)/atmanage -L$(top_srcdir)/atphysics -L$(top_srcdir)/atFileConvert \
	-L$(top_srcdir)/sjwlib  -L$(top_srcdir)/atlink -L$(top_srcdir)/atCLAMLink  -I.


atlantisCurrent_LDFLAGS = $(LIBDIRS) $(atlantis_DEPENDENCIES)


atlantisCurrent_DEPENDENCIES =  $(top_srcdir)/atassess/libatassess.a  $(top_srcdir)/atphysics/libatphysics.a \
     $(top_srcdir)/atecology/libatecology.a  $(top_srcdir)/ateconomic/libateconomic.a \
     $(top_srcdir)/atmanage/libatmanage.a   $(top_srcdir)/atFileConvert/libatfileconvert.a \
     $(top_srcdir)/atlantisUtil/libatlantisutil.a    $(top_srcdir)/sjwlib/libsjwlib.a  $(top_srcdir)/atCLAMLink/libatCLAMLink.a  

atlantisCurrent_INCLUDES = $(shell pkg-config --cflags libcsoap) \
	-I$(top_srcdir)/atassess/include -I$(top_srcdir)/atecology/include \
	-I$(top_srcdir)/ateconomic/include -I$(top_srcdir)/atlantisUtil/include -I$(top_srcdir)/atlantismain/include \
	-I$(top_srcdir)/atmanage/include -I$(top_srcdir)/atphysics/include -I$(top_srcdir)/atFileConvert/include \
	-I$(top_srcdir)/sjwlib/include -I$(top_srcdir)/atlink/include -I$(top_srcdir)/atCLAMLink/include  -I. -I$(top_srcdir)/atlantismain


library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
#library_includedir=$(includedir)/
library_include_HEADERS = include/atlantisboxmodel.h

pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = atlantis.pc

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror


