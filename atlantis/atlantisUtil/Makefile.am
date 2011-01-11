include $(top_srcdir)/PreRules.am

lib_LIBRARIES=libatlantisutil.a

libatlantisutil_adir=$(includedir)/atlantisUtil

libatlantisutil_a_SOURCES = atUtil.c atUtilArray.c atUtilUnix.c atUtilIO.c atUtilGroupIO.c atUtilXML.c atUtilFisheryIO.c \
atUtilFisheryXML.c 

# overide the -O2 flag
CFLAGS=

WARN += -Wno-unused-parameter
WARN += -Werror