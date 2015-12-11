/**
 \file
 \brief C file for process subroutines dealing with land use
 \ingroup atEcology

 File:	atland.c
 Author:	Beth Fulton
 Created:	23/3/2015
 Purpose:	C file for process dealing with land use (derived from St Lucia model and Sabah netlogo) by Beth Fulton 2015
 Revisions:

 **/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "atindustry.h"

/*************************************************************************/
// Prototypes


/*************************************************************************//**/

void Industry_Processes(MSEBoxModel *bm, FILE *llogfp) {

    LandUse_Boxes(bm, llogfp);
    
    return;
}
