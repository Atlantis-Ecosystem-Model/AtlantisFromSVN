/**
 *   atlog.h is a header file for lognormal distributions in south east ecological models
 *   Author: Beth Fulton
 *   CSIRO Marine Laboratories,  2003
 *
 *   Revisions: 8/8/2004 Created mselog.h from the selog.h file.
 *
 *              21/9/2004 Created atlog.h from the mselog.h file.
 */
/***********************************************************************************/
#include <atlantisMem.h>
/* General useage subroutine prototypes */
FPTYPE lognorm_distrib(FPTYPE mu, FPTYPE sigma, FPTYPE x_b);
FPTYPE logx_result(FPTYPE mu, FPTYPE sigma);
FPTYPE MichMent(FPTYPE x, FPTYPE m);
