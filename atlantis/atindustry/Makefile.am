
include $(top_srcdir)/PreRules.am
lib_LIBRARIES=libatindustry.a

libatindustry_adir=$(includedir)/atindustry

libatindustry_a_SOURCES = atindustry.c atlanduse.c atindust_setup.c atIndustryXMLParamIO.c\
    atindustry.h atindustryLib.h
    
#libatindustry_a_HEADERS= atindustry.h 

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror



