
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>
#include <unistd.h>

//  mean is mean of normal dsn and sigg is std devn
//
//  Calls :   ran1  (which is in cplib library)
//  Called by:
//  Created: translated from Gavin's Fortran by Sally 10/10/2007
//
// ******************************************************************************

double xnorm(double mean, double sigg, int *iiseed)
{
	double z1,z2,xn;

// ignore zero calls
	if (sigg==0.0) return 0.0;

	z1 = ran3(iiseed);
	z2 = ran3(iiseed);

	xn = sin(6.283185*z1) * sqrt(-2.0*log(z2)) * sigg + mean;

	return xn;

}


//******************************************************************************
//
//  Name: GenMnomial
//  Description: generate from a multinomial
//  Parameters :
//       prop  is the expected proportions (dimension (1,ndim))
//       ndim  is the dimension of vectors of proportions  (Gavin uses fixed value of 2000)
//       tc    is given sample size
//       c     is the generated multinomial sample (dimension (1,ndim))
//       iseed is random number seed
//       withrep = true (1) if sample without replacement else false (0)
//
//  Calls :
//  Called by:
//  Created:  translated from Gavin's Fortran by Sally 13/11/07
//
// ******************************************************************************
void GenMnomial(double *prop, int ndim, int tc, double *c, int *iseed, int withrep)
{
	int i,j,icount,np,a,a1;
	double tot,ntot;
	int *dum = Util_Alloc_Init_1D_Int(15000, 0);

 	// check if some catches were made
	if (tc==0) return;

	Util_Init_1D_Double(c, ndim, 0.0);

	// first total the probabilities and then normalise
	tot = 0.0;
	for (i=0;i<ndim;i++)
		tot = tot + prop[i];

	for (i=0;i<ndim;i++)
		prop[i] = prop[i]/tot;

	// check whether this is stochastic
	// don't put this code because not used ?

	// adjust to handle 'without-replacement sampling'
	ntot = 10000.0;
	if (withrep && tot <14000) ntot = tot;

	// do special set up for index matrix
	np = 0;
	for (i=0;i<ndim;i++)
	{
		icount = (int) (prop[i]*ntot+0.5);
		if (icount>0)
		{
			for (j=0;j<icount;j++)
				dum[np+j] = i;
			np = np + icount;
		}
	}

	// do actual generation
	for (i=0;i<tc;i++)
	{
		do
		{
			a1 = (int) (ran3(iseed)*np+1);
			a = dum[a1];
		} while (a<=0 && withrep);
		if (a>0) c[a] = c[a] + 1;   // add if (a>0) -  a can be 0 if proportion=0 8.Apr.08
		if (withrep) dum[a1] = -1;
	}

	free(dum);
}
