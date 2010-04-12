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

 *********************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"

/**
 *  Given a matrix a[1..n][1..n], this routine replaces it by the LU decomposition
 of a rowise permutation of itself. a and n are input. a is output, arranged as
 [beta11 beta12  beta13  beta14
 alpha21 beta22  beta23  beta24
 alpha31 alpha32 beta33  beta34
 alpha41 alpha42 alpha43 beta44]
 (see page 46 of Numerical Recipes 2nd edition)

 indx[1..n] is an output vector that records the row permutation effected by the partial
 pivoting; d is output as +/-1 depending on whether the number of row interchanges was
 even or odd, respectively. This routine is used in combination with Lubacksub to solve
 linear equations or invert a matrix.
 */
void Ludecomp(FPTYPE **a, int n, int *indx, FPTYPE *d) {
	int i = 0, imax = 0, j = 0, k = 0;
	FPTYPE big = 0, dum = 0, sum = 0, temp = 0;

	/* Create local vectors */
	FPTYPE *vv = alloc1d(n); // vv stores the implicit scaling of each row

	*d = 1.0; // no row interchanges yet
	for (i = 0; i < n; i++) {
		big = 0.0;
		for (j = 0; j < n; j++)
			if ((temp = fabs(a[i][j])) > big)
				big = temp;
		if (big == 0.0)
			quit("Singular matrix in routine Ludecomp");
		// No nonzero largest element
		vv[i] = 1.0 / big; // save the scaling
	}
	for (j = 0; j < n; j++) { // this loops over columns of Crout's method
		for (i = 0; i < j; i++) {
			sum = a[i][j];
			for (k = 0; k < i - 1; k++)
				sum -= a[i][k] * a[k][j];
			a[i][j] = sum;
		}
		big = 0.0; // initialise for the search for largest pivot element
		for (i = j; i < n; i++) {
			sum = a[i][j];
			for (k = 0; k < j; k++)
				sum -= a[i][k] * a[k][j];
			a[i][j] = sum;
			if ((dum = vv[i] * fabs(sum)) >= big) {
				big = dum; // is the figure of merit for the pivot better than the best so far?
				imax = i;
			}
		}
		if (j != imax) { // do we need to interchange rows?
			for (k = 0; k < n; k++) { // yes, do so...
				dum = a[imax][k];
				a[imax][k] = a[j][k];
				a[j][k] = dum;
			}
			*d = -(*d); // ...and change the parity of d
			vv[imax] = vv[j]; // also interchange the scale factor
		}
		indx[j] = imax;
		if (a[j][j] == 0.0)
			a[j][j] = TINY; // if the pivot element is zero the matrix is singular (at least
		// to the precision of the algorithm. For some applications on singular
		// matrices, it is desirable to substitute TINY for zero
		if (j != n) { // now divide by the pivot element
			dum = 1.0 / (a[j][j]);
			for (i = j + 1; i < n; i++)
				a[i][j] *= dum;
		}
	}

	/* Free local vectors */
	free1d(vv);

	return;

}
/* Solves the set of n linear equations A.X = b. Here a[1..n][1..n] is input, not as the
 matrix A, but rather as its LU decomposition, determined by the routine Ludecomp.
 indx[1..n] is input as the permutation vector returned by Ludecomp. b[1..n] is input
 as the right-hand side vector and returns with the solution vector X. a, n and indx are
 not modified by this routine and can be left in place for successive calls with different
 right-hand side b. This routine takes into account the possibility that b will begin with
 many zero elements, so it is efficent for use in matrix inversion.
 */
void Lubacksub(FPTYPE **a, int n, int *indx, FPTYPE b[]) {
	int i = 0, ii = 0, ip = 0, j = 0;
	FPTYPE sum = 0;

	ii = 0;

	for (i = 0; i < n; i++) { // when ii is set to a positive value, it will become the
		ip = indx[i]; // indx of the first nonvanishing element of b
		sum = b[ip]; // now do the forward substitution
		b[ip] = b[i]; // also need to unscramble teh permutation as we go
		if (ii)
			for (j = ii - 1; j < i - 1; j++)
				sum -= a[i][j] * b[j];
		else if (sum)
			ii = i; // a nonzero element was encountered, so from now on
		b[i] = sum; // have to do the sums in the loop above
	}
	for (i = n - 1; i >= 0; i--) { // now do the backsubstitution
		sum = b[i];
		for (j = i + 1; j < n; j++)
			sum -= a[i][j] * b[j];
		b[i] = sum / a[i][i]; // store a component of the solution vector X
	}

	return;
}
void AmoebaL(FPTYPE **p, FPTYPE *y, int ndim, FPTYPE ftol, int itmax, int funkflag, int nchrt, int YrMax, FPTYPE prm_sp, int sp, int *nfunk, int *ilow,
		FILE *ofp) {
	/* Not all calls to Amoeba will have the extra info needed by the Assessment model calls
	 so reflect this in the two step call */

	char *dummyname = "blank";

	Amoeba(0, sp, 1.0, dummyname, p, y, ndim, ftol, itmax, funkflag, nchrt, YrMax, prm_sp, nfunk, ilow, ofp);

	return;
}

void Amoeba(int assessing, int sp, FPTYPE dayt, char* speciesname, FPTYPE **p, FPTYPE *y, int ndim, FPTYPE ftol, int itmax, int funkflag, int nchrt, int YrMax,
		FPTYPE prm_sp, int *nfunk, int *ilow, FILE *ofp)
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

	int i = 0, j = 0, ilo = 0, ihi = 0, inhi = 0;
	//int mpts=ndim+1;
	int mpts = ndim;
	FPTYPE ytry = 0, ysave = 0, sum = 0, rtol = 0;
	FPTYPE *psum = alloc1d(ndim); /* Temporary storage */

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
		ytry = amotry(p, y, psum, ndim, funkflag, ihi, nfunk, -alpha, nchrt, YrMax, prm_sp, sp, ofp);
		if (ytry <= y[ilo]) {
			/* Gives a result better than the best point, so try an additional
			 extrapolation by a factor gamma */
			ytry = amotry(p, y, psum, ndim, funkflag, ihi, nfunk, -gamma, nchrt, YrMax, prm_sp, sp, ofp);
		} else if (ytry >= y[inhi]) {
			/* The reflected point is worse then the second highest, so look for
			 an intermediate lower point (i.e. do a 1-dimensional contraction. */
			ysave = y[ihi];
			ytry = amotry(p, y, psum, ndim, funkflag, ihi, nfunk, -beta, nchrt, YrMax, prm_sp, sp, ofp);
			if (ytry >= ysave) {
				/* Can't seem to get rid of that high point. Better contract
				 around the lowest (best) point */
				for (i = 0; i < mpts; i++) {
					if (i != ilo) {
						for (j = 0; j < ndim; j++) {
							psum[j] = 0.5 * (p[i][j] + p[ilo][j]);
							p[i][j] = psum[j];
						}
						y[i] = funk(funkflag, sp, nchrt, ndim, YrMax, prm_sp, psum, ofp);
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

FPTYPE amotry(FPTYPE **p, FPTYPE *y, FPTYPE *psum, int ndim, int funkflag, int ihi, int *nfunk, FPTYPE fac, int nchrt, int YrMax, FPTYPE prm_sp, int sp,
		FILE *ofp)
/* Extrapolates by a factor fac through the face of the simplex across from the high point,
 tries it, and replaces the high point if the new point is better */
{
	int j = 0;
	FPTYPE fac1 = 0, fac2 = 0, ytry = 0;
	FPTYPE *ptry = alloc1d(ndim); /* Temporary storage */

	fac1 = (1.0 - fac) / ndim;
	fac2 = fac1 - fac;
	for (j = 0; j < ndim; j++) {
		ptry[j] = psum[j] * fac1 - p[ihi][j] * fac2;
	}

	/* Evaluate the function at the trial point */
	ytry = funk(funkflag, sp, nchrt, ndim, YrMax, prm_sp, ptry, ofp);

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

