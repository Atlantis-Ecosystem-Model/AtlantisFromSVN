
BASEDIR = /home/bec/Atlantis/atlantis

INCLUDES = -I$(BASEDIR)/atlantisUtil/include/libcsoap-1.1 -I$(BASEDIR)/atlantisUtil/include/nanohttp-1.1 \
	-I$(BASEDIR)/atlantisUtil/include/libxml2 \
	 -I$(BASEDIR)/atassess/include -I$(BASEDIR)/atecology/include \
	-I$(BASEDIR)/ateconomic/include -I$(BASEDIR)/atlantisUtil/include -I$(BASEDIR)/atlantismain/include \
	-I$(BASEDIR)/atmanage/include -I$(BASEDIR)/atphysics/include -I$(BASEDIR)/atFileConvert/include \
	-I$(BASEDIR)/sjwlib/include  -I$(BASEDIR)/atlink/include -I. -I$(BASEDIR)/atlantismain \

LIBDIRS = -L$(BASEDIR)/atassess -L$(BASEDIR)/atecology \
	-L$(BASEDIR)/ateconomic -L$(BASEDIR)/atlantisUtil -L$(BASEDIR)/atlantismain \
	-L$(BASEDIR)/atmanage -L$(BASEDIR)/atphysics -L$(BASEDIR)/atFileConvert \
	-L$(BASEDIR)/sjwlib  -L$(BASEDIR)/atlink -L$(BASEDIR)/atlink/libs -I.


LIBS =
#LIBS += 

#OPT =
#OPT += -O3 -pipe
#OPT = -O1
#OPT+= -floop-optimize -fif-conversion -fif-conversion2 -ftree-ccp
#OPT+= -fdefer-pop
#OPT+= -fguess-branch-probability -fcprop-registers
#OPT+= -ftree-dce  -ftree-dce -ftree-dominator-opts -ftree-dse -ftree-ter -ftree-lrs
#OPT+= -ftree-sra -ftree-copyrename -ftree-fre -ftree-ch -funit-at-a-time
#OPT+= -fmerge-constants -fomit-frame-pointer -fstrength-reduce
#OPT+= -O1 -pipe #-ffloat-store
#OPT+= -frounding-math
#OPT += -fno-float-store
#OPT += -O1
#OPT += -fif-conversion
#OPT += -fif-conversion2
#OPT += -fguess-branch-probability
#OPT += -fcprop-registers
#OPT += -ftree-dce -ftree-ter -ftree-lrs
#OPT+= ffloat-store


OPT += -msse2 -mfpmath=sse

CC = gcc


DGB =
#DBG += -g

WARN =
#WARN += -Wnon-virtual-dtor
#WARN += -fstrict-prototype
WARN += -Wall
#WARN +=-Wuninitialized
#WARN +=-Wfatal-errors
#WARN +=-Werror
WARN += -Wno-pointer-arith
#WARN += -Wreorder
#WARN += -Woverloaded-virtual
WARN += -Wstrict-prototypes


INCLUDE = $(INCLUDES)

CFLAGS =  $(DEFINES) $(INCLUDE) $(DBG) $(OPT) $(EF) $(PG) $(WARN)

LDFLAGS = $(LIBDIRS) $(EF) $(LIBS) 

%.o:    %.cxx %.h
	$(XC) -c $< $(XFLAGS) 


