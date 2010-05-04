include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatfileconvert.a

libatfileconvert_adir=$(includedir)/atFileConvert

libatfileconvert_a_SOURCES = atManageConvert.c atFileConvert.c atEconConvert.c atBiolConvert.c atFileConvert.h
    
#libatfileconvert_a_HEADERS= atFileConvert.h

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror