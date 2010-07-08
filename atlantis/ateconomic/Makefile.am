
include $(top_srcdir)/PreRules.am
lib_LIBRARIES=libateconomic.a

libateconomic_adir=$(includedir)/ateconomic

libateconomic_a_SOURCES = ateconhelp.c  ateconindicator.c ateconomic.c ateconomicsetup.c \
    ateconresponse.c ateconts.c atquota.c ateconeffort.c \
    ateconio.c ateconParamIO.c ateconIOCheck.c outputEconomicArrays.c \
    atEconomicModule.c ateconomic.h atEconomicModule.h ateconomicsetup.h ateconParamIO.h \
    ateffortquota.c
    
#libeconomic_a_HEADERS= ateconomic.h atEconomicModule.h ateconomicsetup.h ateconParamIO.h

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror