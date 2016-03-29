include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatConvertAtlantis.a

libatConvertAtlantis_adir=$(includedir)/ConvertAtlantis

libatConvertAtlantis_a_SOURCES = atBioltoXML.c atCreateXML.c convertXML.h atHarvesttoXML.c atManagetoXML.c atImplementationtoXML.c atAssesstoXML.c \
atEconomicXML.c atRunXML.c atGroupsXML.c atFisheriesXML.c atReportCardXML.c atIndustrytoXML.c \
atIndustriesXML.c
      
#libatConvertAtlantis_a_HEADERS = convertXML.h 


# overide the -O2 flag
CFLAGS=
WARN += -Werror


