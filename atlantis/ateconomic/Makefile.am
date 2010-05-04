
include $(top_srcdir)/PreRules.am
lib_LIBRARIES=libateconomic.a

libateconomic_adir=$(includedir)/ateconomic

c_sources = ateconhelp.c ateconindicator.c ateconomic.c ateconomicsetup.c \
    ateconresponse.c ateconts.c atquota.c ateconeffort.c \
    ateconio.c ateconParamIO.c ateconIOCheck.c outputEconomicArrays.c \
    atEconomicModule.c ateffortquota.c
    
h_sources = $(top_srcdir)/ateconomic/include/atEconomicModule.h

libateconomic_a_SOURCES = $(c_sources) $(h_sources)
    
#libeconomic_a_HEADERS= ateconomic.h atEconomicModule.h ateconomicsetup.h ateconParamIO.h

library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
#library_includedir=$(includedir)/
library_include_HEADERS = $(h_sources)

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror