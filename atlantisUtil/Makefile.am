include $(top_srcdir)/PreRules.am


h_sources = $(top_srcdir)/atlantisUtil/include/atlantisutil.h $(top_srcdir)/atlantisUtil/include/regExUtil.h \
	$(top_srcdir)/atlantisUtil/include/hash.h 
c_sources = arrayUtil.c atFunctionGroupIO.c atIOUtil.c atlantisutil.c atPhysChemIO.c  atFileConvert.h hash.c unix.c atXMLUtil.c

lib_LIBRARIES=libatlantisutil.a

libatlantisutil_adir=$(includedir)/atlantisUtil

libatlantisutil_a_SOURCES = $(h_sources) $(c_sources)
    
#libatlantisutill_a_HEADERS= atFileConvert.h

library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
#library_includedir=$(includedir)/
library_include_HEADERS = $(h_sources)


# overide the -O2 flag
CFLAGS=
WARN += -Wno-unused-parameter
WARN += -Werror