
include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatassess.a

libatassess_adir=$(includedir)/atassess

libatassess_a_SOURCES = atclassical.c atindices.c atsample.c atsurvey.c \
    atdatareading.c atmemory.c atsamplesetup.c \
    atwriting.c atattribute.c atdiet.c atnetwork.c atsolve.c  \
    atAssessModule.c atassessParamIO.c atAttributeIO.c\
    atAssessModule.h atsample.h atsamplesetup.h
   

# overide the -O2 flag
#CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror



