/*********************************************************************

    File:           gridlib.h
    
    Created:        Thu Aug 13 19:47:54 EST 1992
    
    Author:         Stephen Walker
                    CSIRO Division of Oceanography
    
    Purpose:        Include file for library of routines 
		    which calculate grid coordinates
    
    Revisions:      None

    $Id$

*********************************************************************/
    
void rect_coord(
    FPTYPE **x,
    FPTYPE **y,
    FPTYPE **h1,
    FPTYPE **h2,
    FPTYPE **a1,
    FPTYPE **a2,
    long nce1,
    long nce2,
    FPTYPE x00,
    FPTYPE y00,
    FPTYPE rotn,
    FPTYPE xinc,
    FPTYPE yinc
);
void polar_coord(
    FPTYPE **x,
    FPTYPE **y,
    FPTYPE **h1,
    FPTYPE **h2,
    FPTYPE **a1,
    FPTYPE **a2,
    long nce1,
    long nce2,
    FPTYPE x00,
    FPTYPE y00,
    FPTYPE rotn,
    FPTYPE arc,
    FPTYPE rmin
);
void ellipt_coord(
    FPTYPE **x,
    FPTYPE **y,
    FPTYPE **h1,
    FPTYPE **h2,
    FPTYPE **a1,
    FPTYPE **a2,
    long nce1,
    long nce2,
    FPTYPE x00,
    FPTYPE y00,
    FPTYPE rotn,
    FPTYPE ella,
    FPTYPE taumax,
    FPTYPE taumin,
    long nsimm
);
void gridmetric(
    FPTYPE **x,
    FPTYPE **y,
    long nce1,
    long nce2,
    FPTYPE **h1,
    FPTYPE **h2
);
void gridangle(
    FPTYPE **x,
    FPTYPE **y,
    long nce1,
    long nce2,
    FPTYPE **a1,
    FPTYPE **a2
);
void CentreToCorner(
    int nce1,
    int nce2,
    FPTYPE **cx,
    FPTYPE **cy,
    FPTYPE **gx,
    FPTYPE **gy
);

void geog_gridmetric(FPTYPE **x, FPTYPE **y, int nce1, int nce2,
                      FPTYPE **h1, FPTYPE **h2);
void geog_gridangle(FPTYPE **x, FPTYPE **y, int nce1, int nce2,
                      FPTYPE **a1, FPTYPE **a2);
