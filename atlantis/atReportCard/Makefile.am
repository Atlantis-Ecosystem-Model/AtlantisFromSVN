include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatReportCard.a

c_sources = atReportCard.c atReportCardIO.c atReportSample.c atReportCardCDF.c atBaseline.c
h_sources  = $(top_srcdir)/atReportCard/include/atReportCard.h  

libatReportCard_adir=$(includedir)/atReportCard

libatReportCard_a_SOURCES = $(c_sources) $(h_sources)



library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
#library_includedir=$(includedir)/
library_include_HEADERS = $(h_sources)

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror