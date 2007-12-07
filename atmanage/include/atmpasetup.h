/*
 *   atmpasetup.h is a header file for MPA parameter array read in information
 *   for the  ecological module in Atlantis
 *
 *   Author: Beth Fulton
 *   CSIRO Marine Laboratories
 *   2006
 *
 *   Revisions: 13/7/2006 Created from the atmanagesetup.h file
 *
 */

/*******************************************************************
Defining keys to arrays for MPA parameters. 
These are exactly the same as the names used in the parameter file.
*/

char *MPAmidwcCEP = "MPAmidwcCEP",
	*MPAjigCEP = "MPAjigCEP",
	*MPAmidwcFP = "MPAmidwcFP",
	*MPAdredgeBFS = "MPAdredgeBFS",
	*MPAnetFD = "MPAnetFD",
	*MPAnetSH = "MPAnetSH",
	*MPAplineFVO = "MPAplineFVO",
	*MPApseineFVO = "MPApseineFVO",
	*MPApseineFP = "MPApseineFP",
	*MPAtrapBMS = "MPAtrapBMS",
	*MPAtrapFD = "MPAtrapFD",
	*MPAdtrawlBMS = "MPAdtrawlBMS",
	*MPAdtrawlCEP = "MPAdtrawlCEP",
	*MPAdtrawlFD = "MPAdtrawlFD",
	*MPAdtrawlFDB = "MPAdtrawlFDB",
	*MPAdtrawlFDO = "MPAdtrawlFDO",
	*MPAmidwcFD = "MPAmidwcFD",
	*MPAdseineFDB = "MPAdseineFDB",
	*MPAdlineFD = "MPAdlineFD",
	*MPAdlineFVS = "MPAdlineFVS",
	*MPAdlineSH = "MPAdlineSH",
	*MPAdiveBG = "MPAdiveBG",
	*MPApseineFVS = "MPApseineFVS",
	*MPAcullPIN = "MPAcullPIN",
	*MPAREC = "MPAREC",
	*MPAptrawlPWN = "MPAptrawlPWN",
	*MPAdtrawlFBP = "MPAdtrawlFBP",
	*MPAmidwcZL = "MPAmidwcZL",
	*MPAtrapFDE = "MPAtrapFDE",
	*MPAdlineFDE = "MPAdlineFDE",
	*MPAnetFDE = "MPAnetFDE",
	*MPAmidwcPWN = "MPAmidwcPWN",
	*MPAmowMA = "MPAmowMA",
	*MPAendangeredmidwcCEP = "MPAendangeredmidwcCEP",
	*MPAendangeredjigCEP = "MPAendangeredjigCEP",
	*MPAendangeredmidwcFP = "MPAendangeredmidwcFP",
	*MPAendangereddredgeBFS = "MPAendangereddredgeBFS",
	*MPAendangerednetFD = "MPAendangerednetFD",
	*MPAendangerednetSH = "MPAendangerednetSH",
	*MPAendangeredplineFVO = "MPAendangeredplineFVO",
	*MPAendangeredpseineFVO = "MPAendangeredpseineFVO",
	*MPAendangeredpseineFP = "MPAendangeredpseineFP",
	*MPAendangeredtrapBMS = "MPAendangeredtrapBMS",
	*MPAendangeredtrapFD = "MPAendangeredtrapFD",
	*MPAendangereddtrawlBMS = "MPAendangereddtrawlBMS",
	*MPAendangereddtrawlCEP = "MPAendangereddtrawlCEP",
	*MPAendangereddtrawlFD = "MPAendangereddtrawlFD",
	*MPAendangereddtrawlFDB = "MPAendangereddtrawlFDB",
	*MPAendangereddtrawlFDO = "MPAendangereddtrawlFDO",
	*MPAendangeredmidwcFD = "MPAendangeredmidwcFD",
	*MPAendangereddseineFDB = "MPAendangereddseineFDB",
	*MPAendangereddlineFD = "MPAendangereddlineFD",
	*MPAendangereddlineFVS = "MPAendangereddlineFVS",
	*MPAendangereddlineSH = "MPAendangereddlineSH",
	*MPAendangereddiveBG = "MPAendangereddiveBG",
	*MPAendangeredpseineFVS = "MPAendangeredpseineFVS",
	*MPAendangeredcullPIN = "MPAendangeredcullPIN",
	*MPAendangeredREC = "MPAendangeredREC",
	*MPAendangeredptrawlPWN = "MPAendangeredptrawlPWN",
	*MPAendangereddtrawlFBP = "MPAendangereddtrawlFBP",
	*MPAendangeredmidwcZL = "MPAendangeredmidwcZL",
	*MPAendangeredtrapFDE = "MPAendangeredtrapFDE",
	*MPAendangereddlineFDE = "MPAendangereddlineFDE",
	*MPAendangerednetFDE = "MPAendangerednetFDE",
	*MPAendangeredmidwcPWN = "MPAendangeredmidwcPWN",
	*MPAendangeredmowMA = "MPAendangeredmowMA" ;

/* Initialisation arrays - for paramater readins then they are freed */

double  *MPAmidwcCEPi = 0, *MPAjigCEPi = 0, *MPAmidwcFPi = 0, *MPAdredgeBFSi = 0, *MPAnetFDi = 0, *MPAnetSHi = 0,
	*MPAplineFVOi = 0, *MPApseineFVOi = 0, *MPApseineFPi = 0, *MPAtrapBMSi = 0, *MPAtrapFDi = 0, *MPAdtrawlBMSi = 0,
	*MPAdtrawlCEPi = 0, *MPAdtrawlFDi = 0, *MPAdtrawlFDBi = 0, *MPAdtrawlFDOi = 0, *MPAmidwcFDi = 0, *MPAdseineFDBi = 0,
	*MPAdlineFDi = 0, *MPAdlineFVSi = 0, *MPAdlineSHi = 0, *MPAdiveBGi = 0, *MPApseineFVSi = 0, *MPAcullPINi = 0,
	*MPAptrawlPWNi = 0, *MPAdtrawlFBPi = 0, *MPAmidwcZLi = 0, *MPAtrapFDEi = 0, *MPAdlineFDEi = 0, *MPAnetFDEi = 0,
	*MPAmidwcpwni = 0, *MPARECi = 0, *MPAendangeredRECi = 0, *MPAendangeredmidwcPWNi = 0, *MPAmidwcPWNi = 0,
	*MPAendangeredmidwcCEPi = 0, *MPAendangeredjigCEPi = 0, *MPAendangeredmidwcFPi = 0, *MPAmowMAi = 0,
	*MPAendangereddredgeBFSi = 0, *MPAendangerednetFDi = 0, *MPAendangerednetSHi = 0, *MPAendangeredmowMAi = 0,
	*MPAendangeredplineFVOi = 0, *MPAendangeredpseineFVOi = 0, *MPAendangeredpseineFPi = 0, 
	*MPAendangeredtrapBMSi = 0, *MPAendangeredtrapFDi = 0, *MPAendangereddtrawlBMSi = 0,
	*MPAendangereddtrawlCEPi = 0, *MPAendangereddtrawlFDi = 0, *MPAendangereddtrawlFDBi = 0, 
	*MPAendangereddtrawlFDOi = 0, *MPAendangeredmidwcFDi = 0, *MPAendangereddseineFDBi = 0,
	*MPAendangereddlineFDi = 0, *MPAendangereddlineFVSi = 0, *MPAendangereddlineSHi = 0, 
	*MPAendangereddiveBGi = 0, *MPAendangeredpseineFVSi = 0, *MPAendangeredcullPINi = 0,
	*MPAendangeredptrawlPWNi = 0, *MPAendangereddtrawlFBPi = 0, *MPAendangeredmidwcZLi = 0, 
	*MPAendangeredtrapFDEi = 0, *MPAendangereddlineFDEi = 0, *MPAendangerednetFDEi = 0 ;

