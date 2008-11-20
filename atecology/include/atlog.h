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

/* General useage subroutine prototypes */
double lognorm_distrib(double mu, double sigma, double x_b);
double logx_result(double mu, double sigma);
double MichMent(double x, double m);
