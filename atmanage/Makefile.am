include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatmanage.a

libatmanage_adir=$(includedir)/atmanage

h_sources = $(top_srcdir)/atmanage/include/atManageModule.h

c_sources = atannualmanage.c atfisheriests.c atharvest.c atmanage.c \
	atmanagesetup.c athmindx.c atmpats.c atmanageio.c atmanageParamIO.c \
	atmanageIOCheck.c outputManageArrays.c atManageModule.c 

libatmanage_a_SOURCES = $(c_sources) $(h_sources)
    
    
#atharvest.h atmanage.h .h atmanageParamIO.h atmanagesetup.h atmpasetup.h


library_includedir=$(includedir)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)/$(PACKAGE_NAME)
#library_includedir=$(includedir)/
library_include_HEADERS = $(h_sources)

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror