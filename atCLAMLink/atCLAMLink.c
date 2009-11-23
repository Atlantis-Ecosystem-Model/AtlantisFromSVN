/**************************************************************************//**
\file
\brief The code to interface with the CLAM model.
\ingroup atCLAMLink

    File:		atCLAMLink.c
	Created:	4/9/2008
	Author:		Bec Gorton,   CSIRO Marine Laboratories,  2009
	Purpose:	The code to link to the CLAM model.
    Note:

    Revisions:

*************/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>
#include <atlink.h>
#include "atCLAMLinkPrivate.h"
