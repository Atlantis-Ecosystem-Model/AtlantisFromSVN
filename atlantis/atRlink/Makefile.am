include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatRlink.a

libatRlink_adir=$(includedir)/atRlink

libatRlink_a_SOURCES = atRlink.c

h_sources = $(top_srcdir)/atRlink/include/atRlink.h

library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
library_include_HEADERS = $(h_sources)

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror
