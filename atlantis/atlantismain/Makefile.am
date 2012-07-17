include $(top_srcdir)/PreRules.am

bin_PROGRAMS   = atlantisNew
atlantisNewdir=$(includedir)/atlantismain
atlantisNew_SOURCES = atlantismain.c atlantisboxmodel.h
#atlantis_HEADERS = atlantisboxmodel.h

atlantisNew_LDADD = -latlantisutil -latassess -latphysics -latecology -lateconomic -latmanage -latharvest\
    -latimplementation -latphysics -latCLAMLink -latlantisutil  -lsjwlib  -latConvertAtlantis\
    -lnetcdf -latlink  -lnanohttp -lcsoap -lproj -lm 

LIBDIRS = -L$(top_srcdir)/atassess -L$(top_srcdir)/atecology \
	-L$(top_srcdir)/ateconomic -L$(top_srcdir)/atlantisUtil -L$(top_srcdir)/atlantismain \
	-L$(top_srcdir)/atmanage -L$(top_srcdir)/atharvest -L$(top_srcdir)/atimplementation \
	-L$(top_srcdir)/atphysics -L$(top_srcdir)/atFileConvert -L$(top_srcdir)/ConvertAtlantis \
	-L$(top_srcdir)/sjwlib  -L$(top_srcdir)/atlink   -L$(top_srcdir)/atCLAMLink -I.

atlantisNew_LDFLAGS = $(LIBDIRS) $(atlantis_DEPENDENCIES)

atlantisNew_DEPENDENCIES =  $(top_srcdir)/atassess/libatassess.a  $(top_srcdir)/atphysics/libatphysics.a \
     $(top_srcdir)/atecology/libatecology.a  $(top_srcdir)/ateconomic/libateconomic.a \
     $(top_srcdir)/atharvest/libatharvest.a $(top_srcdir)/atimplementation/libatimplementation.a \
     $(top_srcdir)/atmanage/libatmanage.a   \
     $(top_srcdir)/ConvertAtlantis/libatConvertAtlantis.a \
     $(top_srcdir)/atlantisUtil/libatlantisutil.a    $(top_srcdir)/sjwlib/libsjwlib.a  \
     $(top_srcdir)/atCLAMLink/libatCLAMLink.a 

atlantisNew_INCLUDES = $(shell pkg-config --cflags libcsoap) \
	-I$(top_srcdir)/atassess/include -I$(top_srcdir)/atecology/include \
	-I$(top_srcdir)/ateconomic/include -I$(top_srcdir)/atlantisUtil/include -I$(top_srcdir)/atlantismain/include \
	-I$(top_srcdir)/atharvest/include -I$(top_srcdir)/atimplementation/include \
	-I$(top_srcdir)/atmanage/include -I$(top_srcdir)/atphysics/include -I$(top_srcdir)/ConvertAtlantis/include \
	-I$(top_srcdir)/sjwlib/include -I$(top_srcdir)/atlink/include  -I$(top_srcdir)/atCLAMLink/include \
	-I. -I$(top_srcdir)/atlantismain

if BROKER_LINK_ENABLED
LIBDIRS += -L$(top_srcdir)/atbrokerlink
atlantisNew_LDADD += -lbrokerlink  -lzmq -lprotobuf-c
atlantisNew_INCLUDES += -I$(top_srcdir)/abrokerlink/include
atlantisNew_DEPENDENCIES +=  $(top_srcdir)/atbrokerlink/libbrokerlink.a
endif

library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
library_include_HEADERS = include/atlantisboxmodel.h

pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = atlantisNew.pc

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror



