include $(top_srcdir)/PreRules.am


h_sources = $(top_srcdir)/atphysics/include/atPhysics.h $(top_srcdir)/atphysics/include/atPhysicsModule.h 


c_sources = atbioirrig.c atbioturb.c atboundary.c atdecay.c atdeposition.c \
	atdiagIO.c atepiIO.c atfishstatIO.c atgas.c atgeomIO.c \
	athydromod.c atindex.c atparamIO.c atphysIO.c atphysics.c \
	atprofile.c atreadbm.c atsaturation.c atsedprops.c atsettle.c \
	atsourcesink.c atsummaryIO.c atsuspension.c attempsalt.c \
	attracerIO.c attransport.c atvdiff.c atvertgeom.c atvmix.c \
	athdiff.c atPhysicsModule.c
	
	
	
lib_LIBRARIES=libatphysics.a

libatphysics_adir=$(includedir)/atphysics

libatphysics_a_SOURCES = $(h_sources) $(c_sources)
    
library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
#libatphysics_a_HEADERS = atPhysics.h atPhysicsModule.h
library_include_HEADERS = $(h_sources)

# overide the -O2 flag
CFLAGS=


