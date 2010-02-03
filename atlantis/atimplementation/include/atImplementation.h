/**
 *  \ingroup atImplementationLib
 * 	\file atImplementation.h
 *	\brief Definitions of variables and functions that are private to the implementation library.
 *
 *
 */
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atTracer.h>
#include <atlantisutil.h>
#include "atImplementationLib.h"


/* Variables that are private to the implementation library */
FPTYPE ****TACchange;


int readModelManageImplParameters(MSEBoxModel *bm, char *filename) ;
