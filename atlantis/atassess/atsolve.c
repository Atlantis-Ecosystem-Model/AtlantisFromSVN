/**
 \file
 \brief Routines to do LU decomposition and Simplex method.
 \ingroup atassess

 File:           atsolve.c

 Created:        8/8/2004

 Author:         Beth Fulton

 Purpose:        Routines to do LU decomposition and Simplex method.

 LU decomposition of a matrix makes its
 possible to solve simultaneous equations
 using X = A.inv(B). If A.X = B and A is square (nxn)
 and B is a column vector with n components, then
 X = A\B = Ainv(B) is the solution to the equation
 A.X = B computed by LU decomposition

 Simplex method = amoeba (= minimisation or model fitting tool)

 Arguments:

 Returns:        void

 Revisions:      8/8/2004 Created from southeast solve.c

 15/9/2004 Added Amoeba code and amotry

 20/9/2004 Added AmoebaL() so can have cut down Amoeba call.

 12-11-2010 Bec Gorton
 Commented out the LU functions. These have been replaced with some open source code in doolittle.c

 *********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"

/**
 * static function definitions
 */
static double Amotry(double **p, double *y, double *psum, int ndim, int funkflag, int ihi, int *nfunk, double fac, int nchrt, int YrMax, double prm_sp, int sp,
		FILE *ofp);


void AmoebaL(double **p, double *y, int ndim, double ftol, int itmax, int funkflag, int nchrt, int YrMax, double prm_sp, int sp, int *nfunk, int *ilow,
		FILE *ofp) {
	/* Not all calls to Amoeba will have the extra info needed by the Assessment model calls
	 so reflect this in the two step call */

	char *dummyname = "blank";

	Amoeba(0, sp, 1.0, dummyname, p, y, ndim, ftol, itmax, funkflag, nchrt, YrMax, prm_sp, nfunk, ilow, ofp);

	return;
}

void Amoeba(int assessing, int sp, double dayt, char* speciesname, double **p, double *y, int ndim, double ftol, int itmax, int funkflag, int nchrt, int YrMax,
		double prm_sp, int *nfunk, int *ilow, FILE *ofp)
/* Downhill Simplex (amoeba) routine from Numerical Recipes second edition pg 308 */
{
	/* Multidimensional minimisation  of the function funk(x) where x is an ndim
	 dimensional vector by the downhill simplex method of Neder and Mead 1965. The matrix
	 P[1..ndim+1][1..ndim] is input, the ndim+1 rows are ndim vectors defining the
	 vertices of the starting simplex. Also input is the ndim+1 vector Y, whose
	 components must be pre-initialised to the values of funk() evaluated at the ndim+1
	 vetrices of P; and ftol the fractional convergence tolerance to be achieved in the
	 function value. On output p and y will have been reset to ndim+1 new points all
	 within ftol of a minimum function value, and nfunk gives the number of function
	 evaluations taken.
	 */

	int i, j, ilo, ihi, inhi;
	//int mpts=ndim+1;
	int mpts = ndim;
	double ytry, ysave, sum, rtol;
	double *psum = alloc1d(ndim); /* Temporary storage */

	*nfunk = 0;

	sum = 0;
	for (j = 0; j < ndim; j++) {
		for (i = 0; i < mpts; i++) {
			sum += p[i][j];
			psum[j] = sum;
		}
	}

	for (;;) {
		/* First determine which point is highest (worst), next highest, and lowest (best)
		 by looping over the points in the simplex */
		ilo = 0;
		ihi = 1;
		ihi = y[0] > y[1] ? (inhi = 1, 0) : (inhi = 0, 1);
		for (i = 0; i < mpts; i++) {
			if (y[i] < y[ilo])
				ilo = i;
			if (y[i] > y[ihi]) {
				inhi = ihi;
				ihi = i;
			} else if (y[i] > y[inhi]) {
				if (i != ihi)
					inhi = i;
			}
		}
		rtol = 2.0 * fabs(y[ihi] - y[ilo]) / (fabs(y[ihi]) + fabs(y[ilo]));

		/* Compute the fractional range from the highest to lowest
		 and return if satisfactory */
		if (rtol < ftol)
			break;
		if (*nfunk >= itmax) {
			*ilow = ilo;
			if (assessing)
				fprintf(ofp, "Time: %e assessment of %s has failed to converge", dayt, speciesname);
			return;
		}

		/* Begin a new iteration */
		/* First extrapolate by a factor alpha through the face of the simplex
		 across from the high point (i.e. reflect the simplex from the high point) */
		ytry = Amotry(p, y, psum, ndim, funkflag, ihi, nfunk, -alpha, nchrt, YrMax, prm_sp, sp, ofp);
		if (ytry <= y[ilo]) {
			/* Gives a result better than the best point, so try an additional
			 extrapolation by a factor gamma */
			ytry = Amotry(p, y, psum, ndim, funkflag, ihi, nfunk, -gamma, nchrt, YrMax, prm_sp, sp, ofp);
		} else if (ytry >= y[inhi]) {
			/* The reflected point is worse then the second highest, so look for
			 an intermediate lower point (i.e. do a 1-dimensional contraction. */
			ysave = y[ihi];
			ytry = Amotry(p, y, psum, ndim, funkflag, ihi, nfunk, -beta, nchrt, YrMax, prm_sp, sp, ofp);
			if (ytry >= ysave) {
				/* Can't seem to get rid of that high point. Better contract
				 around the lowest (best) point */
				for (i = 0; i < mpts; i++) {
					if (i != ilo) {
						for (j = 0; j < ndim; j++) {
							psum[j] = 0.5 * (p[i][j] + p[ilo][j]);
							p[i][j] = psum[j];
						}
						y[i] = Funk(funkflag, sp, nchrt, ndim, YrMax, prm_sp, psum, ofp);
					}
				}
				/* Keep track of function evaluations */
				(*nfunk) += ndim;

				/* Recompute psum */
				for (j = 0; j < ndim; j++) {
					for (i = 0; i < mpts; i++) {
						sum += p[i][j];
						psum[j] = sum;
					}
				}
			}
		}

		/* Go back for the test of doneness and the next iteration */
	}

	*ilow = ilo;

	/* Free local array */
	free1d(psum);

	return;
}

/**
 * \brief Extrapolates by a factor fac through the face of the simplex across from the high point,
 * tries it, and replaces the high point if the new point is better
 */
double Amotry(double **p, double *y, double *psum, int ndim, int funkflag, int ihi, int *nfunk, double fac, int nchrt, int YrMax, double prm_sp, int sp,
		FILE *ofp)
{
	int j;
	double fac1, fac2, ytry;
	double *ptry = alloc1d(ndim); /* Temporary storage */

	fac1 = (1.0 - fac) / ndim;
	fac2 = fac1 - fac;
	for (j = 0; j < ndim; j++) {
		ptry[j] = psum[j] * fac1 - p[ihi][j] * fac2;
	}

	/* Evaluate the function at the trial point */
	ytry = Funk(funkflag, sp, nchrt, ndim, YrMax, prm_sp, ptry, ofp);

	(*nfunk)++;

	/* If its better than the highest, the replace the highest */
	if (ytry < y[ihi]) {
		y[ihi] = ytry;
		for (j = 0; j < ndim; j++) {
			psum[j] += ptry[j] - p[ihi][j];
			p[ihi][j] = ptry[j];
		}
	}

	/* Free local array */
	free1d(ptry);

	/* Return the answer */
	return ytry;

}

