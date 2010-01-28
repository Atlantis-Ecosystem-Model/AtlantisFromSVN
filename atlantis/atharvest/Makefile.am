
include $(top_srcdir)/PreRules.am
lib_LIBRARIES=libatharvest.a

libatharvest_adir=$(includedir)/atharvest

libatharvest_a_SOURCES = atAnnualHarvest.c atHarvest.c atHarvestIndex.c atHarvestIO.c atFisheriesTS.c \
	atHarvest.h atHarvestLib.h atHarvestSetup.c atHarvestParamIO.c atDiscards.c atDiscards.h \
	atHarvestIO.c atHarvestIO.h atCatch.c atImposedCatch.c atImposedCatch.h
    
#libatharvest_a_HEADERS= atHarvest.h atHarvestLib.h 

# overide the -O2 flag
CFLAGS=
