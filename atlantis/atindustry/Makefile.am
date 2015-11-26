
include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libindustry.a

libindustry_adir=$(includedir)/atindustry

libindustry_a_SOURCES = atindustry.c atlanduse.c \
    atindustry.h atindustryLib.h
    
#libindustry_a_HEADERS= atindustry.h 

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror



