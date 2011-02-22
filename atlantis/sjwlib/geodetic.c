/*********************************************************************

    File:           geodetic.c

    Created:        Mon Aug 24 11:46:42 EST 1998

    Author:         Jason Waring
                    CSIRO Marine Research

    Purpose:        Computes the geodetic distance between two points
		    on a spheroid, or compute the lat/long given a point
		    and distance.

		    A number of fomulations are used including
		    Robbin's and Sadano's.

    $Id$

*********************************************************************/

#include <math.h>
#include <stdio.h>
#include "sjwlib.h"

#define EABS 1e-4	/* Absolute error */
#define EPROP 1e-9	/* Propotional error */

/** Inverse Robbins computation for distance, and azimuth on spheroid.
  *
  * Checked against example in "The Austalian Map Grid"
  * (National Mapping Council of Australia, Special
  * Publication 7), page 10, 18 Feb. 1986 - accurate to
  * +/- .001 metre, +/- .01 sec.
  *
  * @param x1 Longitude at point 1.
  * @param y1 Latitude at point 1.
  * @param z1 Height at point 1.
  * @param x2 Longitude at point 2.
  * @param y2 Latitude at point 2.
  * @param z2 Height at point 2.
  * @param a Semi-major axis of Earth.
  * @param ecs First eccentricity squared of Earth.
  * @return Distance.
  */
FPTYPE inv_robbins(FPTYPE x1, FPTYPE y1, FPTYPE z1,
		   FPTYPE x2, FPTYPE y2, FPTYPE z2,
	           FPTYPE a, FPTYPE ecs)
{
      FPTYPE eps=ecs/(1-ecs);
      FPTYPE sp1=sin(y1);
      FPTYPE sp2=sin(y2);
      FPTYPE f1=a/sqrt(1-ecs*sp1*sp1);
      FPTYPE f2=a/sqrt(1-ecs*sp2*sp2);
      FPTYPE cp1=cos(y1);
      FPTYPE cdl=cos(x2-x1);
      FPTYPE sdl=sin(x2-x1);
      FPTYPE t=((1-ecs)*sp2+ecs*sp1*f1/f2)/cos(y2);
      FPTYPE tau1=cp1*t-sp1*cdl;
      FPTYPE chi=sqrt(tau1*tau1+sdl*sdl);
      FPTYPE sig=asin(chi/sqrt(1+t*t));
      FPTYPE caz=tau1/chi;
      FPTYPE dum=cp1*caz;
      FPTYPE h2=dum*dum*eps;
      FPTYPE dum1=f1*sig;
      FPTYPE dums=dum1;
      FPTYPE sigp=sig*sig;
      FPTYPE dum3=-sigp*h2*(1-h2)*0.16666666666666667;
      FPTYPE dum2=dum1*dum3;
      dums=dums+dum2;
      if((fabs(dum2) > EABS) && (fabs(dum3) > EPROP)) {
	FPTYPE gh;
        sigp=sigp*sig;
        gh=sp1*dum*eps;
        dum3=sigp*gh*(1-2*h2)*0.125;
        dum2=dum1*dum3;
        dums=dums+dum2;
        if((fabs(dum2) > EABS) && (fabs(dum3) > EPROP)) {
	  FPTYPE g2;
          sigp=sigp*sig;
          g2=sp1*sp1*eps;
          dum3=sigp*(h2*(4-7*h2)-3*g2*(1-7*h2))*8.3333333333333333e-3;
          dum2=dum1*dum3;
          dums=dums+dum2;
          if((fabs(dum2) > EABS) && (fabs(dum3) > EPROP)) {
            sigp=sigp*sig;
            dum3=-sigp*gh*2.0833333333333333e-2;
            dum2=dum1*dum3;
            dums=dums+dum2;
          }
        }
      }

      /* Correction for heights above sea level ..... */
      dums=dums*(1+(z1+z2)/(f1+f2));
      return sqrt(dums*dums+(z1-z2)*(z1-z2));
}

/** Calculates the latitude and longitude given a position and
  * geodetic distance and azimuth.
  * http://www.anzlic.orig.au/icsm/gdatm/chapter4.htm
  *
  * @param x1 Longitude at point 1.
  * @param y1 Latitude at point 1.
  * @param az1 Forward geodetic angle.
  * @param s Geodetic distance.
  * @param a Semi-major axis of Earth.
  * @param e2 First eccentricity squared of Earth.
  * @param x2 Pointer to computed longitude.
  * @param y2 Pointer to computed latitude.
  */
void sodanos(FPTYPE x1, FPTYPE y1, FPTYPE az1, FPTYPE s,
		 FPTYPE a, FPTYPE e2, FPTYPE *x2, FPTYPE *y2)
{
FPTYPE term1, term2, term3, term4, term5;
FPTYPE phi0, sinphi0, cosphi0, v, omega, sinbeta2, cosbeta2;
FPTYPE e4 = e2*e2;
FPTYPE e22 = e2/2;
FPTYPE e24 = e2/4;
FPTYPE f = (1.0 - sqrt(1.0-e2));
FPTYPE f2 = f*f;
FPTYPE b = a*(1-f);
FPTYPE beta1 = atan(tan(y1)*(1-f));
FPTYPE sinbeta1 = sin(beta1);
FPTYPE sin2beta1 = sinbeta1*sinbeta1;
FPTYPE cosbeta1 = cos(beta1);
FPTYPE saz = sin(az1);
FPTYPE caz = cos(az1);
FPTYPE cosbeta0=cosbeta1*saz;
FPTYPE g = cosbeta1*caz;
FPTYPE m1 = (1+e22*sin2beta1)*(1-cosbeta0*cosbeta0);
FPTYPE phis = s/b;
FPTYPE sinphis = sin(phis);
FPTYPE cosphis = cos(phis);
FPTYPE cos2phis = cosphis*cosphis;
FPTYPE a1 = (1+e22*sin2beta1)*(sin2beta1*cosphis+g*sinbeta1*sinphis);

   term1 = a1*(-e22*sinphis);
   term2 = m1*(-e24*phis + e24*sinphis*cosphis);
   term3 = a1*a1*((5*e4/8)*sinphis*cosphis);
   term4 = m1*m1*((11*e4/64)*phis - (13*e4/64)*sinphis*cosphis
	 - (e4/8)*phis*cos2phis + (5*e4/32)*sinphis*cos2phis*cosphis);
   term5 = a1*m1*((3*e4/8)*sinphis + (e4/4)*phis*cosphis
	 - (5*e4/8)*sinphis*cos2phis);
   phi0 = phis + term1 + term2 + term3 + term4 + term5;
   sinphi0 = sin(phi0);
   cosphi0 = cos(phi0);

/*   az2 = atan(cosbeta0/(g*cosphi0 - sinbeta1*sinphi0)); */
   v = atan((sinphi0*saz)/(cosbeta1*cosphi0-sinbeta1*sinphi0*caz));
   term1 = -f*phis;
   term2 = a1*((3*f2/2)*sinphis);
   term3 = m1*((3*f2/4)*phis - (3*f2/4)*sinphis*cosphis);
   omega = (term1 + term2 + term3)*cosbeta0 + v;

   sinbeta2 = sinbeta1*cosphi0 + g*sinphi0;
   term1 = cosbeta0;
   term2 = g*cosphi0 - sinbeta1*sinphi0;
   cosbeta2 = sqrt(term1*term1 + term2*term2);

   *x2 = x1 + omega;
   *y2 = atan((sinbeta2/cosbeta2)/(1-f));
}


/** Compute the geodetic distance using the Sodano's algorithm
  * http://www.anzlic.orig.au/icsm/gdatm/chapter4.htm
  *
  * @param x1 Longitude at point 1.
  * @param y1 Latitude at point 1.
  * @param x2 Longitude at point 2.
  * @param y2 Latitude at point 2.
  * @param a Semi-major axis of Earth.
  * @param e2 First eccentricity squared of Earth.
  */
FPTYPE inv_sodanos(FPTYPE x1, FPTYPE y1, FPTYPE x2, FPTYPE y2,
		 FPTYPE a, FPTYPE e2)
{
FPTYPE term1, term2, term3, term4, term5, term6;
FPTYPE sinphi, cosphi, tanphi, phi, c, m;
FPTYPE f = (1.0 - sqrt(1.0-e2));
FPTYPE f1 = f+f*f;
FPTYPE f2 = f*f/2;
FPTYPE f3 = f1/2;
FPTYPE f4 = f*f/8;
FPTYPE f5 = f*f/16;
FPTYPE beta1 = atan(tan(y1)*(1-f));
FPTYPE beta2 = atan(tan(y2)*(1-f));
FPTYPE sinbeta1 = sin(beta1);
FPTYPE sinbeta2 = sin(beta2);
FPTYPE cosbeta1 = cos(beta1);
FPTYPE cosbeta2 = cos(beta2);
FPTYPE omega = x2-x1;
FPTYPE sinomega = sin(omega);
FPTYPE cosomega = cos(omega);
FPTYPE b = a*(1-f);

   term1 = sinomega*cosbeta2;
   term2 = sinbeta2*cosbeta1 - sinbeta1*cosbeta2*cosomega;
   sinphi = sqrt(term1*term1 + term2*term2);
   phi = asin(sinphi);
   cosphi = cos(phi);
   tanphi = sinphi/cosphi;
   c = cosbeta1*cosbeta2*sinomega/sinphi;
   m = 1.0 - c*c;

   term1 = phi*(1+f1);
   term2 = sinbeta1*sinbeta2*(f1*sinphi - f2*phi*phi/sinphi);
   term3 = m*(-phi*f3 - f3*sinphi*cosphi + f2*phi*phi/tanphi);
   term4 = (sinbeta1*sinbeta2)*(sinbeta1*sinbeta2)*(-f2*sinphi*cosphi);
   term5 = m*m*(f5*phi + f5*sinphi*cosphi - f2*phi*phi/tanphi -
	   f4*sinphi*cosphi*cosphi*cosphi);
   term6 = sinbeta1*sinbeta2*m*(f2*phi*phi/sinphi + f2*sinphi*cosphi*cosphi);

   return b*(term1 + term2 + term3 + term4 + term5 + term6);
}

/** Compute the geodetic forward and reverse azimuths using the
  * Sodano's algorithm
  * http://www.anzlic.orig.au/icsm/gdatm/chapter4.htm
  *
  * @param x1 Longitude at point 1.
  * @param y1 Latitude at point 1.
  * @param x2 Longitude at point 2.
  * @param y2 Latitude at point 2.
  * @param a Semi-major axis of Earth.
  * @param e2 First eccentricity squared of Earth.
  */
FPTYPE inv_sodanos_angles(FPTYPE x1, FPTYPE y1, FPTYPE x2, FPTYPE y2,
		 FPTYPE a, FPTYPE e2, FPTYPE *raz)
{
FPTYPE term1, term2, term3;
FPTYPE sinphi, cosphi, tanphi, phi, c, m, v, sinv, cosv, az1, az2;
FPTYPE f = (1.0 - sqrt(1.0-e2));
FPTYPE f1 = f+f*f;
FPTYPE f2 = f*f/2;
FPTYPE beta1 = atan(tan(y1)*(1-f));
FPTYPE beta2 = atan(tan(y2)*(1-f));
FPTYPE sinbeta1 = sin(beta1);
FPTYPE sinbeta2 = sin(beta2);
FPTYPE cosbeta1 = cos(beta1);
FPTYPE cosbeta2 = cos(beta2);
FPTYPE omega = x2-x1;
FPTYPE sinomega = sin(omega);
FPTYPE cosomega = cos(omega);

   term1 = sinomega*cosbeta2;
   term2 = sinbeta2*cosbeta1 - sinbeta1*cosbeta2*cosomega;
   sinphi = sqrt(term1*term1 + term2*term2);
   phi = asin(sinphi);
   cosphi = cos(phi);
   tanphi = sinphi/cosphi;
   c = cosbeta1*cosbeta2*sinomega/sinphi;
   m = 1.0 - c*c;

   term1 = f1*phi;
   term2 = sinbeta1*sinbeta2*(-f2*sinphi - f*f*phi*phi/sinphi);
   term3 = m*((-5*f2/2)*phi + (f2/2)*sinphi*cosphi+f*f*phi*phi/tanphi);
   v = c*(term1 + term2 + term3) + omega;
   sinv = sin(v);
   cosv = cos(v);

   az1 = atan2((sinv*cosbeta2),(sinbeta2*cosbeta1 - cosv*sinbeta1*cosbeta2));
   az2 = atan2((sinv*cosbeta1),(sinbeta2*cosbeta1*cosv - sinbeta1*cosbeta2));

   if (raz != NULL)
      *raz = az2;

   return az1;
}



/** Compute the great circle based on spherical trigonometry.
  * Sourced from http://geodesy.auslig.gov.au/gopher/bbs/georef/distance.txt
  *
  * @param x1 Longitude at point 1.
  * @param y1 Latitude at point 1.
  * @param x2 Longitude at point 2.
  * @param y2 Latitude at point 2.
  * @return great circle distance on sphere.
  */
FPTYPE gc_distance(FPTYPE x1, FPTYPE y1, FPTYPE x2, FPTYPE y2)
{
   return 1852.0*60*(180.0/M_PI)
	*acos(sin(y1)*sin(y2)+cos(y1)*cos(y2)*cos(x2-x1));
}


/** Computes the auxillary latitude/longitudes given
  * equitorial latitude/longitudes and a false pole.
  *
  * @param elon Equitorial longitude (radians).
  * @param elat Equitorial latitude (radians).
  * @param plon Longitude of auxillary pole (radians).
  * @param plat Latitude of auxillary pole (radians).
  * @param alon Auxillary longitude (radians).
  * @param alat Auxillary latitude (radians).
  */
void fwd_spherical_rot(FPTYPE elon, FPTYPE elat, FPTYPE plon, FPTYPE plat,
		       FPTYPE *alon, FPTYPE *alat)
{
   FPTYPE dl = elon - plon;
   FPTYPE sinplat = sin(plat);
   FPTYPE cosplat = cos(plat);
   FPTYPE cosdl = cos(dl);
   *alon = 2*M_PI - atan2(sin(dl),(cosplat*tan(elat) - sinplat*cosdl));
   *alat = asin(sin(elat)*sinplat + cos(elat)*cosplat*cosdl);
}


/** Computes the equitorial latitude/longitudes given
  * auxilary latitude/longitudes and a false pole.
  *
  * @param alon Auxilary longitude (radians).
  * @param alat Auxilary latitude (radians).
  * @param plon Longitude of auxillary pole (radians).
  * @param plat Latitude of auxillary pole (radians).
  * @param elon Equitorial longitude (radians).
  * @param elat Equitorial latitude (radians).
  */
void inv_spherical_rot(FPTYPE alon, FPTYPE alat, FPTYPE plon, FPTYPE plat,
		       FPTYPE *elon, FPTYPE *elat)
{
   FPTYPE sinplat = sin(plat);
   FPTYPE cosplat = cos(plat);
   FPTYPE cosalon = cos(alon);
   alon = 2*M_PI - alon;
   *elat = asin(sinplat*sin(alat) + cosplat*cos(alat)*cosalon);
   *elon = atan2(sin(alon),(cosplat*tan(alat) - sinplat*cosalon)) + plon;
}

#if TEST
void main(int argc, char *argv[]) {
    FPTYPE x1 = 150*M_PI/180.0;
    FPTYPE y1 = -30*M_PI/180.0;
    FPTYPE x2 = 151*M_PI/180.0;
    FPTYPE y2 = -80*M_PI/180.0;
    FPTYPE a = 6378160.0;
    FPTYPE f = 1/298.25;
    FPTYPE e2 = 2*f - f*f;
    FPTYPE lat, lon;
    FPTYPE plat = 90*M_PI/180.0;
    FPTYPE plon = 0*M_PI/180.0;
    FPTYPE tlon, tlat;
    FPTYPE az2;

    FPTYPE rdist = inv_robbins(x1, y1, 0.0, x2, y2, 0.0, a, e2);
    FPTYPE sdist = inv_sodanos(x1, y1, x2, y2, a, e2);
    FPTYPE az1 = inv_sodanos_angles(x1, y1, x2, y2, a, e2, &az2);
    FPTYPE gcdist = gc_distance(x1, y1, x2, y2);

    printf("Robbins distance = %Le\n", rdist);
    printf("Sodanos distance = %Le\n", sdist);
    printf("Sodanos angles = %Le %Le\n", az1*180/M_PI, az2*180/M_PI);
    printf("Greate circle distance = %Le\n", gcdist);

    sodanos(x1, y1, 315*M_PI/180.0, 1000000.0, a, e2, &x2, &y2);
    printf("Sodanos computed position = %Le %Le\n", x2*180.0/M_PI, y2*180.0/M_PI);

#if 0
    for (lon=-160.0; lon<=160.0; lon+=20.0) {
       for (lat=-80.0; lat<=80.0; lat+=20.0) {
	  fwd_spherical_rot(lon*M_PI/180.0, lat*M_PI/180.0,
			    plon, plat, &tlon, &tlat);
	  printf("%Lg %Lg %Lg %Lg", lon, lat,
			tlon*180/M_PI, tlat*180/M_PI);
	  inv_spherical_rot(tlon, tlat, plon, plat, &tlon, &tlat);
	  printf(" %Lg %Lg\n", tlon*180/M_PI, tlat*180/M_PI);
       }
    }


    lon = 122.65;
    lat = -25.53;
	  fwd_spherical_rot(lon*M_PI/180.0, lat*M_PI/180.0,
			    plon, plat, &tlon, &tlat);
	  printf("%Lg %Lg %Lg %Lg", lon, lat,
			tlon*180/M_PI, tlat*180/M_PI);
	  inv_spherical_rot(tlon+1*M_PI/180, tlat+1*M_PI/180, plon, plat, &tlon, &tlat);
	  printf(" %Lg %Lg\n", tlon*180/M_PI, tlat*180/M_PI);
#endif

    exit(0);
}
#endif
