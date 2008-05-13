BASEDIR = /media/disk/Atlantis/Atlantis_BEC/atlantis

INCLUDES = -I$(BASEDIR)/atassess/include -I$(BASEDIR)/atecology/include \
	-I$(BASEDIR)/ateconomic/include -I$(BASEDIR)/atlantisUtil/include -I$(BASEDIR)/atlantismain/include \
	-I$(BASEDIR)/atmanage/include -I$(BASEDIR)/atphysics/include -I$(BASEDIR)/atFileConvert/include\
	-I$(BASEDIR)/sjwlib/include -I$(NETCDF_BASEDIR)/netcdf/include -I. -I$(BASEDIR)/atlantismain

LIBDIRS = -L$(BASEDIR)/atassess -L$(BASEDIR)/atecology \
	-L$(BASEDIR)/ateconomic -L$(BASEDIR)/atlantisUtil -L$(BASEDIR)/atlantismain \
	-L$(BASEDIR)/atmanage -L$(BASEDIR)/atphysics -L$(BASEDIR)/atFileConvert\
	-L$(BASEDIR)/sjwlib -I. -L$(BASEDIR)/unix -L$(NETCDF_BASEDIR)/netcdf/lib

LIBS =
#LIBS += 

#OPT =
OPT += -O3 -pipe

DGB =
DBG += -g

WARN =
#WARN += -Wnon-virtual-dtor
#WARN += -fstrict-prototype
WARN += -Wall
WARN += -Wno-pointer-arith
#WARN += -Wreorder
#WARN += -Woverloaded-virtual

INCLUDE = $(INCLUDES)

CFLAGS =  $(DEFINES) $(INCLUDE) $(DBG) $(OPT) $(EF) $(PG) $(WARN)

LDFLAGS = $(LIBDIRS) $(EF) $(LIBS) 


%.o:    %.cxx %.h
	$(XC) -c $< $(XFLAGS) 

