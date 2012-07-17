AUTOMAKE_OPTIONS = foreign

  
SUBDIRS = ConvertAtlantis atassess atecology ateconomic atlantisUtil \
	 atharvest atmanage atlink atCLAMLink atimplementation atphysics sjwlib atlink 

if BROKER_LINK_ENABLED
SUBDIRS += atbrokerlink
endif	 
SUBDIRS += atlantismain

INCLUDES = $(shell pkg-config --cflags libcsoap) \
	-I$(top_srcdir)/atassess/include -I$(top_srcdir)/atecology/include \
	-I$(top_srcdir)/ateconomic/include -I$(top_srcdir)/atlantisUtil/include -I$(top_srcdir)/atlantismain/include \
	-I$(top_srcdir)/atharvest/include \
	-I$(top_srcdir)/atphysics/include -I$(top_srcdir)/atFileConvert/include \
	-I$(top_srcdir)/atbrokerlink/include  \
	-I$(top_srcdir)/sjwlib/include -I$(top_srcdir)/atlink/include  -I$(top_srcdir)/atCLAMLink/include  \
	-I. -I$(top_srcdir)/atlantismain


