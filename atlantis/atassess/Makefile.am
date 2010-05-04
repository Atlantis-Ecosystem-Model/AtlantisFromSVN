
include $(top_srcdir)/PreRules.am


h_sources = $(top_srcdir)/atassess/include/atAssessModule.h $(top_srcdir)/atassess/include/atsample.h \
	$(top_srcdir)/atassess/include/atsamplesetup.h
	
c_sources = atclassical.c atindices.c atsample.c atsurvey.c \
    atassessprmIO.c atdatareading.c atmemory.c atsamplesetup.c \
    atwriting.c atattribute.c atdiet.c atnetwork.c atsolve.c  \
    outputAssessArrays.c atAssessModule.c 
    
lib_LIBRARIES=libatassess.a

libatassess_adir=$(includedir)/atassess

libatassess_a_SOURCES = $(c_sources) $(h_sources)
library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
#library_includedir=$(includedir)/
library_include_HEADERS = $(h_sources)
   

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror
