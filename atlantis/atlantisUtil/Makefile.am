include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatlantisutil.a

libatlantisutil_adir=$(includedir)/atlantisUtil

libatlantisutil_a_SOURCES = atlantisutil.c arrayUtil.c hash.c unix.c atIOUtil.c atFunctionGroupIO.c atXMLUtil.c atFisheryIO.c \
Util_Fishery_XML.c 
    
#libatlantisutill_a_HEADERS= atFileConvert.h atFisheryIO.h

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror