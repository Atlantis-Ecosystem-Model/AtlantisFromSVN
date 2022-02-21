include $(top_srcdir)/PreRules.am

bin_PROGRAMS   = atlantisCT
atlantisCTdir=$(includedir)/atlantismain
atlantisCT_SOURCES = atlantismain.c atlantisboxmodel.h

atlantisCT_LDADD = -latlantisutil -latassess -latphysics -latecology -lateconomic -latmanage -latharvest \
    -latimplementation -latphysics -latConvertAtlantis -latlantisutil  -lsjwlib -latSS3Link
# -latRlink

SVNWCPATH = -D'ATLANTIS_WCPATH="$(shell svn info  ../| grep URL | sed  's/URL: //g')"'
SVNWCDATE = -D'ATLANTIS_WCDATE="$(shell svn info  ../| grep "Last Changed Date:" | sed  's/Last Changed Date: //g')"'
#SVNDEV = -D'ATLANTIS_REVISION="$(shell svn info  ../| grep "Last Changed Rev:" | sed  's/Last Changed Rev: //g')"'

SVNDEV = -D'ATLANTIS_REVISION="$(shell svnversion -n .)"'

    
atlantismain.o:   .FORCE

.FORCE:

LIBDIRS = -L$(top_srcdir)/atassess -L$(top_srcdir)/atecology \
	-L$(top_srcdir)/ateconomic -L$(top_srcdir)/atlantisUtil -L$(top_srcdir)/atlantismain \
	-L$(top_srcdir)/atmanage -L$(top_srcdir)/atharvest -L$(top_srcdir)/atimplementation \
	-L$(top_srcdir)/atphysics -L$(top_srcdir)/ConvertAtlantis \
	-L$(top_srcdir)/sjwlib -L$(top_srcdir)/atSS3Link
# -L$(top_srcdir)/atRlink

atlantisCT_DEPENDENCIES =  $(top_srcdir)/atassess/libatassess.a  $(top_srcdir)/atphysics/libatphysics.a \
     $(top_srcdir)/atecology/libatecology.a $(top_srcdir)/ateconomic/libateconomic.a \
     $(top_srcdir)/atharvest/libatharvest.a $(top_srcdir)/atimplementation/libatimplementation.a \
     $(top_srcdir)/atmanage/libatmanage.a \
     $(top_srcdir)/ConvertAtlantis/libatConvertAtlantis.a \
     $(top_srcdir)/atlantisUtil/libatlantisutil.a $(top_srcdir)/sjwlib/libsjwlib.a $(top_srcdir)/atSS3Link/libatSS3Link.a
#$(top_srcdir)/atRlink/libatRlink.a
     
atlantisCT_LDFLAGS =  $(LIBDIRS) $(shell pkg-config --libs libxml-2.0)
     
atlantisCT_INCLUDES = 	-I$(top_srcdir)/atassess/include -I$(top_srcdir)/atecology/include \
	-I$(top_srcdir)/ateconomic/include -I$(top_srcdir)/atlantisUtil/include -I$(top_srcdir)/atlantismain/include \
	-I$(top_srcdir)/atharvest/include -I$(top_srcdir)/atimplementation/include \
	-I$(top_srcdir)/atmanage/include -I$(top_srcdir)/atphysics/include -I$(top_srcdir)/ConvertAtlantis/include \
	-I$(top_srcdir)/sjwlib/include -I$(top_srcdir)/atSS3Link/includee \
	-I. -I$(top_srcdir)/atlantismain
# -I$(top_srcdir)/atRlink/includ

if BROKER_LINK_ENABLED
LIBDIRS += -L$(top_srcdir)/atbrokerlink
atlantisCT_LDADD += -lbrokerlink -lzmq -lprotobuf-c
atlantisCT_INCLUDES += -I$(top_srcdir)/abrokerlink/include
atlantisCT_DEPENDENCIES +=  $(top_srcdir)/atbrokerlink/libbrokerlink.a
endif

if LINK_ENABLED
LIBDIRS += -L$(top_srcdir)/atbrokerlink
atlantisCT_LDADD += -latlink -lcsoap -lnanohttp
atlantisCT_INCLUDES += -I$(top_srcdir)/abrokerlink/include
atlantisCT_DEPENDENCIES +=  $(top_srcdir)/atbrokerlink/libbrokerlink.a
endif

if CLAM_LINK_ENABLED
LIBDIRS += -L$(top_srcdir)/atCLAMLink
atlantisCT_LDADD += -latCLAMLink
atlantisCT_INCLUDES += -I$(top_srcdir)/atCLAMLink/include
atlantisCT_DEPENDENCIES +=  $(top_srcdir)/atCLAMLink/libatCLAMLink.a
endif


#if SS3_LINK_ENABLED
#LIBDIRS += -L$(top_srcdir)/atSS3Link
#atlantisCT_LDADD += -latSS3Link
#atlantisCT_INCLUDES += -I$(top_srcdir)/atSS3Link/include
#atlantisCT_DEPENDENCIES +=  $(top_srcdir)/atSS3Link/libatSS3Link.a
#endif

R_HOME = $(shell R RHOME)

library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
library_include_HEADERS = include/atlantisboxmodel.h

pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = atlantisCT.pc



# overide the -O2 flag
CFLAGS= $(SVNWCPATH) $(SVNWCDATE) $(SVNDEV)

WARN += -Wno-unused-parameter
WARN += -Werror



