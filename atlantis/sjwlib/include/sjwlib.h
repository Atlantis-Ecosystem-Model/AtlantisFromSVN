/*********************************************************************

    File:           sjwlib.h

    Created:        Mon May 24 14:49:22 EST 1993

    Author:         Stephen Walker
                    CSIRO Division of Oceanography

    Purpose:        Include file for general purpose library

    Revisions:      18/06/97 JRW
		    Added dumfile.h

    $Id$

*********************************************************************/

#ifndef	_SJWLIB_H
#define _SJWLIB_H

#define FPTYPE double

#define FPTYPEINPUT  double
/* For WIN32 */
#ifdef _WIN32
#ifndef M_PI
#define M_PI (3.14159265358979323846)
#endif
#include <float.h>
#include "win32.h"
#ifndef isnan
#define isnan _isnan
#endif
#endif


/* Useful defines */
#if !defined(PI)
#define PI (3.14159265358979323846)
#endif

#if !defined(M_PI)
#define M_PI (3.14159265358979323846)
#endif

#if !defined(max)
#define max(x,y) ((x)>(y) ? (x) : (y) )
#endif

#if !defined(min)
#define min(x,y) ((x)<(y) ? (x) : (y) )
#endif

/* Maximum length of an input line */
#define MAXLINELEN (4000)

/* Maximum length of a file name */
#define MAXFNAMELEN (200)

#include "sjwalloc.h"
#include "txt_param.h"
#include "polyline.h"
#include "colourtable.h"
#include "mapproj.h"
#include "datafile.h"
#include "pointsourcesink.h"
#include "ptrack.h"
#include "xytoij.h"
#include "gridlib.h"

/* Prototypes */

void	quit(char *format, ...);
void	warn(char *format, ...);
void (*keyprm_errfn)(char *format, ...);// = quit;
void	dspline(FPTYPE *x, FPTYPE *y, long n, int derivspec,
		FPTYPE start_deriv, FPTYPE end_deriv, FPTYPE *ydd);
void	dsplint(FPTYPE *xa, FPTYPE *ya, FPTYPE *ydd, long n, FPTYPE x,
		FPTYPE *y);
void	contour(FPTYPE **val, FPTYPE **x, FPTYPE **y, long nx, long ny,
	char *cval, FPTYPE badval);
void	cfft(FPTYPE data[], int ndata, int dirn);
void	flushline(FILE *fp);
int 	nextline(char *line, long n, FILE *fp);
int 	iscommentline(char *line);
int     parseline(char *line, char **str, int max);
void    set_keyprm_errfn(void (*fn)(char *format, ...));
void    set_keyprm_case(int c);
int     skipToKeyStart(FILE *fp, char *key);
int     skipToKeyEnd(FILE *fp, char *key);
int     readkeyprm_i(FILE *fp, char *key, int *p);
int     readkeyprm_d(FILE *fp, char *key, FPTYPE *p);
int	    readkeyprm_darray(FILE *fp, char *key, FPTYPE **p, int *size);
int 	readkeyprm_iarray(FILE *fp, char *key, int **p, int *size);
int     readkeyprm_s(FILE *fp, char *key, char *p);
int     keyfscanf(FILE *fp, char *key, char *format, ...);
int	    nc_dimid(int cdfid, const char* name);
int	    nc_varid(int cdfid, const char* name);
int     ncvarfind(int fid, int nvdims, int *vdims, char *attr, char *attval, int *list);
int     ncvarsize(int fid, int vid);
void    ncvarread(int fid, char *name, int size, long *start, long *count, void *buf);
int		sjw_ncopen(const char* name ,int mode);
FPTYPE  decay_forward(FPTYPE c,FPTYPE k,FPTYPE dt);
FPTYPE  decay_centered(FPTYPE c,FPTYPE k,FPTYPE dt);
FPTYPE  decay_backward(FPTYPE c,FPTYPE k,FPTYPE dt);
FPTYPE  decay_exact(FPTYPE c,FPTYPE k,FPTYPE dt);
void    diffusion1d(int n, FPTYPE *c, FPTYPE *xc,
		    FPTYPE *k, FPTYPE *xk, FPTYPE dt, FPTYPE a);
FPTYPE  w_tophat(FPTYPE x, FPTYPE scale);
FPTYPE  w_linear(FPTYPE x, FPTYPE scale);
FPTYPE  w_parabolic(FPTYPE x, FPTYPE scale);
FPTYPE  w_gaussian(FPTYPE x, FPTYPE scale);
FPTYPE  drandom(FPTYPE min, FPTYPE max);
float   ran3(int *init);
FPTYPE  tojul(int y, int mo, int d, int h, int mi, int s);
void    todat(FPTYPE j, int *y, int *mo, int *d, int *h, int *mi, int *s);
int     strtosecs(char *str, FPTYPE *sec);
int     time_sec_param(FILE *fp, char *key, FPTYPE *v);
char   *TimeToDate(FPTYPE t, char *u);
FPTYPE  DateToTime(char *d, char *u);
FPTYPE  DateToJulian(char *d);
void    ChangeTimeUnits(char *oepoch, char *nepoch, FPTYPE *times, int n);
FPTYPE water_vapourp(FPTYPE t);
FPTYPE ppbfetch(int useuv, FPTYPE dir, FPTYPE u, FPTYPE v, FPTYPE x, FPTYPE y);
FPTYPE inv_robbins(FPTYPE x1, FPTYPE y1, FPTYPE z1, FPTYPE x2, FPTYPE y2, FPTYPE z2,
              FPTYPE a, FPTYPE ecs);
FPTYPE inv_sodanos(FPTYPE x1, FPTYPE y1, FPTYPE x2, FPTYPE y2,
              FPTYPE a, FPTYPE ecs);
FPTYPE inv_sodanos_angles(FPTYPE x1, FPTYPE y1, FPTYPE x2, FPTYPE y2,
                 FPTYPE a, FPTYPE e2, FPTYPE *raz);
void sodanos(FPTYPE x1, FPTYPE y1, FPTYPE az1, FPTYPE s,
                 FPTYPE a, FPTYPE e2, FPTYPE *x2, FPTYPE *y2);
FPTYPE gc_distance(FPTYPE x1, FPTYPE y1, FPTYPE x2, FPTYPE y2);
void fwd_spherical_rot(FPTYPE elon, FPTYPE elat, FPTYPE plon, FPTYPE plat,
                       FPTYPE *alon, FPTYPE *alat);
void inv_spherical_rot(FPTYPE alon, FPTYPE alat, FPTYPE plon, FPTYPE plat,
                       FPTYPE *elon, FPTYPE *elat);

void trim(char *s);

/* External variables */

extern int keyprm_verbose;

#endif /* _SJWLIB_H */
