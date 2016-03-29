include $(top_srcdir)/PreRules.am

bin_PROGRAMS   = atlantis3
atlantis3dir=$(includedir)/atlantismain
atlantis3_SOURCES = atlantismain.c atlantisboxmodel.h

atlantis3_LDADD = -latlantisutil -latassess -latphysics -latecology -lateconomic -latmanage -latharvest \
    -latimplementation -latReportCard -latphysics -latConvertAtlantis -latlantisutil -lsjwlib -latSS3Link \
    -latindustry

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
	-L$(top_srcdir)/sjwlib -L$(top_srcdir)/atSS3Link -L$(top_srcdir)/atReportCard \
    -L$(top_srcdir)/atindustry
	
atlantis3_DEPENDENCIES =  $(top_srcdir)/atassess/libatassess.a  $(top_srcdir)/atphysics/libatphysics.a \
     $(top_srcdir)/atecology/libatecology.a  $(top_srcdir)/ateconomic/libateconomic.a \
     $(top_srcdir)/atharvest/libatharvest.a $(top_srcdir)/atimplementation/libatimplementation.a \
     $(top_srcdir)/atmanage/libatmanage.a  $(top_srcdir)/atindustry/libatindustry.a  \
     $(top_srcdir)/ConvertAtlantis/libatConvertAtlantis.a \
     $(top_srcdir)/atlantisUtil/libatlantisutil.a    $(top_srcdir)/sjwlib/libsjwlib.a  $(top_srcdir)/atSS3Link/libatSS3Link.a $(top_srcdir)/atReportCard/libatReportCard.a
     
     
atlantis3_LDFLAGS =  $(LIBDIRS) $(shell pkg-config --libs libxml-2.0)
     
atlantis3_INCLUDES = 	-I$(top_srcdir)/atassess/include -I$(top_srcdir)/atecology/include \
	-I$(top_srcdir)/ateconomic/include -I$(top_srcdir)/atlantisUtil/include -I$(top_srcdir)/atlantismain/include \
	-I$(top_srcdir)/atharvest/include -I$(top_srcdir)/atimplementation/include -I$(top_srcdir)/atindustry/include \
	-I$(top_srcdir)/atmanage/include -I$(top_srcdir)/atphysics/include -I$(top_srcdir)/ConvertAtlantis/include \
	-I$(top_srcdir)/sjwlib/include -I$(top_srcdir)/atSS3Link/include -I$(top_srcdir)/atReportCard/include \ 
	-I. -I$(top_srcdir)/atlantismain
	
if BROKER_LINK_ENABLED
LIBDIRS += -L$(top_srcdir)/atbrokerlink
atlantis3_LDADD += -lbrokerlink -lzmq -lprotobuf-c
atlantis3_INCLUDES += -I$(top_srcdir)/abrokerlink/include
atlantis3_DEPENDENCIES +=  $(top_srcdir)/atbrokerlink/libbrokerlink.a
endif

if LINK_ENABLED
LIBDIRS += -L$(top_srcdir)/atbrokerlink
atlantis3_LDADD += -latlink -lcsoap -lnanohttp
atlantis3_INCLUDES += -I$(top_srcdir)/abrokerlink/include
atlantis3_DEPENDENCIES +=  $(top_srcdir)/atbrokerlink/libbrokerlink.a
endif

if CLAM_LINK_ENABLED
LIBDIRS += -L$(top_srcdir)/atCLAMLink
atlantis3_LDADD += -latCLAMLink 
atlantis3_INCLUDES += -I$(top_srcdir)/atCLAMLink/include
atlantis3_DEPENDENCIES +=  $(top_srcdir)/atCLAMLink/libatCLAMLink.a
endif


#if SS3_LINK_ENABLED
#LIBDIRS += -L$(top_srcdir)/atSS3Link
#atlantis3_LDADD += -latSS3Link 
#atlantis3_INCLUDES += -I$(top_srcdir)/atSS3Link/include
#atlantis3_DEPENDENCIES +=  $(top_srcdir)/atSS3Link/libatSS3Link.a
#endif

library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
library_include_HEADERS = include/atlantisboxmodel.h

pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = atlantis3.pc



# overide the -O2 flag
CFLAGS= $(SVNWCPATH) $(SVNWCDATE) $(SVNDEV)

WARN += -Wno-unused-parameter
WARN += -Werror



