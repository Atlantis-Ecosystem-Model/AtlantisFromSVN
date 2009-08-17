include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatlink.a

c_sources = atComms.c atlinkconversion.o atlinkexport.c atlinkimport.c 
h_sources  = $(top_srcdir)/atlink/include/atLinkModule.h

libatlink_adir=$(includedir)/atlink

libatlink_a_SOURCES = $(c_sources) $(h_sources)

#atComms.h atlink.h 
    
#libatlink_a_HEADERS= atComms.h atlink.h atLinkModule.h

library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
#library_includedir=$(includedir)/
library_include_HEADERS = $(h_sources)

# overide the -O2 flag
CFLAGS=

