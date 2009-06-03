
include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatassess.a

libatassess_adir=$(includedir)/atassess

h_sources = $(top_srcdir)/atassess/include/atAssessModule.h $(top_srcdir)/atassess/include/atsample.h $(top_srcdir)/atassess/include/atsamplesetup.h

c_sources = atclassical.c atindices.c atsample.c atsurvey.c \
    atassessprmIO.c atdatareading.c atmemory.c atsamplesetup.c \
    atwriting.c atattribute.c atdiet.c atnetwork.c atsolve.c  \
    outputAssessArrays.c atAssessModule.c

libatassess_a_SOURCES = $(h_sources) $(c_sources)
   
library_includedir=$(includedir)/$(GENERIC_LIBRARY_NAME)
library_include_HEADERS = $(h_sources)

# overide the -O2 flag
#CFLAGS=



