
include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatecology.a

libatecology_adir=$(includedir)/atecology


h_sources = $(top_srcdir)/atecology/include/atecologyModule.h
	
c_sources = atbiolUtil.c atannualbiology.c atbiolmessage.c atbiology.c atbiolsetup.c \
	atbiophysics.c atcalibtools.c atecology.c atecologyts.c \
	atfluxbreakdown.c atmovement.c atprocess.c atq10.c attime.c \
	atvertprocesses.c atbiolParamIO.c atbiolIOCheck.c atbiolSpeciesParamIO.c \
	outputEcologyArrays.c atBuildTracer.c atGroupProcesses.c \
	atEcologyModule.c 
	
libatecology_a_SOURCES = $(c_sources) $(h_sources)
    
    
# atbiology.h atbiolParamIO.h atbiolsetup.h atbiolUtil.h atecology.h atecologylib.h \
#    atecologyModeul.h atlog.h atnamelist.h atNutrient.h attime.h
#libatecology_a_HEADERS= 


library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
#library_includedir=$(includedir)/
library_include_HEADERS = $(h_sources)

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror

