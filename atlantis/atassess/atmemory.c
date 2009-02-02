/**************************************************************************//**
 \file
 \brief Routines for allocation of 5 dimensional arrays of various types
 \ingroup atassess

 File:           atmemory.c

 Created:        8/8/2004

 Author:         Beth Fulton
 				 CSIRO Division of Marine Research

 Purpose:        Routines for allocation of 5
 				 dimensional arrays of various types

 Revisions:      8/8/2004 Created from southeast memory.c

				 02-02-2009 Bec Gorton
				 Added a checkMemory flag to check that an array is not NULL
				 before it is freed. This was added to help find arrays that
				 were being freed when they were NULL. Before the check was added
				 a rather useless quit message was being generated that a 2 d array
				 was being freed but it was NULL. Its better for the developer
				 to get a core dump so they can work out what array is NULL. For normal
				 users we do still want the nice quit message so the checks have been left in.

 **************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "sjwlib.h"
#include <string.h>

extern int checkMemory;
/** Allocate a 5d array. Note that the storage for the values
 * is one large piece of memory so that it can be read or written
 * easily. The h,i,j,k,l value is accessed by saying array[l][k][j][i][h].
 *
 * @param n1 size of first dimension of the array.
 * @param n2 size of second dimension of the array.
 * @param n3 size of third dimension of the array.
 * @param n4 size of fourth dimension of the array.
 * @param n5 size of fifth dimension of the array
 * @return a 5d array n1*n2*n3*n4*n5 double values.
 */
double *****
d_alloc5d(long int n1, long int n2, long int n3, long int n4, long int n5) {
	double *p;
	double **pp;
	double ***ppp;
	double ****pppp;
	double *****ppppp;
	size_t size;
	long i;

	/* first allocate main storage */
	size = n1 * n2 * n3 * n4 * n5 * sizeof(double);
	if ((p = (double *) malloc(size)) == NULL)
		quit("d_alloc5d: Not enough memory\n");
	for (i = 0; i < n1 * n2 * n3 * n4 * n5; i++)
		p[i] = 0.0;

	/* now allocate row pointers */
	size = n2 * n3 * n4 * n5 * sizeof(double *);
	if ((pp = (double **) malloc(size)) == NULL)
		quit("d_alloc5d: Can't allocate row pointers\n");
	/* point to the rows */
	for (i = 0; i < n2 * n3 * n4 * n5; i++)
		pp[i] = p + i * n1;

	/* now allocate the plane pointers */
	size = n3 * n4 * n5 * sizeof(double **);
	if ((ppp = (double ***) malloc(size)) == NULL)
		quit("d_alloc5d: Can't allocate plane pointers\n");
	/* point to the planes */
	for (i = 0; i < n3 * n4 * n5; i++)
		ppp[i] = pp + i * n2;

	/* now allocate the cube pointers */
	size = n4 * n5 * sizeof(double *);
	if ((pppp = (double ****) malloc(size)) == NULL)
		quit("d_alloc5d: Can't allocate cube pointers\n");
	/* point to the cubes */
	for (i = 0; i < n4 * n5; i++)
		pppp[i] = ppp + i * n3;

	/* now allocate the hypercube pointers */
	size = n5 * sizeof(double *);
	if ((ppppp = (double *****) malloc(size)) == NULL)
		quit("d_alloc5d: Can't allocate hypercube pointers\n");
	/* point to hypercubes */
	for (i = 0; i < n5; i++)
		ppppp[i] = pppp + i * n4;

	return (ppppp);
}

/** Deallocates the memory for a 5d array of doubles.
 * Was allocated using d_alloc5d.
 *
 * @param p pointer to aray of doubles.
 */
void d_free5d(double *****ppppp) {
	double ****pppp;
	double ***ppp;
	double **pp;
	double *p;

	if (checkMemory)
		if (ppppp == NULL)
			quit("free5d: attempt to free NULL pointer\n");
	/* extract pointer to main storage */
	p = ppppp[0][0][0][0];
	/* extract pointer to row pointer storage */
	pp = ppppp[0][0][0];
	/* extract pointer to plane pointer storage */
	ppp = ppppp[0][0];
	/* free cube pointer space */
	pppp = ppppp[0];
	/* free hypercube pointer space */
	free((void *) ppppp);

	/* free cube pointer space */
	if (checkMemory)
		if (pppp == NULL)
			quit("free5d: attempt to free NULL pointer\n");
	free((void *) pppp);

	/* free plane pointer space */
	if (checkMemory)
		if (ppp == NULL)
			quit("free5d: attempt to free NULL pointer\n");
	free((void *) ppp);

	/* free row storage */
	if (checkMemory)
		if (pp == NULL)
			quit("free5d: attempt to free NULL pointer\n");
	free((void *) pp);

	/* free main storage */
	if (checkMemory)
		if (p == NULL)
			quit("free5d: attempt to free NULL pointer\n");
	free((void *) p);

	return;
}

/** Allocate a 6d array. Note that the storage for the values
 * is one large piece of memory so that it can be read or written
 * easily. The h,i,j,k,l,m value is accessed by saying array[m][l][k][j][i][h].
 *
 * @param n1 size of first dimension of the array.
 * @param n2 size of second dimension of the array.
 * @param n3 size of third dimension of the array.
 * @param n4 size of fourth dimension of the array.
 * @param n5 size of fifth dimension of the array
 * @param n6 size of sixth dimension of the array
 * @return a 6d array n1*n2*n3*n4*n5*n6 double values.
 */
double ******
d_alloc6d(long int n1, long int n2, long int n3, long int n4, long int n5,
		long int n6) {
	double *p;
	double **pp;
	double ***ppp;
	double ****pppp;
	double *****ppppp;
	double ******pppppp;
	size_t size;
	long i;

	/* first allocate main storage */
	size = n1 * n2 * n3 * n4 * n5 * n6 * sizeof(double);
	if ((p = (double *) malloc(size)) == NULL)
		quit("d_alloc6d: Not enough memory\n");
	for (i = 0; i < n1 * n2 * n3 * n4 * n5 * n6; i++)
		p[i] = 0.0;

	/* now allocate row pointers */
	size = n2 * n3 * n4 * n5 * n6 * sizeof(double *);
	if ((pp = (double **) malloc(size)) == NULL)
		quit("d_alloc6d: Can't allocate row pointers\n");
	/* point to the rows */
	for (i = 0; i < n2 * n3 * n4 * n5 * n6; i++)
		pp[i] = p + i * n1;

	/* now allocate the plane pointers */
	size = n3 * n4 * n5 * n6 * sizeof(double **);
	if ((ppp = (double ***) malloc(size)) == NULL)
		quit("d_alloc6d: Can't allocate plane pointers\n");
	/* point to the planes */
	for (i = 0; i < n3 * n4 * n5 * n6; i++)
		ppp[i] = pp + i * n2;

	/* now allocate the cube pointers */
	size = n4 * n5 * n6 * sizeof(double ***);
	if ((pppp = (double ****) malloc(size)) == NULL)
		quit("d_alloc6d: Can't allocate cube pointers\n");
	/* point to the cubes */
	for (i = 0; i < n4 * n5 * n6; i++)
		pppp[i] = ppp + i * n3;

	/* now allocate the hypercube pointers */
	size = n5 * n6 * sizeof(double **);
	if ((ppppp = (double *****) malloc(size)) == NULL)
		quit("d_alloc6d: Can't allocate hypercube pointers\n");
	/* point to hypercubes */
	for (i = 0; i < n5 * n6; i++)
		ppppp[i] = pppp + i * n4;

	/* now allocate the hypercube pointers */
	size = n6 * sizeof(double *);
	if ((pppppp = (double ******) malloc(size)) == NULL)
		quit("d_alloc6d: Can't allocate higher hypercube pointers\n");
	/* point to hypercubes */
	for (i = 0; i < n6; i++)
		pppppp[i] = ppppp + i * n5;

	return (pppppp);
}

/** Deallocates the memory for a 6d array of doubles.
 * Was allocated using d_alloc6d.
 *
 * @param p pointer to aray of doubles.
 */
void d_free6d(double ******pppppp) {
	double *****ppppp;
	double ****pppp;
	double ***ppp;
	double **pp;
	double *p;

	if (pppppp == NULL)
		quit("free6d: attempt to free NULL pointer\n");
	/* extract pointer to main storage */
	p = pppppp[0][0][0][0][0];
	/* extract pointer to row pointer storage */
	pp = pppppp[0][0][0][0];
	/* extract pointer to plane pointer storage */
	ppp = pppppp[0][0][0];
	/* free cube pointer space */
	pppp = pppppp[0][0];
	/* free hypercube pointer space */
	ppppp = pppppp[0];
	/* free higher hypercube pointer space */
	free((void *) pppppp);

	/* free hypercube pointer space */
	if (ppppp == NULL)
		quit("free6d: attempt to free NULL pointer\n");
	free((void *) ppppp);

	/* free cube pointer space */
	if (pppp == NULL)
		quit("free6d: attempt to free NULL pointer\n");
	free((void *) pppp);

	/* free plane pointer space */
	if (ppp == NULL)
		quit("free6d: attempt to free NULL pointer\n");
	free((void *) ppp);

	/* free row storage */
	if (pp == NULL)
		quit("free6d: attempt to free NULL pointer\n");
	free((void *) pp);

	/* free main storage */
	if (p == NULL)
		quit("free6d: attempt to free NULL pointer\n");
	free((void *) p);

	return;
}

