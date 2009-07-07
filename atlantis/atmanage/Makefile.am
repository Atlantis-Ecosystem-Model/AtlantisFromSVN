include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatmanage.a

libatmanage_adir=$(includedir)/atmanage

libatmanage_a_SOURCES = atannualmanage.c atmanage.c \
	atmanagesetup.c athmindx.c atmpats.c atmanageio.c atmanageParamIO.c \
	atmanageIOCheck.c outputManageArrays.c atManageModule.c \
    atmanage.h atManageModule.h atmanageParamIO.h atmanagesetup.h atmpasetup.h

# overide the -O2 flag
CFLAGS=
