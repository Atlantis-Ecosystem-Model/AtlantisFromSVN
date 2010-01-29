include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatmanage.a

libatmanage_adir=$(includedir)/atmanage

libatmanage_a_SOURCES = atManageAnnual.c atmanage.c \
	atmanagesetup.c athmindx.c atmpats.c atmanageio.c atManageModule.c \
    atmanage.h atManageModule.h atmanageParamIO.h atmanagesetup.h atmpasetup.h \
    atmanageParamIO.c

# overide the -O2 flag
CFLAGS=
