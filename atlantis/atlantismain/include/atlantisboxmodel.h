/*********************************************************************

    File:           atlantisboxmodel.h

    Created:        Tue Sep 21 12:31:01 EST 2004

    Author:         Beth Fulton
                    CSIRO Marine Research

    Purpose:        Include file for general purpose Box Model

    Revisions:      8/8/2004 mseboxm.h created from seboxm.h

					9/8/2004 All _ids moved here as defined constants

					12/8/2004 SP_prms array and other parameters arrays
					   for biological, fisheries and management moved here
					   from individual libraries.

					20/9/2004 Added assessment id numbers to definition section

					21/9/2004 Created msegenboxm.h from mseboxm.h. And renamed
						FSL, FSO, FSF, FST and FSG to generic names so apply to
						other models/generic case.
						FSL -> FDC
						FSO -> FDO
						FSF -> FDB
						FST -> FVO
						FSG -> SHB

                    25/9/2004 Added extra id constants for new groups

					1/10/2004 Moved all invertbrate structural equivalency parameters (XX_sc)
                        to core boxmodel (e.g. CEP_sc is now bm->CEP_sc) so assessment library
                        can access them too

					23/10/2004 Added midwcPWN and additional fisheries links

					19/1/2005 Added Microphytobenthos (MB)

					28/3/2005 Added bm->do_availflag so that can do checks for active
						groups if only want active groups advected (so rounding errors
						don't add up to non-negligible flows in backwaters)

					29/3/2005 Added DIN_id etc so can track "stock size" of DIN

					8/4/2005 Added Invert_Activities() to handle mortality, growth,
	 			        assimilation and waste equations in a general way

					9/4/2005 Added 	bm->INVERT_PREYeatenGlobal, bm->NutsProdGlobal,
						bm->NutsLostGlobal, bm->DetritusProdGlobal, bm->DetritusLostGlobal,
						bm->NutsProd, bm->NutsLost, bm->DetritusProd, bm->DetritusLost,
						created to simplify handling of handlgin of values spanning the
						it_count == 1 and subsequent iterations of the adaptive timestep.
						K_num_global_nonliving also added to facilitate loops through these
						vectors..

					10/4/2005 Added Primary_Production() to handle all primary production.
						Also added one_nut_lim to allow differentiation of those primary
						producers using one nutrient for limitation and those using
						multiple nutrients

					24/4/2005 Added constrain_wc

					13/7/2005 Added readkeyprm_darray_checked() and extended readValue()
						so that knows what data is expected so that can check on readin
						for obvious parameter errors

					19/7/2005 Added BDcat_id and MAcat_id and increased Not_fished_id from
						44 to 45 so BD now explicitly included in fished list.

					16/8/2005 Added stock_struct array, read-in type id numbers (no_checking,
						binary_check, proportion_check, probability_check, integer_check). Also
						added id numbers for some economics parameters

					24/9/2005 Added DebugFluxInfo and which_check and extra guild ids so can track
						specfic fluxes through time (helps in calibration with less fprintf
						statements

					25/9/2005 Added eflux and vflux to boxes data structure so can store flux values.
						Also added env_force time series (so can force recruitment with a TimeSeries
						file).

					22/12/2005 Added recruitRange params for re-written vertebrate aging


					17/04/2008 Bec Gorton
					Added a reference to atTracer.h.
					Also removed the move and migrate indices. These were used to
					refernence invertebrate arrays - they are no longer needed as the migration
					arrays have been resized to allow storage for all species regardless of if they
					migrate or not. A flag is now simply checked before the arrays are referenced.

					12/05/2008 Bec Gorton
					Added declarations of _isnan, _isfinite and isspace for linux.

					02-02-2009 Beth Fulton
					Added new home range code.

					02-02-2009 Bec Gorton
					Simplified the code to add new species parameters. Also increased the number of species params
					to allow for the home range parameters.

					07-04-2009 Bec Gorton
					Added the map projection parameter to the box model to handle the projection of the box model.
					This will allow us to calculate the number of day hours in a time step to accurately adjust the
					primary producer light limitation.

					The new lim_sun_hours has also be added. This is read in from the biology input file.

					20-07-2009 Bec Gorton
					Added support for the user to provide more than one temperature and salinity input file.

					24-07-2009 Bec Gorton
					Changed the point source scaling to store a value per point source instead of a single mult, period and start
					value for all sources. Will require changes to input files - documented on the wiki.

					10-11-2009 Bec Gorton
					Added the calcMLinearMort, calcMQuadMort and calcMPredMort arrays to store different mortality values.

                    24-11-2009 Bec Gorton
                    Added the atCLAMModule header file. Normally this would only be included in a win environment but for now it shall
                    be included regardless of the environment.
                    Also added an additional debugging option for the CLAM.

                    01-03-2010 Bec Gorton
                    Added variables to the MSEBoxModel structure to store information about larval dispersion.

                    19-04-2010 Bec Gorton
                    Increased the number of physical parameters that are sampled in the assessment module.

                    05-05-2010 Bec Gorton
                    Added the mFC_scale_id definition so we can store the scaling value that should be aplied to the mFC value due to the broken-stick
                    management strategy.
                    Also added the definitions for the new temperature correction algorithm.

                    07-05-2010 Bec Gorton
                    Added additional species params to store the indices of each group (allow for adult and juv values for age structured groups)
                    in the linear mortality scaling time series input file.
                    Also added the new tslinearMort TimeSeries structure to the MSWBoxModel structure to store the new time series data and the function definitions
                    readLinearMortalityTimeSeries to read in the time series data and Setup_Linear_Mortality_Indicies to link each group to the variables in the
                    read in time series file.

					12-07-2010 Bec Gorton
					Added code to read in a size change ts file.

					03-03-2011 Bec Gorton
					Added code to read in changes in mum and FSPB rates for vertebrates. Functionality documented on the Atlantis wiki at:
						https://wiki.csiro.au/confluence/display/Atlantis/2011/03/03/Changing+growth+rates+and+FSPB+over+time

					26-03-2011 Beth Fulton
					Added mStarve so have species specific starvation coefficients

					16-08-2011 Beth Fulton
					Added DependDiscardsTot so that discards dependent on catch could be represented without the
					full harvest model being used

					03-10-2011 Beth Fulton
					Added bulkTAC, OldCatchSum, TotOldCumCatch, TotOldCumDiscards, tac_resetperiod_id, tac_resetcount_id to deal with multi-year TAC

					14-05-2012 Beth Fulton
					Added stuff for Savina seagrass model - including totagepop so can get age structured overall output

					19-06-2012 Beth Fulton
					Made temp_coefftA a species specific parameter not a global

*********************************************************************/
//TODO: Change all defines to capitals or enums.
//TODO: dtype - chnage to enum.
//TODO: Split box model into more structs - one struct per data type.



#ifndef WIN32
	int _isnan( double v );
	int _finite( double v );
#endif


#define ROUNDGUARD 0.00000000000001

#define TRUE		1
#define FALSE		0
#define INT_NAN -123456
#define DOUBLE_NAN -123456.00


/** This allows for setting at compilation */
#ifndef SMALL_LOG_FILE_SIZE
	#define MAX_LOG_FILE_SIZE 1.024e9
#else
	#define MAX_LOG_FILE_SIZE 1.024e5
#endif


/* Note if you add an additional species parameter make sure you
 * add the line in the conversion code (in ecol_convertSetup()) to
 * tag the parameters.
 */
#define numSpeciesParams 104
#define numEcologyParams 25
#define numEcologyStockParams 4


/* Type of floating point values for tracers, epi variables */
#define FPTYPE  double
#ifndef NAN
#define NAN		-123456
#endif
#define TRUE		1
#define FALSE		0
/**
 * The possible model projections - used to calculate the proportaion of a timesteps day light.
 */
typedef enum
{
	ALBERS
}PROJECTION;


#include <atLinkModule.h>
#include <atAssessModule.h>
#include <atPhysicsModule.h>
#include <atManageModule.h>
#include <atecologyModule.h>
#include <atEconomicModule.h>

/* Useful macros */
#if !defined(min)
#define min(x,y)  ( (x) <= (y) ? (x) : (y) )
#endif

#if !defined(min)
#define max(x,y)  ( (x) >= (y) ? (x) : (y) )
#endif

/* Miscellaneous defines */
#define BMSLEN    (512)     /* Max string lengths */
#define WATER     "water"   /* Name of water variable */

#if !defined(MAXDOUBLE)
#define MAXDOUBLE (1.7976931348623158e+308)
#endif

#if !defined(MINDOUBLE)
#define MINDOUBLE (2.2250738585072014e-308)
#endif

#if !defined(MAXFLOAT)
#define MAXFLOAT (3.402823466e+38)
#endif

#if !defined(MINFLOAT)
#define MINFLOAT (1.175494351e-38)
#endif

#if !defined(MAXINT)
#define MAXINT (2147483647)
#endif

#define no_quota 1000000000000.0
#define small_num 0.0000000000000001
#define buffer_rounding 0.000001
#define mg_2_tonne 0.00000002    /* mg C converted to wet weight in tonnes == 20 / 1000000000 */
#define mg_2_kg 0.00002 		 /* mg C converted to wet weight in kg == 20 / 1000000 */
#define mg_2_g 0.02 			 /* mg C converted to wet weight in kg == 20 / 1000 */
#define t_2_mg 50000000.0		 /* mg C converted to wet weight in tonnes == 1000000000 / 20 */
#define kg_2_mg 50000.0			 /* mg C converted to wet weight in kg == 1000000 / 20 */
#define g_2_mg 50.0				 /* mg C converted to wet weight in kg == 1000 / 20 */

#define s_2_yr 31536000			 /* seconds in a year */
#define per_m2_from_per_km2 0.000001
#define per_km2_from_per_m2 1000000

//TODO change to enum model_type (WATER_COLUMN, SEDIMENT, EPI_BENTHIC}
#define wcModel 1
#define sedModel 2
#define epiModel 3

#define one_dt 0
#define two_dt 1
#define other_dt 2

/* read-in param type */
enum checkTypes {no_checking, binary_check, proportion_check,probability_check, integer_check};

/*#define no_checking 0
#define binary_check 1
#define proportion_check 2
#define probability_check 3
#define integer_check 4
*/

/* Linux specific prototypes
int _isnan(double);
*/

/* Linux specific prototypes
int _isnan(double);
*/

/*********************************************************************

  DEFINITION OF ID NUMBERS

 * This sets the id numbers use to refer to the vertebrates,
 * invertebrate prey, migrating invertebrates and harvested
 * invertebrates
 *

 * For vertebrate arrays
	group	guild id	catch id   pred id (juv/ad)   char id
	FPL			0			0	       21/22            -
	FPO			1       	1          23/24	        -
	FPS			2       	2          25/26	        -
	FVD			3       	3          27/28 		    -
	FVV			4       	4          29/30			-
	FVS			5       	5          31/32			-
	FVB         6           6          33/34            -
	FVT			7			7          35/36			-
	FVO			8           8          37/38			-
	FMM			9           9          39/40			-
	FMN			10          10         41/42			-
	FBP         11          11         43/44            -
	FDD			12          12         45/46			-
	FDE         13          13         47/48            -
	FDS			14          14         49/50			-
	FDM         15          15         51/52            -
	FDP         16          16         53/54            -
	FDB			17          17         55/56			-
	FDC			18          18         57/58			-
	FDO			19          19         59/60			-
	FDF         20          20         61/62            -
	SHB			21          21         63/64			-
	SHD			22          22         65/66			-
	SHC			23          23         67/68			-
	SHP			24          24         69/70			-
	SHR         25          25         71/72            -
	SSK         26          26         73/74            -
	SB			27          43         75/76			0
	SP          28          44         77/78            1
	PIN			29          27         79/80			2
	REP         30          30         81/82            3
	WHB			31          28         83/84			4
	WHS			32          45         85/86			5
	WHT			33          46         87/88			6
	WDG         34          29         89/90            7

	and characteristic
	0 = structural N
	1 = reserve N
	2 = numbers
*/

#define FPL_id 0
#define FPO_id 1
#define FPS_id 2
#define FVD_id 3
#define FVV_id 4
#define FVS_id 5
#define FVB_id 6
#define FVT_id 7
#define FVO_id 8
#define FMM_id 9
#define FMN_id 10
#define FBP_id 11
#define FDD_id 12
#define FDE_id 13
#define FDS_id 14
#define FDM_id 15
#define FDP_id 16
#define FDB_id 17
#define FDC_id 18
#define FDO_id 19
#define FDF_id 20
#define SHB_id 21
#define SHD_id 22
#define SHC_id 23
#define SHP_id 24
#define SHR_id 25
#define SSK_id 26
#define SB_id 27
#define SP_id 28
#define PIN_id 29
#define REP_id 30
#define WHB_id 31
#define WHS_id 32
#define WHT_id 33
#define WDG_id 34

#define FPLcat_id 0
#define FPOcat_id 1
#define FPScat_id 2
#define FVDcat_id 3
#define FVVcat_id 4
#define FVScat_id 5
#define FVBcat_id 6
#define FVTcat_id 7
#define FVOcat_id 8
#define FMMcat_id 9
#define FMNcat_id 10
#define FBPcat_id 11
#define FDDcat_id 12
#define FDEcat_id 13
#define FDScat_id 14
#define FDMcat_id 15
#define FDPcat_id 16
#define FDBcat_id 17
#define FDCcat_id 18
#define FDOcat_id 19
#define FDFcat_id 20
#define SHBcat_id 21
#define SHDcat_id 22
#define SHCcat_id 23
#define SHPcat_id 24
#define SHRcat_id 25
#define SSKcat_id 26
#define SBcat_id 27
#define SPcat_id 28
#define PINcat_id 29
#define REPcat_id 30
#define WHBcat_id 31
#define WHScat_id 32
#define WHTcat_id 33
#define WDGcat_id 34

#define FPLeatj_id 21
#define FPOeatj_id 23
#define FPSeatj_id 25
#define FVDeatj_id 27
#define FVVeatj_id 29
#define FVSeatj_id 31
#define FVBeatj_id 33
#define FVTeatj_id 35
#define FVOeatj_id 37
#define FMMeatj_id 39
#define FMNeatj_id 41
#define FBPeatj_id 43
#define FDDeatj_id 45
#define FDEeatj_id 47
#define FDSeatj_id 49
#define FDMeatj_id 51
#define FDPeatj_id 53
#define FDBeatj_id 55
#define FDCeatj_id 57
#define FDOeatj_id 59
#define FDFeatj_id 61
#define SHBeatj_id 63
#define SHDeatj_id 65
#define SHCeatj_id 67
#define SHPeatj_id 69
#define SHReatj_id 71
#define SSKeatj_id 73
#define SBeatj_id 75
#define SPeatj_id 77
#define PINeatj_id 79
#define REPeatj_id 81
#define WHBeatj_id 83
#define WHSeatj_id 85
#define WHTeatj_id 87
#define WDGeatj_id 89

#define FPLeata_id 22
#define FPOeata_id 24
#define FPSeata_id 26
#define FVDeata_id 28
#define FVVeata_id 30
#define FVSeata_id 32
#define FVBeata_id 34
#define FVTeata_id 36
#define FVOeata_id 38
#define FMMeata_id 40
#define FMNeata_id 42
#define FBPeata_id 44
#define FDDeata_id 46
#define FDEeata_id 48
#define FDSeata_id 50
#define FDMeata_id 52
#define FDPeata_id 54
#define FDBeata_id 56
#define FDCeata_id 58
#define FDOeata_id 60
#define FDFeata_id 62
#define SHBeata_id 64
#define SHDeata_id 66
#define SHCeata_id 68
#define SHPeata_id 70
#define SHReata_id 72
#define SSKeata_id 74
#define SBeata_id 76
#define SPeata_id 78
#define PINeata_id 80
#define REPeata_id 82
#define WHBeata_id 84
#define WHSeata_id 86
#define WHTeata_id 88
#define WDGeata_id 90

#define SBchar_id 0
#define SPchar_id 1
#define PINchar_id 2
#define REPchar_id 3
#define WHBchar_id 4
#define WHSchar_id 5
#define WHTchar_id 6
#define WDGchar_id 7

#define K_num_extra_tac 4

/* Vertebrate physiological property id numbers */

#define SN_id 0
#define RN_id 1
#define DEN_id 2

/*For invertebrate arrays
	group  prey id  migrate id  guild id  cover id  catch id  pred id  eat id  inv id  spawn id
	CEP		 5/22    	 4/5		35/65	   -		28		7         4       7         0
	PL		 0			 -			51		   -		-		0         -       0         -
	DF       27          -          52         -        -		1         -       1         -
	PS       26          -          53         -        -		2         -       2         -
	PWN      6/23        6/7        43/66      -        29      8         5       8         1
	ZG		 1			 0			50		   -		-		6         3       6         -
	ZL		 2			 1			44		   -		37		5         2       5         -
	ZM		 3			 2			54		   -		-		4         1       4         -
	ZS		 4			 3			55		   -		-		3         0       3         -
	PB		 24			 -			56		   -		-       -         6       9         -
	BB		 25			 -			57		   -		-       -         7       10        -
	BO		 7			 -			58		   -		-       -         8       11        -
	BD		 8 			 -			45		   -		-       9         9       12        -
	BC		 9			 -			49		   -		-       14        10      13        -
	BG		 11			 -			39		   -		30		13	      14      17        -
	BFS		 12			 -			36		   0		31      11        11      14        -
	BFF      13          -          37         1        32      12        12      15        -
	BFD		 14			 -			38		   2		33      13        13      16        -
	BMS		 15			 -			42		   -		34      15        15      18        -
	BML      16          8          41         -        36      16        16      19        -
	BMD		 17			 -			40		   -		35      17        17      20        -
	SG		 18			 -			48		   3		-       20        -       22        -
	MA		 19			 -			46		   4		-       18        -       21        -
	MB		 10			 -			47		   9		-       19        -       23/30     -
	DL		 20			 -			59		   -		-       91        -       24        -
	DLsed    -           -          62         -        -       92        -       27        -
	DR		 28			 -			60		   -		-       93        -       26        -
	DRsed    -           -          63         -        -       94        -       29        -
	DC       21          -          61         -		-       95        -       25        -
	DCsed    -           -          64         -        -       96        -       28        -
*/

#define PL_id 0
#define ZG_id 1
#define ZL_id 2
#define ZM_id 3
#define ZS_id 4
#define aCEP_id 5
#define aPWN_id 6
#define BO_id 7
#define BD_id 8
#define BC_id 9
#define MB_id 10
#define BG_id 11
#define BFS_id 12
#define BFF_id 13
#define BFD_id 14
#define BMS_id 15
#define BML_id 16
#define BMD_id 17
#define SG_id 18
#define MA_id 19
#define DL_id 20
#define DC_id 21
#define jCEP_id 22
#define jPWN_id 23
#define PB_id 24  // Also do bacteria so that can get total biomasses for them
#define BB_id 25
#define PS_id 26
#define DF_id 27
#define DR_id 28
#define CEP_id 29
#define PWN_id 30

#define K_num_prey 29

// A biological guild is a group of species that use the same class of environmental resources in a similar way
#define CEPguild_id 35
#define BFSguild_id 36
#define BFFguild_id 37
#define BFDguild_id 38
#define BGguild_id 39
#define BMDguild_id 40
#define BMLguild_id 41
#define BMSguild_id 42
#define PWNguild_id 43
#define ZLguild_id 44
#define BDguild_id 45
#define MAguild_id 46
#define MBguild_id 47
#define SGguild_id 48
#define BCguild_id 49
#define ZGguild_id 50
#define PLguild_id 51
#define DFguild_id 52
#define PSguild_id 53
#define ZMguild_id 54
#define ZSguild_id 55
#define PBguild_id 56
#define BBguild_id 57
#define BOguild_id 58
#define DLguild_id 59
#define DRguild_id 60
#define DCguild_id 61
#define DLsedguild_id 62
#define DRsedguild_id 63
#define DCsedguild_id 64
#define jCEPguild_id 65
#define jPWNguild_id 66
#define NHwcguild_id 67
#define NOwcguild_id 68
#define Siwcguild_id 69
#define Fewcguild_id 70
#define O2guild_id 71
#define DSiguild_id 72
#define NHsedguild_id 73
#define NOsedguild_id 74
#define Sisedguild_id 75
#define Fesedguild_id 76
#define DONguild_id 77
#define O2sedguild_id 78
#define DSisedguild_id 79

#define PLinv_id 0
#define DFinv_id 1
#define PSinv_id 2
#define ZSinv_id 3
#define ZMinv_id 4
#define ZLinv_id 5
#define ZGinv_id 6
#define CEPinv_id 7
#define PWNinv_id 8
#define PBinv_id 9  /* If reorder and move microfauna before this group then need to update calculation of K_num_bacteria */
#define BBinv_id 10
#define BOinv_id 11 /* If reorder and move bacteria after this group then need to update calculation of K_num_bacteria */
#define BDinv_id 12	/* If reorder and move microfauna after this group then need to update calculation of K_num_microfauna */
#define BCinv_id 13
#define BFSinv_id 14
#define BFFinv_id 15
#define BFDinv_id 16
#define BGinv_id 17
#define BMSinv_id 18
#define BMLinv_id 19
#define BMDinv_id 20
#define MAinv_id 21
#define SGinv_id 22
#define MBinv_id 23
#define DLinv_id 24
#define DCinv_id 25
#define DRinv_id 26
#define DLsedinv_id 27
#define DCsedinv_id 28
#define DRsedinv_id 29
#define MBwcinv_id 30
#define SGepi_id 31
#define SGroots_id 32

#define ZLmigrateout_id 0
#define BMLmigrateout_id 1

#define BFScover_id 0
#define BFFcover_id 1
#define BFDcover_id 2
#define MAcover_id 3
#define SGcover_id 4
#define MBcover_id 5

#define K_num_cover_sp 6

#define epiBG_id 0
#define epiBFS_id 1
#define epiBFF_id 2
#define epiBFD_id 3
#define epiBML_id 4
#define epiBMS_id 5
#define epiBMD_id 6
#define epiMA_id 7
#define epiSG_id 8

#define K_num_epi_prey 9

#define PLpred_id 0
#define DFpred_id 1
#define PSpred_id 2
#define ZSpred_id 3
#define ZMpred_id 4
#define ZLpred_id 5
#define ZGpred_id 6
#define CEPpred_id 7
#define PWNpred_id 8
#define BDpred_id 9
#define BCpred_id 10
#define BFSpred_id 11
#define BFFpred_id 12
#define BFDpred_id 13
#define BGpred_id 14
#define BMSpred_id 15
#define BMLpred_id 16
#define BMDpred_id 17
#define MApred_id 18
#define MBpred_id 19
#define SGpred_id 20
#define DLpred_id 91
#define DLsedpred_id 92
#define DRpred_id 93
#define DRsedpred_id 94
#define DCpred_id 95
#define DCsedpred_id 96

#define ZSeat_id 0
#define ZMeat_id 1
#define ZLeat_id 2
#define ZGeat_id 3
#define CEPeat_id 4
#define PWNeat_id 5
#define PBeat_id 6
#define BBeat_id 7
#define BOeat_id 8
#define BDeat_id 9
#define BCeat_id 10
#define BFSeat_id 11
#define BFFeat_id 12
#define BFDeat_id 13
#define BGeat_id 14
#define BMSeat_id 15
#define BMLeat_id 16
#define BMDeat_id 17

#define ZGageAGE_PREY_id 0
#define ZLageAGE_PREY_id 1
#define ZMageAGE_PREY_id 2
#define BDageAGE_PREY_id 3
#define BCageAGE_PREY_id 4
#define BFageAGE_PREY_id 5
#define BFSageAGE_PREY_id 6
#define BGageAGE_PREY_id 7
#define BMageAGE_PREY_id 8
#define BMLageAGE_PREY_id 9

#define Not_age_specific_id 10

/* These IDs used to be different to the guild ID numbers.
They aren't any longer, but kept the names so didn't have to
find and replace everywhere
*/
#define CEPcat_id 35
#define BFScat_id 36
#define BFFcat_id 37
#define BFDcat_id 38
#define BGcat_id 39
#define BMDcat_id 40
#define BMLcat_id 41
#define BMScat_id 42
#define PWNcat_id 43
#define ZLcat_id 44
#define BDcat_id 45
#define MAcat_id 46
#define MBcat_id 47
#define SGcat_id 48
#define BCcat_id 49
#define ZGcat_id 50

#define CEPspawn_id 0
#define PWNspawn_id 1

#define Not_fished_id 51
#define K_num_inv_aging 2
#define K_num_inv_move 9
#define K_num_det 6
#define K_max_num_mig 3
#define K_num_migrating_inverts 4

/* For Eat() need following ids in addition to inv_id above */
#define availfish_id 33
#define availcatch_id 34
#define nprey_id 35

//#define availfish_id 31
//#define availcatch_id 32
//#define nprey_id 33

/* The seafloor types have the following ids */
#define reef_id 0
#define flat_id 1
#define soft_id 2
#define canyon_id 3

#define K_num_sed_type 3

#define REEFcover_id 6
#define FLATcover_id 7
#define SOFTcover_id 8
#define CANYONcover_id 9

#define aerobic_sed 0
#define anaerobic_sed 1

#define tempscale_id 0
#define saltscale_id 1
#define pHscale_id 2
#define K_num_env_prop 3

#define light_orig 0
#define light_bott 1
#define light_top 2
#define light_mid 3

/* pH-salinity relationship depth thresholds */
#define pH_surface_water 0
#define pH_mid_water 1
#define pH_deep_water 2

#define no_pH_effect_id 0
#define monod_pH_id 1
#define nonlin_pH_id 2
#define lin_pH_id 3

#define disable_pH 2 // As use Calculated from pCO2 = 1 and read in from netcdf file = 0

/* min and max ids for gape check */
#define min_SN_id 0
#define max_SN_id 1
#define min_RN_id 2
#define max_RN_id 3

/* Invertebrate aging id numbers */
#define juv_id 0
#define adult_id 1
#define K_num_invageclass 2

/* Vertebrate cohort aging switches */
#define called_from_spawn 0
#define called_from_mature 1

/* Vertebrate aging check ids */
#define startday_id 0
#define endday_id 1
#define ageday_id 2
#define recdays_id 3
#define wrapon_id 4

#define K_num_agecheck_id 5

/* Ags structured biomass age stricture checks - for Savina seagrass model */
#define main_biomass_id 0
#define below_ground_biomass_id 1
#define epiphyte_biomass_id 2
#define num_macrophyte_indices 3

/* Stock structure type ids */
#define horiz_only 0
#define vert_only 1
#define mixed_stock 2

/* Migration (in/out model domain) id numbers */
#define Time_id 0
#define Return_id 1
#define Period_id 2
#define FSM_id 3
#define FSMG_id 4
#define returnstock_id 5

#define num_mig_param 6

/* Movement ids */
#define no_ddepend_id 0
#define step_ddepend_id 1
#define decay_ddepend_id 2

/* Nutrient limitation ids */
#define leibig_id 0
#define mult_nut_id 1
#define WQI_id 2
#define monod_nut_id 3

/* Light limitation ids */
#define irr_adapt_off 0
#define irr_adapt_on 1

/* Oxygen limitation ids */
#define O2_ambient_id 0
#define O2_depth_id 1
#define O2_IGBEM_id 2
#define O2_quad_id 3

/* Functional response ids */
#define eat_holling2 0
#define eat_holling1 1
#define eat_holling3 2
#define eat_ecosim 3
#define eat_minmax 4
#define eat_holling3size 5
#define eat_ratio_dependent 6

/* Recruitment type ids */
#define no_recruit 0
#define const_recruit 1
#define chl_recruit 2
#define BevHolt_recruit 3
#define rand_recruit 4
#define plank_recruit 5
#define BevHolt_rand_recruit 6
#define recover_recruit 7
#define force_recover_recruit 8
#define Ricker_recruit 9
#define SSB_BevHolt_recruit 10
#define linear_recruit 11
#define fixed_linear_recruit 12
#define ts_recruit 13
#define larval_recruit 14

#define independent_recruit_distrib 0
#define at_parent_location 1
#define external_reprod 2
#define larval_dispersal 3

/* Movement type ids */
#define perscribed_move 0
#define sedentary_move 1
#define weight_ddepend 2
#define sticky_ddepend 3
#define no_move 4
#define switch_ddepend 5
#define homerange_move 6

/* Invertebrate spawning and aging ids */
#define updatespawn_id 0
#define updateage_id 1
#define spawnbiom_id 2
#define newadult_id 3
#define oldj_id 4
#define olda_id 5
#define adbiom_id 6
#define juvbiom_id 7

#define invert_reprod_prm 8

/* Invading species model ids */
#define no_invader 0
#define simple_invader 1
#define complex_invader 2

/******************************************************************************************
Flux checking and global carry over of nutrient fluxes

Chemical ids for global carry over of detritus, nutrients and consumption
between the first and subsquent iterations of the adaptive time_step
(i.e. ids for global arrays passing prey eaten, NH release etc from itcount == 1
to later itcounts)
*/
#define wc_id 0
#define sed_id 1
#define epi_id 2
#define nlevel_id 3

#define growth_id 4  /* growth_id and death_id are used with wc_id, sed_id and epi_id in MaxFluxCheck */
#define death_id 5

#define DLdet_id 0
#define DRdet_id 1
#define DCdet_id 2

#define NH_id 0
#define NO_id 1
#define Si_id 2
#define Fe_id 3

#define DiagnostNH_id 0
#define DiagnostNHsed_id 1
#define DiagnostDL_id 2
#define DiagnostDR_id 3
#define DiagnostDLsed_id 4
#define DiagnostDRsed_id 5
#define Diagnostnlevel_id 6

#define K_num_global_nonliving 4

#define one_nut_lim 3  /* Case when a single limiting nutrient for primary production */

#define qnancheck 0   /* These id numbers identify kind of error message reported to the logfile */
#define noqnanverbose 1
#define noqnan_n_fail 2

#define gain_id 0
#define loss_id 1
#define num_nut_flux_id 13
#define not_tracking_flux 80

#define no_move_check 67

#define use_bm 0
#define use_tr 1

#define invert_propsum 0
#define invert_biosum 1

/* Debuging settings */
/*TODO: Change to enum and document **/

#define debug_fishing 1		// debug fishing
#define debug_discard 2		// debug discards
#define debug_histfishing 3	// debug histfishing
#define debug_assess 4		// debug assessments
#define debug_mpa 5			// debug mpas
#define debug_effort 6		// debug effort
#define debug_econeffort 7	// debug econ effort
#define debug_econ 8		// debug econ
#define debug_quota 9		// debug quota
#define debug_age 10		// debug aging
#define debug_recruit 11	// debug recruitment
#define debug_spawn 12		// debug_spawning
#define debug_migrate 13	// debug migration
#define debug_move 14		// debug movement
#define debug_stock 15		// debug stocks
#define debug_biom 16		// debug biomass calcs
#define debug_eat 17		// debug feeding
#define debug_general 18	// debug everything
#define debug_biology_process 20 //print the biology process function parameters
#define debug_prey_biology_process 21 //print the biology process function parameter
#define clam_debug 22
#define debug_deposit 23	// debug deposition
#define debug_mL 24			// debug mortality scalar
#define debug_mum 25		// debug growth scalar
#define debug_FSPB 26		// debug FSPB additions

/***************************************************************************************************
 For Fisheries
	fishery							id
	midwater trawl on CEP			0
	jig on CEP						1
	midwater trawl FPS/FPL			2
	dredge on BFS					3
	gillnet on FDS/FDD/FDC/FDF		4
	gillnet on SHB/SHD				5
	pelagic line on FVO/FVT/SHP		6
	purse seine on FVO/FVT			7
	purse seine on FPS/FPL			8
	trap on BMS/BML					9
	trap on FDS/FDD/FDC/FDF			10
	demersal trawl on BMS			11
	demersal trawl on CEP			12
	demersal trawl on FDD/FVD/FDC/
	   FDF                          13
	demersal trawl on FDS/FDB/FDE	14
	demersal trawl on FDO			15
	midwater trawl on FDD/FVD/FDC	16
	danish seine on FDS/FDB			17
	demersal line on FDD/FVD/FDC	18
	demersal line on FVS/FDF		19
	demersal line on SHB/SHD		20
	dive on BG						21
	purse seine on FVS/FDF			22
	cull of PIN						23
	recreational on BMS/BFS/BG/FVT/
	   FVS/FDS/CEP/FDB/FPS/FPL/SHD/
	   BFF/PWN/FDE/FVB/SHR/SSK/WDG/
	   REP                          24
	prawn trawl on PWN/BMS          25
	demersal trawl on FBP           26
	midwater trawl on ZL            27
	trap on FDE 	                28
	line on FDE/FDB                 29
	net on FDE/FDS/FDB              30
	midwater trawl on PWN			31
	mow MA							32
*/

// Fisheries.
//TODO: Enum - then can loop over the parameters.
#define midwcCEP_id 0	// midwater trawl on cephalopods
#define jigCEP_id 1		// jig on cephalopods
#define midwcFP_id 2	// midwater trawl on planktivores
#define dredgeBFS_id 3	// dredge on filter feeders
#define netFD_id 4		// gillnet on demersals and ling
#define netSH_id 5		// gillnet on sharks
#define plineFVO_id 6	// pelagic line on tuna & sharks
#define pseineFVO_id 7	// purse seine on tuna & sharks
#define pseineFP_id 8	// purse seine on planktivores
#define trapBMS_id 9	// trap on macrozoobenthos
#define trapFD_id 10	// trap on demersals and ling
#define dtrawlBMS_id 11	// demersal trawl on macrozooben
#define dtrawlCEP_id 12	// demersal trawl on cephalopods
#define dtrawlFD_id 13	// demersal trawl on demersal/ling
#define dtrawlFDB_id 14	// demersal trawl on flathead
#define dtrawlFDO_id 15	// demersal trawl on roughy
#define midwcFD_id 16	// midwater trawl on demersal/ling
#define dseineFDB_id 17	// danish seine on flathead
#define dlineFD_id 18	// demersal line on demersal/ling
#define dlineFVS_id 19	// demersal line on piscivores
#define dlineSH_id 20	// demersal line on sharks
#define diveBG_id 21	// dive on benthic grazers
#define pseineFVS_id 22	// purse seine on piscivores
#define cullPIN_id 23	// cull of pinnipeds
#define recfish_id 24	// recreational fisheries
#define ptrawlPWN_id 25	// demersal trawl on prawns
#define dtrawlFBP_id 26 // demersal trawl on benthopela2g
#define midwcZL_id 27	// midwater trawl on krill
#define trapFDE_id 28	// trap on shallow demersals
#define dlineFDE_id 29	// demersal line  on shallow dem
#define netFDE_id 30	// gill net on shallow demersals
#define midwcPWN_id 31	// midwater trawl on prawns
#define mowMA_id 32		// mowing of kelp

#define No_such_fishery_id 33

/* id numbers for fisheries effecting each group and note that trawl or dtrawl
= demersal trawl, midwc = midwater trawl, dseine = danish seine anf ptrawl = prawn trawl
To see which fishery each of these is matched with see bm->Fisheries_Indices in setDemPelFCID()

Currently only kept for output map - will veentually be removed
*/

#define BCrec_id 0
#define BCtrawl_id 1
#define BCtrawl2_id 2
#define BCtrawl3_id 3
#define BCtrawl4_id 4
#define BCptrawl_id 5
#define BCtrawl5_id 6
#define BCtrap_id 7

#define BDdredge_id 0
#define BDdive_id 1
#define BDrec_id 2
#define BDtrawl_id 3
#define BDtrawl2_id 4
#define BDtrawl3_id 5
#define BDtrawl4_id 6
#define BDptrawl_id 7
#define BDtrawl5_id 8
#define BDtrap_id 9
#define BDtrawl6_id 10
#define BDtrap2_id 11
#define BDmow_id 12

#define BFSdredge_id 0
#define BFSrec_id 1
#define BFStrawl_id 2
#define BFSptrawl_id 3
#define BFStrawl2_id 4
#define BFStrawl3_id 5
#define BFStrawl4_id 6
#define BFStrawl5_id 7
#define BFStrawl6_id 8
#define BFStrap_id 9

#define BFFdredge_id 0
#define BFFdive_id 1
#define BFFrec_id 2
#define BFFtrawl_id 3
#define BFFptrawl_id 4
#define BFFtrawl2_id 5
#define BFFtrawl3_id 6
#define BFFtrawl4_id 7
#define BFFtrawl5_id 8
#define BFFtrawl6_id 9
#define BFFtrap_id 10
#define BFFmow_id 11

#define BFDrec_id 0
#define BFDtrawl_id 1
#define BFDtrawl2_id 2
#define BFDdredge_id 3
#define BFDtrawl3_id 4
#define BFDtrawl4_id 5
#define BFDptrawl_id 6
#define BFDtrawl5_id 7
#define BFDtrawl6_id 8
#define BFDtrap_id 9

#define BGdive_id 0
#define BGdredge_id 1
#define BGrec_id 2
#define BGtrawl_id 3
#define BGtrawl2_id 4
#define BGtrawl3_id 5
#define BGtrap_id 6
#define BGptrawl_id 7
#define BGtrawl4_id 8
#define BGtrawl5_id 9
#define BGtrap2_id 10

#define BMStrawl_id 0
#define BMStrap_id 1
#define BMSptrawl_id 2
#define BMSdive_id 3
#define BMSrec_id 4
#define BMStrawl2_id 5
#define BMStrawl3_id 6
#define BMStrap2_id 7
#define BMSdredge_id 8
#define BMStrawl4_id 9
#define BMStrawl5_id 10
#define BMStrawl6_id 11
#define BMStrap3_id 12

#define BMLtrap_id 0
#define BMLdive_id 1
#define BMLptrawl_id 2
#define BMLrec_id 3
#define BMLdredge_id 4
#define BMLtrap2_id 5
#define BMLtrawl_id 6
#define BMLtrawl2_id 7
#define BMLtrawl3_id 8
#define BMLtrawl4_id 9
#define BMLtrawl5_id 10
#define BMLtrap3_id 11
#define BMLmow_id 12

#define BMDrec_id 0
#define BMDtrawl_id 1
#define BMDdredge_id 2
#define BMDtrawl2_id 3
#define BMDtrawl3_id 4
#define BMDtrap_id 5
#define BMDptrawl_id 6
#define BMDtrawl4_id 7
#define BMDtrawl5_id 8
#define BMDtrap2_id 9
#define BMDtrap3_id 10

#define MAmow_id 0
#define MArec_id 1
#define MAtrawl_id 2
#define MAdredge_id 3
#define MAtrawl2_id 4
#define MAptrawl_id 5
#define MAtrawl3_id 6
#define MAtrawl4_id 7
#define MAtrap_id 8

#define SGrec_id 0
#define SGtrawl_id 1
#define SGdredge_id 2
#define SGtrawl2_id 3
#define SGptrawl_id 4
#define SGtrawl3_id 5
#define SGtrawl4_id 6
#define SGtrawl5_id 7
#define SGtrap_id 8

#define MBrec_id 0
#define MBtrawl_id 1
#define MBtrawl2_id 2
#define MBtrawl3_id 3
#define MBtrawl4_id 4
#define MBptrawl_id 5
#define MBtrawl5_id 6
#define MBtrap_id 7

#define ZGrec_id 0
#define ZGtrawl_id 1
#define ZGtrawl2_id 2
#define ZGtrawl3_id 3
#define ZGptrawl_id 4
#define ZGmidwc_id 5
#define ZGjig_id 6
#define ZGseine_id 7
#define ZGtrawl4_id 8
#define ZGmidwc2_id 9
#define ZGtrap_id 10
#define ZGmow_id 11

#define ZLmidwc_id 0
#define ZLrec_id 1
#define ZLmidwc2_id 2
#define ZLmidwc3_id 3
#define ZLdredge_id 4
#define ZLmidwc4_id 5
#define ZLptrawl_id 6
#define ZLjig_id 7
#define ZLseine_id 8
#define ZLtrawl_id 9
#define ZLtrawl2_id 10
#define ZLtrawl3_id 11
#define ZLmidwc5_id 12
#define ZLtrap_id 13
#define ZLmow_id 14

#define CEPtrawl_id 0
#define CEPmidwc_id 1
#define CEPjig_id 2
#define CEPrec_id 3
#define CEPtrawl2_id 4
#define CEPmidwc2_id 5
#define CEPdredge_id 6
#define CEPseine_id 7
#define CEPtrap_id 8
#define CEPtrawl3_id 9
#define CEPtrawl4_id 10
#define CEPmidwc3_id 11
#define CEPtrawl5_id 12
#define CEPmidwc4_id 13
#define CEPptrawl_id 14
#define CEPtrap2_id 15
#define CEPmow_id 16

#define PWNptrawl_id 0
#define PWNmidwc_id 1
#define PWNtrap_id 2
#define PWNrec_id 3
#define PWNmidwc2_id 4
#define PWNmidwc3_id 5
#define PWNdredge_id 6
#define PWNtrawl_id 7
#define PWNtrawl2_id 8
#define PWNtrawl3_id 9
#define PWNtrawl4_id 10
#define PWNmidwc4_id 11
#define PWNtrap2_id 12
#define PWNmow_id 13

#define FMMtrawl_id 0
#define FMMmidwc_id 1
#define FMMmidwc2_id 2
#define FMMtrawl3_id 3
#define FMMtrap_id 4
#define FMMrec_id 5
#define FMMmidwc3_id 6
#define FMMseine_id 7
#define FMMtrawl2_id 8
#define FMMptrawl_id 9
#define FMMtrap2_id 10
#define FMMtrap3_id 11

#define FMNtrawl_id 0
#define FMNtrawl3_id 1
#define FMNline_id 2
#define FMNtrap_id 3
#define FMNrec_id 4
#define FMNmidwc_id 5
#define FMNmidwc2_id 6
#define FMNtrap2_id 7
#define FMNtrawl2_id 8
#define FMNline2_id 9
#define FMNptrawl_id 10
#define FMNtrap3_id 11

#define FPLmidwc_id 0
#define FPLpseine_id 1
#define FPLtrawl_id 2
#define FPLrec_id 3
#define FPLtrawl2_id 4
#define FPLdseine_id 5
#define FPLmidwc2_id 6
#define FPLtrawl3_id 7
#define FPLmidwc3_id 8
#define FPLjig_id 9
#define FPLpseine2_id 10
#define FPLtrawl4_id 11
#define FPLmidwc4_id 12

#define FPSmidwc_id 0
#define FPSpseine_id 1
#define FPStrawl_id 2
#define FPSrec_id 3
#define FPStrawl2_id 4
#define FPSptrawl_id 5
#define FPSmidwc2_id 6
#define FPStrawl3_id 7
#define FPSmidwc3_id 8
#define FPSjig_id 9
#define FPStrawl4_id 10
#define FPSmidwc4_id 11

#define FPOmidwc_id 0
#define FPOpseine_id 1
#define FPOtrawl_id 2
#define FPOtrawl3_id 3
#define FPOtrawl4_id 4
#define FPOdseine_id 5
#define FPOpseine2_id 6
#define FPOtrap_id 7
#define FPOdline_id 8
#define FPOnet_id 9
#define FPOrec_id 10
#define FPOtrawl2_id 11
#define FPOptrawl_id 12
#define FPOmidwc2_id 13
#define FPOmidwc3_id 14
#define FPOjig_id 15
#define FPOmidwc4_id 16

#define FBPtrawl_id 0
#define FBPpseine_id 1
#define FBPmidwc_id 2
#define FBPmidwc4_id 3
#define FBPrec_id 4
#define FBPptrawl_id 5
#define FBPmidwc2_id 6
#define FBPnet_id 7
#define FBPtrawl2_id 8
#define FBPtrawl3_id 9
#define FBPmidwc3_id 10
#define FBPtrawl4_id 11

#define FDDtrawl_id 0
#define FDDmidwc_id 1
#define FDDnet_id 2
#define FDDdline_id 3
#define FDDnet2_id 4
#define FDDtrap_id 5
#define FDDtrap2_id 6
#define FDDrec_id 7
#define FDDtrawl2_id 8
#define FDDtrap3_id 9
#define FDDtrawl3_id 10
#define FDDptrawl_id 11
#define FDDdline2_id 12

#define FDStrawl_id 0
#define FDSdseine_id 1
#define FDSnet_id 2
#define FDSnet2_id 3
#define FDStrawl2_id 4
#define FDStrawl3_id 5
#define FDSline_id 6
#define FDSmidwc_id 7
#define FDSmidwc2_id 8
#define FDSpseine_id 9
#define FDSline3_id 10
#define FDStrap3_id 11
#define FDSrec_id 12
#define FDStrawl4_id 13
#define FDSptrawl_id 14
#define FDStrawl5_id 15
#define FDSnet3_id 16
#define FDStrap_id 17
#define FDStrap2_id 18
#define FDSline2_id 19
#define FDSmow_id 20

#define FDBtrawl_id 0
#define FDBdseine_id 1
#define FDBtrap_id 2
#define FDBdline_id 3
#define FDBnet_id 4
#define FDBtrawl2_id 5
#define FDBpseine_id 6
#define FDBrec_id 7
#define FDBptrawl_id 8
#define FDBmidwc_id 9
#define FDBtrawl3_id 10
#define FDBtrawl4_id 11
#define FDBmidwc2_id 12
#define FDBtrawl5_id 13
#define FDBmidwc3_id 14
#define FDBmidwc4_id 15
#define FDBdline2_id 16
#define FDBmow_id 17

#define FDCtrawl_id 0
#define FDCnet_id 1
#define FDCdline_id 2
#define FDCtrap_id 3
#define FDCrec_id 4
#define FDCtrawl2_id 5
#define FDCdredge_id 6
#define FDCtrawl3_id 7
#define FDCtrawl4_id 8
#define FDCptrawl_id 9
#define FDCtrap2_id 10
#define FDCmow_id 11
#define FDCtrap3_id 12
#define FDCtrawl5_id 13

#define FDOtrawl_id 0
#define FDOtrawl2_id 1
#define FDOrec_id 2
#define FDOnet_id 3
#define FDOptrawl_id 4
#define FDOtrap_id 5

#define FDEtrap_id 0
#define FDEline_id 1
#define FDEnet_id 2
#define FDEtrawl_id 3
#define FDEmidwc_id 4
#define FDEseine_id 5
#define FDEtrawl2_id 6
#define FDEtrawl3_id 7
#define FDEmidwc2_id 8
#define FDErec_id 9
#define FDEptrawl_id 10
#define FDEdseine_id 11
#define FDEmidwc3_id 12
#define FDEmidwc4_id 13
#define FDEmow_id 14

#define FDFnet_id 0
#define FDFtrawl_id 1
#define FDFline_id 2
#define FDFtrawl3_id 3
#define FDFline3_id 4
#define FDFrec_id 5
#define FDFdredge_id 6
#define FDFtrawl2_id 7
#define FDFptrawl_id 8
#define FDFnet2_id 9
#define FDFtrap_id 10
#define FDFtrap2_id 11
#define FDFtrawl4_id 12
#define FDFline2_id 13
#define FDFtrap3_id 14
#define FDFmow_id 15

#define FDMtrawl_id 0
#define FDMtrawl3_id 1
#define FDMdseine_id 2
#define FDMpseine_id 3
#define FDMtrap2_id 4
#define FDMdline_id 5
#define FDMnet_id 6
#define FDMrec_id 7
#define FDMtrap_id 8
#define FDMtrawl2_id 9

#define FDPmidwc_id 0
#define FDPnet_id 1
#define FDPtrap_id 2
#define FDPtrap2_id 3
#define FDPtrawl_id 4
#define FDPtrawl2_id 5
#define FDPtrawl3_id 6
#define FDPmidwc2_id 7
#define FDPline_id 8
#define FDPpseine_id 9
#define FDPptrawl_id 10
#define FDPtrap3_id 11
#define FDPline2_id 12
#define FDPrec_id 13

#define FVOpline_id 0
#define FVOpseine_id 1
#define FVOnet_id 2
#define FVOtrawl2_id 3
#define FVOnet3_id 4
#define FVOdseine_id 5
#define FVOrec_id 6
#define FVOmidwc_id 7
#define FVOtrawl_id 8
#define FVOpseine2_id 9
#define FVOtrap_id 10
#define FVOnet2_id 11

#define FVDtrawl_id 0
#define FVDmidwc_id 1
#define FVDdline_id 2
#define FVDtrap_id 3
#define FVDrec_id 4
#define FVDnet_id 5
#define FVDtrawl2_id 6
#define FVDptrawl_id 7
#define FVDtrawl3_id 8
#define FVDtrawl4_id 9
#define FVDdline2_id 10
#define FVDmow_id 11
#define FVDdline3_id 12

#define FVVtrawl_id 0
#define FVVtrawl2_id 1
#define FVVtrawl3_id 2
#define FVVdline_id 3
#define FVVdline2_id 4
#define FVVrec_id 5
#define FVVptrawl_id 6
#define FVVtrawl4_id 7

#define FVSdline_id 0
#define FVSpseine_id 1
#define FVStrawl_id 2
#define FVSdline2_id 3
#define FVStrawl3_id 4
#define FVStrawl2_id 5
#define FVSrec_id 6
#define FVSdseine_id 7
#define FVSptrawl_id 8
#define FVSnet_id 9
#define FVSseine_id 10
#define FVStrawl4_id 11
#define FVSmidwc_id 12
#define FVSnet2_id 13
#define FVStrap_id 14
#define FVStrap2_id 15

#define FVTpline_id 0
#define FVTpseine_id 1
#define FVTtrawl_id 2
#define FVTpseine2_id 3
#define FVTrec_id 4
#define FVTmidwc_id 5
#define FVTnet_id 6
#define FVTdline_id 7
#define FVTtrawl2_id 8
#define FVTtrap_id 9

#define FVBline_id 0
#define FVBseine_id 1
#define FVBtrap_id 2
#define FVBnet_id 3
#define FVBtrawl_id 4
#define FVBmidwc_id 5
#define FVBseine2_id 6
#define FVBtrawl6_id 7
#define FVBseine3_id 8
#define FVBmidwc3_id 9
#define FVBrec_id 10
#define FVBptrawl_id 11
#define FVBtrawl2_id 12
#define FVBdredge_id 13
#define FVBnet2_id 14
#define FVBtrawl3_id 15
#define FVBline2_id 16
#define FVBmidwc2_id 17
#define FVBtrawl4_id 18
#define FVBtrawl5_id 19
#define FVBjig_id 20

#define SHBnet_id 0
#define SHBdline_id 1
#define SHBtrawl_id 2
#define SHBrec_id 3
#define SHBdseine_id 4
#define SHBtrawl2_id 5
#define SHBptrawl_id 6
#define SHBtrawl3_id 7
#define SHBmidwc_id 8
#define SHBnet2_id 9
#define SHBtrawl4_id 10
#define SHBtrawl5_id 11
#define SHBdline2_id 12
#define SHBtrap_id 13
#define SHBtrap2_id 14
#define SHBdline3_id 15
#define SHBdline4_id 16
#define SHBtrap3_id 17
#define SHBmidwc2_id 18

#define SHDnet_id 0
#define SHDdline_id 1
#define SHDpline_id 2
#define SHDseine_id 3
#define SHDtrawl_id 4
#define SHDrec_id 5
#define SHDtrawl2_id 6
#define SHDtrawl3_id 7
#define SHDptrawl_id 8
#define SHDnet2_id 9
#define SHDtrawl4_id 10
#define SHDtrawl5_id 11
#define SHDdline2_id 12
#define SHDtrawl6_id 13
#define SHDdline3_id 14
#define SHDtrap_id 15
#define SHDdline4_id 16

#define SHCnet_id 0
#define SHCdline_id 1
#define SHCdline3_id 2
#define SHCrec_id 3
#define SHCtrawl_id 4
#define SHCtrawl2_id 5
#define SHCtrawl3_id 6
#define SHCtrawl4_id 7
#define SHCtrawl5_id 8
#define SHCnet2_id 9
#define SHCdline2_id 10

#define SHPline_id 0
#define SHPline2_id 1
#define SHPline3_id 2
#define SHPnet2_id 3
#define SHPseine_id 4
#define SHPrec_id 5
#define SHPnet_id 6
#define SHPptrawl_id 7
#define SHPtrawl_id 8
#define SHPtrawl2_id 9
#define SHPmidwc_id 10

#define SHRtrawl_id 0
#define SHRtrawl3_id 1
#define SHRseine_id 2
#define SHRnet_id 3
#define SHRnet2_id 4
#define SHRline_id 5
#define SHRrec_id 6
#define SHRline2_id 7
#define SHRtrawl2_id 8
#define SHRtrawl4_id 9
#define SHRtrap_id 10
#define SHRmidwc_id 11
#define SHRmidwc2_id 12
#define SHRmow_id 13

#define SSKtrawl_id 0
#define SSKrec_id 1
#define SSKtrawl2_id 2
#define SSKptrawl_id 3
#define SSKseine_id 4
#define SSKtrawl3_id 5
#define SSKtrawl4_id 6
#define SSKnet_id 7
#define SSKtrawl5_id 8
#define SSKdline_id 9
#define SSKdline2_id 10
#define SSKdline3_id 11
#define SSKnet2_id 12
#define SSKtrap_id 13
#define SSKtrap2_id 14
#define SSKtrap3_id 15
#define SSKtrawl6_id 16
#define SSKseine2_id 17

#define SBrec_id 0
#define SBline_id 1
#define SBline2_id 2
#define SBline3_id 3
#define SBline4_id 4
#define SBline5_id 5
#define SBnet_id 6
#define SBtrawl_id 7
#define SBmidwc_id 8
#define SBseine_id 9
#define SBtrawl2_id 10
#define SBseine2_id 11
#define SBtrap_id 12

#define SPmidwc2_id 0
#define SPseine2_id 1
#define SPtrawl3_id 2
#define SPnet_id 3
#define SPtrawl4_id 4
#define SPtrawl5_id 5
#define SPrec_id 6
#define SPnet2_id 7
#define SPnet3_id 8
#define SPmidwc_id 9
#define SPjig_id 10
#define SPseine_id 11
#define SPtrawl_id 12
#define SPmidwc3_id 13
#define SPseine3_id 14
#define SPtrap_id 15
#define SPtrawl2_id 16

#define REPtrawl2_id 0
#define REPline4_id 1
#define REPrec_id 2
#define REPline_id 3
#define REPptrawl_id 4
#define REPline2_id 5
#define REPline3_id 6
#define REPtrawl_id 7
#define REPnet_id 8
#define REPnet2_id 9
#define REPtrap_id 10

#define PINcull_id 0
#define PINrec_id 1
#define PINtrawl_id 2
#define PINmidwc_id 3
#define PINnet_id 4
#define PINtrawl2_id 5
#define PINtrawl3_id 6
#define PINtrawl4_id 7
#define PINptrawl_id 8

#define WDGrec_id 0
#define WDGptrawl_id 1
#define WDGnet_id 2
#define WDGnet2_id 3
#define WDGtrap_id 4

#define WHBcull_id 0
#define WHBrec_id 1
#define WHBnet_id 2
#define WHBnet2_id 3
#define WHBline_id 4
#define WHBtrap_id 5
#define WHBtrawl_id 6
#define WHBline2_id 7
#define WHBtrawl2_id 8
#define WHBtrap2_id 9

#define WHTcull_id 0
#define WHTrec_id 1
#define WHTpseine_id 2
#define WHTnet_id 3
#define WHTptrawl_id 4
#define WHTpseine2_id 5
#define WHTnet2_id 6
#define WHTtrap_id 7

#define WHSrec_id 0
#define WHSnet_id 1
#define WHSnet2_id 2
#define WHStrap_id 3
#define WHSpseine_id 4
#define WHSpseine2_id 5

/************************************************************************************************
Parameter IDS for parameter arrays
**/

/******* Fisheries parameters *******/

/* id for BoxMapKey array for catch and effort time series */
#define catchkey_id 0
#define discardkey_id 1

/* id number of fisheries targeting the group, any other fisheries are bycatch only */
#define tot_target_id 23
#define max_num_fc_id 24
#define failed_id 999

/* id numbers for FishingResults array from Fishing_And_Bycatch() routine */
#define Catch_result_id 0
#define CatchAtAge_result_id 1
#define Discards_result_id 2
#define DiscardsAtAge_result_id 3

/* id numbers for vertebrate group specific fisheries parameters */
#define sel_id 0
#define flagQchange_id 1
#define Q_num_changes_id 2
#define q_id 3
#define flaghabitat_id 4
#define flagescapement_id 5
#define p_escape_id 6
#define Ka_escape_id 7
#define Kb_escape_id 8
#define flagdiscard_id 9
#define flagchangeDISCRD_id 10
#define DISCRD_num_changes_id 11
#define FFCDR_id 12
#define FCthreshli_id 13
#define k_retain_id 14
#define k_waste_id 15
#define FC_thresh_id 16
#define TAC_id 17
#define FC_high_thresh_id 18
#define flagimposecatch_id 19
#define imposecatchstart_id 20
#define imposecatchend_id 21
#define saleprice_id 22					/** Current sale price in $/kg */
#define catch_allowed 23				/* Catch currently allowed to take (quota - cumulative catch) */
#define flagquota_id 24
#define marketwgt_id 25					/* Market weighting for amount of fish feed to each market */
#define co_sp_catch_id 26			    /* ID of companion in companion TAC */
#define flagF_id 27					    /* flag indicating whether fishing mortalities being used instead of effort model */
#define mFC_id 28
#define mFC_num_changes_id 29
#define flagFchange_id 30
#define desired_chrt_id 31
#define origprice_id 32
#define co_sp_catch2_id 33			    /* ID of companion in companion TAC */
#define incidmort_id 34
#define TAC_num_changes_id 35
#define mFC_start_age_id 36
#define FC_reportscale_id 37
#define TACvsMPA_id 38					/* Whether to reduce q to reflect effects of seasonal spawning season closures */
#define prop_spawn_close_id 39
#define trip_lim_id 40
#define phase_out_id 41					/* Day of run when TAC should be phased out completely */
#define phase_start_id 42				/* Day of run when TAC phase out begins */
#define tax_id 43
#define deemprice_id 44
#define deemedvalue_id 45
#define totquota_remain 46					/* Amount of owned quota remainging */
#define origtax_id 47
#define taxpaid_id 48
#define FixedMinTax_id 49           /**< Fixed tax value */
#define larger_extant_id 50
#define mFC_scale_id 51

#define tot_sp_specif_fishing_prms 52

/* id numbers for fisheries parameters */
#define fisheriesactive_id 0
#define flagchangeSEL_id 1
#define SEL_num_changes_id 2
#define sel_b_id 3
#define sel_lsm_id 4
#define sel_normlsm_id 5
#define sel_normsigma_id 6
#define sel_lognormlsm_id 7
#define sel_lognormsigma_id 8
#define sel_gammalsm_id 9
#define sel_gammasigma_id 10
#define flagmanage_id 11
#define flagchangeP_id 12
#define P_num_changes_id 13
#define flageffortmodel_id 14
#define max_num_sp_id 15
#define flagchangeEFF_id 16
#define EFF_num_changes_id 17
#define flagseasonal_id 18
#define mEff_max_id 19
#define mEff_a_id 20
#define flagmpa_id 21
#define max_mpa_sequence_id 22
#define infringe_id 23
#define FC_restrict_id 24
#define FC_period_id 25
#define FC_period2_id 26
#define FC_restrict_endangered_id 27
#define FC_endanger_period_id 28
#define TACchange_id 29
#define flagchangeseason_id 30
#define seasonopen_id 31
#define seasonclose_id 32
#define selcurve_id 33
#define mFCscale_id 34
#define flagchangeSWEPT_id 35
#define SWEPT_num_changes_id 36
#define swept_area_id 37
#define mEff_offset_id 38
#define mEff_thresh_id 39
#define mEff_thresh_top_id 40
#define mEff_shift_id 41
#define mEff_testfish_id 42
#define flagdropEFF_id 43
#define fisheriesflagactive_id 44
#define sel_bilsm1_id 45
#define sel_bilsm2_id 46
#define sel_bisigma_id 47
#define flagdempelfishery_id 48
#define nvessel_id 49
#define flagconflict_id 50
#define nsubfleets_id 51
#define nlicence_id 52
#define relconflict_id 53
#define conflict_contrib_id 54
#define maxsaleprice_id 55		/** Current sale price in $/kg */
#define EffortLevel_id 56
#define CPUE_effort_scale_id 57
#define CPUE_effort_thresh_id 58
#define flagcap_id 59
#define flagchangeCAP_id 60
#define CAP_num_changes_id 61
#define cap_id 62
#define ntargets_id 63
#define reset_id 64
#define closenotice_id 65
#define maxFCdepth_id 66
#define flagexplore_id 67
#define flagrecfish_id 68
#define flagMultiSpEffort_id 69
#define landallTAC_sp_id 70
#define buybackdate_id 71
#define flagTACpartipcate_id 72
#define flaguse_preveffort_id 73
#define visitcouncil_id 74
#define mpadepth_id 75
#define depthoption_id 76
#define fisheries_need_port_id 77
#define tStart_id 78
#define tEnd_id 79
#define flagcap_peak_id 80
#define mFCpeak_id 81
#define flaguseall_id 82
#define flagDV_id 83
#define flagADJUSTmanage_id 84
#define manage_on_id 85
#define start_manage_id 86
#define end_manage_id 87
#define use_msy_effort_id 88
#define use_min_lever_id 89
#define minFCdepth_id 90

#define tot_fisheries_prms 91

/* IDs identifying whether weighting is simple or compound */
#define simple_id 0
#define compound_id 1

/* Quota storage ids */
#define old_id 0
#define now_id 1

#define source_id 0
#define sink_id 1

/* Quota price model ids */
#define RichModel 0
#define NZmodel 1
#define NoPrice 2

/* Net returns ids */
#define immed_id 0
#define fut_id 1

/* Time series catch and discard ids */
#define tscocatch_id 0
#define tscodiscard_id 1
#define tsactcatch_id 2

/* MPA parameter id numbers */
#define start_DoY_id 0
#define end_DoY_id 1
#define start_date_id 2
#define period_used_id 3
#define rotate_period_id 4
#define sequence_id 5
#define prop_area_id 6

#define tot_mpa_prms 7

/* Port parameter id numbers */
#define portx_id 0
#define porty_id 1
#define port_start_id 2
#define port_end_id 3
#define population_id 4
#define popchange_id 5
#define POP_num_changes_id 6
#define popactive_id 7
#define old_act_id 8
#define new_act_id 9
#define prime_market_id 10

#define K_num_port_prm 11

/* Portcontrib id numbers */
#define pvalue_id 0
#define clipped_id 1

/* Market and fuel parameter id numbers */
#define fuel_intercept_id 0
#define market_intercept_id 0
#define trend_coefft_id 1
#define auto_coefft_id 2

#define K_num_market_prm 3
#define K_num_fuel_prm 3

/* mortality tracking - uses same start_id of 0 as below and then */
#define ongoingM1_id 1
#define ongoingM2_id 2
#define ongoingF_id 3
#define finalM1_id 4
#define finalM2_id 5
#define finalF_id 6
#define K_num_mort_counter 7

/* age specific predation mortality tracking */
#define ongoing_id 1
#define final_id 2

/* changing conditions parameters */
#define start_id 0
#define period_id 1
#define end_id 1
#define selcurvechange_id 1
#define thresh_mult_id 1
#define mult_id 2
#define addlsm_id 2
#define retain_mult_id 2
#define addsigma_id 3
#define discard_mult_id 3
#define pulse_id 3

/* Selectivity function type ids */
#define q_const_id 0
#define q_ageconst_id 1
#define q_logistic_id 2
#define q_norm_id 3
#define q_lognorm_id 4
#define q_gamma_id 5
#define q_knife_id 6
#define q_bimodal_id 7

/* Habitat - fishing pressure type ids */
#define homog_habitat_pressure 0
#define ellis_habitat_pressure 1

/* Escapement type ids */
#define no_escape 0
#define fixed_escape 1
#define size_escape 2

/* Discarding type ids */
#define fixed_discard 0
#define fixedage_discard 1
#define size_discard 2
#define impose_discard 3
#define depend_discard 4

/* Imposed catch types */
#define no_impose 0
#define global_impose 1
#define spatial_impose 2
#define stock_impose 3
#define adjacent_impose 4

#define K_num_impose_classes 5

/* Fleet dynamics (effort) model type */
#define const_effort 0
#define const_qrt_effort 1
#define cpue_effort 2
#define array_effort 3
#define wgt_effort 4
#define dist_effort 5
#define rec_effort 6
#define alt_cpue_effort 7
#define alt_cpue_scale_effort 8
#define ideal_distrib_effort 9
#define cpue_dyneffort 10
#define readts_effort 11
#define rec_econ_model 12
#define econ_model_effort 13

/* Spatial management type ids */
#define no_mpa 0
#define fix_mpa 1
#define cycle_mpa 2
#define stock_mpa 3
#define pet_mpa 4
#define stock_pet_mpa 5
#define cycle_stock_mpa 6
#define cycle_pet_mpa 7
#define cycle_stock_pet_mpa 8
#define mix_fix_rolling_mpa 9
#define mix_f_r_spawn_mpa 10
#define depth_stock_mpa 11
#define council_stock_mpa 12
#define spawn_closure 13

/* Management tiers */
#define tier_orig 0
#define tier1 1
#define tier2 2
#define tier3 3
#define tier4 4
#define tier5 5
#define tier6 6
#define tier7 7

/* Companion TAC ids */
#define Weakest_Link 0
#define Strongest_link 1

/* Simple region IDs */
#define north_id 0
#define south_id 1
#define totalreg_id 2

/* Management adjustment IDs */
#define change_forced 1
#define change_dynamic 2

/* Management lever ID - to use with US-like MSY-based (tier6) management */
#define use_none 0
#define use_effort 1
#define use_catch 2
#define use_space 3
#define use_season 4
#define use_gear 5

/******* Economic parameter id numbers ********/
/* Subfleet types */
#define dayTrip 0
#define threedayTrip 1
#define weekTrip 2
#define longTrip 3

/* Subfleet (average vessel) characteristics and economic parameters (after nboat) */
//TODO: enum - then can loop over values.
#define crew_size_id 0
#define capital_cost_id 1
#define max_trip_length_id 2	   // used as if equivalent of Rich's EffortPerTrip
#define var_cost_id 3
#define boat_size_id 4
#define home_port_id 5
#define nboat_id 6
#define flag_econind_id 7
#define cpue_ind_id 8
#define yield_ind_id 9				/* total catch (equivalent of Rich's RS_C) */
#define size_ind_id 10
#define comp_ind_id 11
#define zone_ind_id 12
#define gear_ind_id 13
#define mgmt_cost_ind_id 14
#define res_cost_ind_id 15
#define discards_ind_id 16
#define gvp_ind_id 17
#define rev_land_ind_id 18
#define rev_effort_ind_id 19
#define cost_ind_id 20				// equivalent of Rich's trip Cost - cost in $ per unit effort. - calculated monthly.
#define boat_cash_ind_id 21			// equivalent of Rich's MP
#define invest_return_ind_id 22
#define cap_util_ind_id 23
#define leased_Q_val_ind_id 24
#define sale_Q_val_ind_id 25
#define Q_trade_ind_id 26			// equivalent of Rich's totalPurchasedQuota
#define cost_ton_ind_id 27
#define flag_indtype_id 28
#define marg_rent_id 29				// equivalent of Rich's MR
#define ExpectedCatch_id 30			// equivalent of Rich's RS_C (??)
#define Expectedeffort_id 31		// equivalent of Rich's RS_E (note Rich's q dealt with elsewhere in fisheries params)
#define ExpectCPUE_id	32			/* Expected CPUE based on historical take for that month
								   (for use in calculating the quota) */
#define totPlanCatch_id 33			// equivalent of Rich's totalPlannedCatch
#define totPlanEffort_id 34			// equivalent of Rich's totalPlannedEffort
#define AnnualCatch_id	35			// equiavlent of Rich's annualC
#define AnnualEffort_id 36			// equivalent of Rich's annualEffort
#define CurrentCatch_id 37			// equivalent of Rich's currentC = current catch in kg.
#define CurrentEffort_id 38			// equivalent of Rich's currentEffort
#define AnnualExpectPI_id 39			/* Annual expected returns so can see expectations vs realised returns */
#define AnnualUtility_id 40			// equivalent of Rich's annualUtility
#define AnnualProfit_id 41			// equivalent of Rich's annualUtility
									//TODO: Actually code this in
#define effortDiscount_id 42		// equivalent of Rich's effortDiscount
#define totcatch_saleprice_id 43	/* Sum of total price obtained for the groups landed by the subfleet */
#define totQuota_id 44				/* Total catch of all groups allowed (allocation + leased quota) */
#define ShotLength_id 45
#define OpUtility_id 46			    /* Operators share of the utility (crew share taken from total) */
#define crewshare_id 47			    /* Percentage of the profits that belong to the crew */
#define OldQuota_id 48				/* Last years total quota (owned and leased) */
#define flexweight_id 49			/* Weighting of history when interpolating between accumulated history
									   and most recent CPUE map */
#define resale_id 50				/* Resale value of that boat type */
#define switch_cost_id 51			/* Cost of refitting this type of boat to work in another fleet */
#define fuel_cost_id 52
#define gear_cost_id 53
#define unload_cost_id 54
#define fixed_cost_id 55
#define buyout_id 56
#define newboat_id 57
#define switchboat_id 58
#define newboat_cost_id 59			/* Cost of buying new boat */
#define lostboat_id 60
#define down_time_id 61
#define tot_cash_id 62
#define tied_up_id 63
#define mth_tiedup_id 64
#define revenue_ind_id 65
#define minrev_ind_id 66
#define maxleased_Q_val_ind_id 67
#define effortquotaprice_id 68
#define eleased_Q_val_ind_id 69
#define margprofit_id 70
#define tax_ind_id 71
#define dv_ind_id 72
#define tol_debt_id 73
#define last_pi_id 74				/* Previous years expected profitability */
#define months_crippled_id 75		/* Number of months under crippling debt */
#define cripples_lost_id 76			/* Number of extra cripples lost within the year */
#define FCwgtscale_id 77
#define flexweight_orig_id 78		/* So can restore flexweights once historical effort forcing period is over */
#define choicebuffer_id 79			/* So can buffer effort reductions if catch exceeds expectations */
#define lasttot_cash_id 80
#define propbuyback_id 81
#define fleet_thresh_id 82
#define nboat_orig_id 83
#define betarev_id 84
#define minprob_id 85
#define supp_cost_id 86				/* Cost of flexibly using gear type of choice */
#define mgmt_cost_id 87
#define hold_capacity_id 88			/* Capacity of hold of avaerge vessel in the subfleet */
#define bycatchDiscount_id 89		/* Bycatch related equivalent of Rich's effortDiscount */
#define pereffort_cost_ind_id 90

#define K_sub_fleet_params 91
#define K_sub_fleet_reporting 73	/* Number of entries that will be reported on (so doesn't report tol_debt onwards) */

#define K_ecolharvest_indicators 9

/* For ecological/harvets vs economic index matchup
which econ indicator being calculated is given in the
which_econind entry and then the parameter values to
use come from the cell entry, which uses the index list
above for

cpue_ind_id
yield_ind_id
size_ind_id
comp_ind_id
zone_ind_id
gear_ind_id
mgmt_cost_ind_id
res_cost_ind_id
discards_id
*/
#define ecoefft_ind 0
#define escale_ind 1
#define escaleB_ind 2
#define ethresh_ind 3
#define eindtype_ind 4

#define K_num_entry_indabc 5

#define igvp_id 0
#define irevland_id 1
#define irevenue_id 2
#define icost_id 3
#define icash_id 4
#define iinvest_id 5
#define icaputil_id 6
#define ileaseQ_id 7
#define isaleQ_id 8
#define iQtrade_id 9
#define icostton_id 10

#define K_econ_indicators 11

/* Econmodel types */
#define simple_func 0
#define dynamic_func 1
#define expect_func 2

#define add_funcs 0
#define mult_funcs 1

/* Economic functional response types */
#define simple_linear 0
#define piecewise_linear 1
#define asymptotic_curve 2
#define humped_curve 3

/* Economic quota types */
#define owned_id 0
#define leased_id 1
#define totalallowed_id 2
#define targetid_id 3
#define spmarg_profit_id 4
#define boatcatch_id 5
#define spmarg_rent_id 6
#define finalutility_id 7
#define spexpectcatch_id 8
#define cumboatcatch_id 9
#define quotaprice_id 10
#define over_id 11
#define permilease_id 12
#define permolease_id 13
#define templease_id 14
#define within_id 15				/* Flag indicating whether catch of a quota species is within 5% of fully taken */
#define spare2sell_id 16			/* Flag indicating whethre catch of quota species is <20% of quota so spare to sell */
#define oldcatch_id 17
#define oldquota_id 18
#define cummonthcatch_id 19
#define newleased_id 20				/* Quota leased in since last lease price calculation */
#define oldleased_id 21				/* So can track what is leased in since last lease price calculation */
#define cummonthbycatch_id 22
#define DVtriggered_id 23			/* Flag indicating whether the deemed values have kicked in for the species */
#define TAXtriggered_id 24			/* Flag indicating whether the taxes on overcatch have kicked in for the species */
#define deemed_value_id 25
#define spexpectvalue_id 26		/* Expected value per species so can do targetting based on value not catch */
#define K_num_sp_econ_prms 27

/* Black book ids */
#define expect_id 0
#define hist_id 1			// Starting values - for now only kept at original levels for SpatialBlackBook, may need to do this for BlackBook too
#define current_id 2
#define bycatch_id 3
#define updated_id 4		// As need to keep historical values for when recent records fail

#define K_num_BBook_prms 5

#define today_effort 12   // Entered at end of array after the monthly entries
#define calc_effort 13    // Entered at end of array after the monthly and current entries so can do calculations
#define new_today_effort 14   // Entered at end of array after the monthly entries so can update immediate effort allocation

#define K_num_effort_entries 15

/* Deemed values ID */
#define noDV_id 0
#define simpleDV_id 1
#define complexDV_id 2

/* Quota trade IDs */
#define amttrade_id 0
#define numtrade_id 1

/******* Ecological parameter IDs *******/

/* id numbers for parameters, groups and properties */
#define active_id 0
#define AgeClassSize_id 1
#define age_mat_id 2
#define	BHalpha_id 3
#define BHbeta_id 4
#define Bcov_juv_id 5
#define Bcov_ad_id 6
#define catcheater_id 7
#define ddepend_move_id 8
#define E1_id 9
#define E2_id 10
#define E3_id 11
#define flag_id 12
#define flagactive_id 13
#define flagdem_id 14
#define fisheater_id 15
#define flagrecruit_id 16
#define FDMort_id 17
#define FDG_id 18
#define FDL_id 19
#define FSBDR_id 20
#define FSP_id 21
#define habitat_dependent_id 22
#define hta_id 23
#define htb_id 24
#define KA_id 25
#define KB_id 26
#define Kcov_juv_id 27
#define Kcov_ad_id 28
#define KDENR_id 29
#define KDEP_id 30	/* Depth consumers can dig into, are found down to in the sediment */
#define KL_id 31
#define KLP_id 32	/* Lower prey selection size limit*/
#define KSPA_id 33
#define KST_id 34
#define KWSR_id 35
#define KWRR_id 36
#define KU_id 37
#define KUP_id 38	/* Upper prey selection size limit*/
#define Ktmp_id 39
#define log_mult_id 40
#define mL_id 41
#define mQ_id 42
#define PP_id 43
#define pR_id 44
#define recover_mult_id 45
#define recover_start_id 46
#define Speed_id 47
#define vla_id 48
#define vlb_id 49
#define predcase_id 50
#define mQ_T15_id 51
#define mL_T15_id 52
#define vla_T15_id 53
#define Time_Spawn_id 54
#define Recruit_Period_id 55
#define Recruit_Time_id 56
#define li_a_id 57
#define li_b_id 58
#define flagfish_id 59
#define access_thru_wc_id 60
#define	assess_flag_id 61
#define assess_bootstrap_id 62
#define assess_nat_mort_id 63
#define flag_prod_model_id 64
#define top_pcnt_id 65
#define bot_pcnt_id 66
#define flagtempsensitive_id 67
#define temp_influence_id 68
#define Ralpha_id 69
#define Rbeta_id 70
#define FDGDL_id 71
#define FDGDR_id 72
#define flagseperate_id 73
#define min_move_temp_id 75
#define max_move_temp_id 76
#define min_spawn_temp_id 77
#define max_spawn_temp_id 78
#define num_migrate_id 79
#define need_update_id 80
#define E4_id 81
#define PBscale_id 82
#define BBscale_id 83
#define flagq10eff_id 84
#define flaglocalrecruit_id 85
#define flagbearlive_id 86
#define flagmother_id 87
#define E1orig_id 88
#define E2orig_id 89
#define E3orig_id 90
#define E4orig_id 91
#define ismammal_id 92
#define isbird_id 93
#define isfish_id 94
#define isshark_id 95
#define isepiben_id 96
#define flagplankfish_id 97
#define numstock_id 98
#define stockstruct_type_id 99
#define hstockstruct_id 100
#define vstockstruct_id 101
#define basket_size_id 102
#define envforce_id 103
#define feed_while_spawn_id 104
#define spawn_period_id 105
#define jmL_id 106
#define jmQ_id 107
#define jmL_T15_id 108
#define jmQ_T15_id 109
#define tsrecruit_id 110
#define need_recupdate_id 111
#define need_matupdate_id 112
#define firstrecday_id 113
#define flagrecpeak_id 114
#define flagimpose_id 115
#define basketSP_id 116
#define tier_id 117
#define coType_id 118
#define isbiogenhab_id 119
#define Age50pcntV_id 120
#define Age95pcntV_id 121
#define regionalSP_id 122
#define co_sp_id 123
#define co_sp2_id 124
#define calcupdate_date_id 125
#define calcPerPredupdate_date_id 126
#define spawn_now_id 127
#define TACorig_id 128
#define BrefA_id 129
#define BrefB_id 130
#define BrefC_id 131
#define BrefD_id 132
#define Blim_id 133
#define primary_fishery_id 134			/* Main fishery targeting a group - for use in assessment code */
#define flagchannel_id 135
#define mindepth_id 136
#define maxdepth_id 137
#define homerangerad_id 138
#define rangeoverlap_id 139
#define spconcern_id 140
#define q10_id 141
#define min_li_mat_id 142
#define flagFonly_id 143
#define FrefA_id 144
#define use_lever_id 145
#define assessDataStream_id 146
#define min_move_salt_id 147
#define max_move_salt_id 148
#define min_spawn_salt_id 149
#define max_spawn_salt_id 150
#define min_O2_id 151
#define q10_method_id 153
#define q10_optimal_temp_id 154
#define q10_correction_id 155
#define jmL_scale_id 156
#define mL_scale_id 157
//#define size_scale_id 158
#define mStarve_id 159
#define flageat_id 160
#define tac_resetcount_id 161
#define tac_resetperiod_id 162
#define tac_resetnow_id 163
#define mL3_T15_id 164
#define mL3_id 165			//epiphyte biomass mortality rate
#define avgTcorr_id 166
#define num_dyn_cells_id 167
#define avgTemp_id 168
#define temp_coefftA_id 169
#define flagsensitive_id 170  // Parameters for response functions of physiology to
#define KN_pH_id 171
#define optimal_pH_id 172
#define pH_correction_id 173
#define pH_constA_id 174
#define pH_constB_id 175
#define pHsensitive_model_id 176
#define flagfecundsensitive_id 177
#define flagnutvaleffect_id 178
#define flagpredavaileffect_id 179
#define flagcontract_tol_id 180
#define contract_tol_id 181
#define Mdt_id 182
#define tot_prms 183 // total params

/* Scaling indices */
typedef enum {
	size_scale_id = 0,
	mum_scale_id,
	FSPB_scale_id,
	//E_scale_id,	/* not yet implemented */
	num_scaling_indicies
} SCALING_INDICES;
/******* Management model indices *******/

/* TAC handling indices */
#define target_day_id 0
#define endangered_day_id 1
#define triggered_scalar_id 2
#define endanger_is_trigger_id 3

/* TAC effort handling ids */
#define target_tac_id 0
#define endangered_tac_id 1
#define target_message_id 2
#define endangered_message_id 3

/* Regional TAC ids */
#define reg_tac_id 0
#define reg_catch_id 1

/* Management type ids */
#define no_adapt_mgmt 0
#define stock_adapt_mgmt 1
#define TAC_mgmt 2
#define basketTAC_mgmt 3
#define regionalTAC_mgmt 4
#define coTAC_mgmt 5
#define coBTAC_mgmt 6
#define RbasketTAC_mgmt 7
#define coBRTAC_mgmt 8
#define coBRTACtrans_mgmt 9
#define cumTACclosure_mgmt 10

/******* Sampling model indices *******/
/* Sampling and attribute id */
#define sample_id 0
#define attrib_id 1

/* Sampling and assessment random numbers */
#define startN_id 0
#define calcF_id 1
#define calcM_id 2
#define nrand_id 3

#define tass_id 0
#define tasseat_id 1

/* Assessment and fisheries data storage */
#define commerical_id 0
#define survey_id 1

/* Assessment output */
#define est_med_recruit_id 0
#define est_top_recruit_id 1
#define est_bot_recruit_id 2
#define est_med_prm2_id 3
#define est_top_prm2_id 4
#define est_bot_prm2_id 5
#define est_med_stock_id 6
#define est_top_stock_id 7
#define est_bot_stock_id 8
#define est_SS_id 9
#define est_FrefA_id 10
#define est_FrefC_id 11
#define est_Fcurr_id 12
#define est_M_id 13
#define est_Ccurr_id 14
#define est_Cslope_id 15
#define est_numyr_id 16
#define est_CPUEnow_id 17
#define est_CPUEstart_id 18
#define est_balpha_id 19
#define est_bbeta_id 20
#define est_trend_id 21

#define K_num_assess_prms 22

/* Assessment estimates */
#define est_r_id 0
#define est_K_id 1
#define est_B0_id 2
#define est_p_id 3
#define est_B_id 4
#define est_I_id 5
#define est_q_id 6
#define est_msy_id 7

#define num_est_prm 8

/* Assessment types */
#define no_assess 0
#define schafer_model 1
#define VPA_model 2
#define MSVPA_model 3
#define CAB_model 4
#define CAB_mimic 5
#define qlinear_regress 6
#define CPUE_linear_regress 7

/* Error types */
#define uniform_err 0
#define normal_err 1
#define lognorm_err 2

/* Sample types */
#define samplestock_id 0
#define samplecatch_id 1
#define samplediscard_id 2

/* Assessment selectivity curve types */
#define const_q 0
#define logistic_q 1
#define normal_q 2
#define lognorm_q 3
#define gamma_q 4

/* Vertebrate data characteristics */
#define bstruct_id 0
#define bres_id 1
#define bstocknums_id 2
#define bcatchnums_id 3
#define bprod_id 4
#define beat_id 5
#define bdiscards_id 6

/* Stock characteristics */
#define sbiomass_id 0
#define sstocknums_id 1
#define scatchnums_id 2
#define sprod_id 3
#define seat_id 4
#define sdiscardnums_id 5
#define stotcatch_id 6
#define stoteffort_id 7
#define sdiscards_id 8
#define ssizemat_id 9
#define scondn_id 10

/* Individ characteristics */
#define iweight_id 0
#define istocknums_id 1
#define icatchnums_id 2
#define ibiomass_id 3
#define idiscards_id 4
#define iq_id 5
#define icondn_id 6

#define K_num_individ_char 7

/* Fishery characteristics */
#define fcatch_id 0
#define feffort_id 1
#define fdiscards_id 2

/* Size characteristics */
#define sizeweight_id 0
#define sizestocknums_id 1
#define sizecatchnums_id 2
#define sizediscardnums_id 3
#define sizeselectnums_id 4

/* Total numbers characteristics */
#define totstocknums_id 1
#define totcatchnums_id 2
#define totdiscardnums_id 3
#define totselectnums_id 4

/* Network characteristics */
#define netwk_cons_id 0
#define netwk_prod_id 1
#define netwk_biom_id 2
#define netwk_ex_id 3
#define netwk_resp_id 4
#define netwk_flow_det_id 5
#define netwk_pprod_id 6
#define netwk_imm_req_id 7

#define K_netwk_properties 8

/* For phys[id][box][record_in_time]
property                 id
water column depth        0
sediment depth            1
salinity                  2
light in water column     3
light at sediment surface 4
oxygen in sediment        5
don in water column       6
din in water column       7
volume                    8
*/

#define wc_depth_id 0
#define sed_depth_id 1
#define salinity_id 2
#define light_wc_id 3
#define light_sed_id 4
#define o2_sed_id 5
#define o2_wc_id 6
#define TSS_id 7
#define don_wc_id 8
#define din_wc_id 9
#define vol_id 10
#define temperature_id 11
#define num_sampled_phy_id 12

/******* Time series ids *******/
#define interpolate_id 0
#define exact_id 1

/**********************************************************************
Performance Measure Ids
*/
#define PDratio_id 0
#define FPFVratio_id 1
#define DivCount_id 2
#define InfEpi_id 3
#define BSSslope_id 4
#define coverindx_id 5

#define K_num_ecol_indx 6

#define mgmtstability_id 0
#define mgmtaccess_id 1
#define mgmtcost_id 2
#define frstindx_id 3

#define K_num_manage_indx 4

#define avg_sze_id 0
#define tot_land_id 1
#define tot_num_caught_id 2
#define tot_trash_id 3
#define	gearchange_id 4
#define	discardchange_id 5
#define tepkill_id 6
#define habkill_id 7
#define tot_dayfishing_id 8
#define overallcpue_id 9
#define sociallike_id 10
#define realconflict_id 11
#define sp_comp_id 12

#define checkdone_id 13
#define K_num_harvest_indx 14

#define fleetnum_id 0
#define fleet_switch_id 1
#define avgboatsze_id 2
#define overallrent_id 3
#define GrossVal_id 4
#define SubfleetCash_id 5
#define LeaseVal_id 6
#define InvestReturn_id 7
#define RevPerT_id 8
#define TradeExtent_id 9
#define RevPerEffort_id 10
#define GrossTax_id 11
#define GrossDV_id 12

#define K_num_econ_indx 13

#define portwgt_id 0
#define portpop_id 1

#define K_num_port_indx 2


//extern struct atAssessStructure;

/**
 * Fisheries time series structure
 */
typedef struct
{
    double     x;            /**< Location x coordinate */
    double     y;            /**< Location y coordinate */
    int		   b;            /**< Box time series centred in */
	TimeSeries ts;           /**< Time series of data for fisheries data in this box */
} FisheryTimeSeries;

/**
The diagnostic information structure - kept separate from DiagInfo and
EpiInfo in case of future development needs where attributes may diverge
*/
typedef struct
{
    int    n;                   /**< epi variable number */

	/**@name
	 *  These values are read and written by readBMEpiInfo() and
     *	writeBMEpiInfo()
	 */
	//@{
    char   name[BMSLEN];     /**< name of epi netCDF variable */
    char   units[BMSLEN];    /**< Units */
    char   long_name[BMSLEN]; /**< Descriptive name */
	int    dtype;			 /**< flag to indicate whether fisheries or general data type */
	int    sumtype;			 /**< flag to indicate whether summary data type */
	int    flagid;		     /**< flag indicating whether to process diagnostic or not */
	//@}

} DiagInfo;

/*******************************************************************//**
The fisheries information structure - kept separate from FstatInfo and
EpiInfo in case of future development needs where attributes may diverge
*********************************************************************/
typedef struct
{
    int    n;                   /**< fstat variable number */

    /**@name
	 * These values are read and written by readBMEpiInfo() and
     * writeBMEpiInfo()
     */
	/*@{*/
    char   name[BMSLEN];     /**< name of epi netCDF variable */
    char   units[BMSLEN];    /**< Units */
    char   long_name[BMSLEN]; /**< Descriptive name */
	int    dtype;			 /**< flag to indicate whether fisheries or general data type */
	int    sumtype;			 /**< flag to indicate whether summary data type */
	int    flagid;		     /**< flag indicating whether to process diagnostic or not */
	/*@}*/

} FstatInfo;

/*******************************************************************//**
The epibenthos information structure
*********************************************************************/
typedef struct
{
    int    n;                   /**< epi variable number */

    /**@name
	 *
	 *		These values are read and written by readBMEpiInfo() and
     *		writeBMEpiInfo()
	 *
     */
	/*@{*/
    char   name[BMSLEN];     /**< name of epi netCDF variable */
    char   units[BMSLEN];    /**< Units */
    char   long_name[BMSLEN]; /**< Descriptive name */
	int    dtype;			 /**< flag to indicate whether fisheries or general data type */
	int    sumtype;			 /**< flag to indicate whether summary data type */
	int    flagid;		     /**< flag indicating whether sensitive group is active */
	/*@}*/

} EpiInfo;


/*******************************************************************//**
\struct The tracer information structure
*********************************************************************/
typedef struct
{
    int    n;                   /**< tracer number */
	/**@name
	 * These values are read and written by readBMEpiInfo() and
     * writeBMEpiInfo()
     */
	/*@{*/
    char   name[BMSLEN];     /**< Name of tracer netCDF variable */
    char   units[BMSLEN];    /**< Units for tracer */
    char   long_name[BMSLEN]; /**< Descriptive name for tracer */
	int  dtype;				 /**< flag to indicate whether fisheries or general data type */
	int  sumtype;		     /**< flag to indicate whether summary data type */
    int  inwc;	             /**< flag => exists in water, in water column */
    int  insed;	             /**< flag => exists in sediments, in sediment layer */
    double decay;	     /**< Decay rate */
    int  dissol;	     /**< flag => dissolved */
    int  partic;	     /**< flag => particulate */
	int  flagid;		 /**< flag indicating whether sensitive group is active */
	/*@}*/

    /**@name
	 * The following values are only applicable to particulate
     * tracers (those which have the partic flag set)
     */
	/*@{*/
    int  passive;		 /**< flag indicating whether group is active or passive with
							regard to advection and movement with currents
							(1=passively advected, 2=actively move without advection) */
	double svel;	     /**< Settling velocity */
    double xvel;	     /**< Extra "settling" velocity due to migration or
							nutrient limitation (from ERSEM formulations) */
    double psize;            /**< Particle size */
    double b_dens;           /**< Particle bulk density */
    double i_conc;           /**< Initial deposit concentration */
    double f_conc;           /**< Compacted deposit concentration */

    double fillValue;
	/*@}*/
} TracerInfo;

/*******************************************************************//**
Export set-up for linking to other models - EwE for start
********************************************************************/
typedef struct
{
	int numrows;		/**< Number of rows of external model the box overlaps */
	int numcols;		/**< Number of cols of external model the box overlaps */

	int *rows;			/**< Array of external model row ids that the box overlaps */
	int *cols;			/**< Array of external model col ids that the box overlaps */

	double **bcellarea;	/**< Area of overlap between the external model cell and Atlantis box */

} ExportInfo;

/*****************************************************************
 * Home range data structure - to be hung off boxes data structure
 *****************************************************************/
typedef struct
{
    int        n;         /**< Number of homeranges */
	int        *ids;      /**< ID of homeranges in the box */
	double     **rangenum; /**< Numbers of cohort j in home range i */
	double     *rangewgt; /**< Weighting contribution of this box in home range i */

} HomeRange;


/*******************************************************************//**
The sediment model structure

Note that for any arrays here which have vertical
extent, vertical indices (k values) start with 0 at the
layer closest to the water (uppermost layer).
*********************************************************************/
typedef struct
{
    int      nz;            /**< Max number of sediment layers */
    double   maxdz;         /**< Maximum uncompacted layer thickness */
    double   mindz;         /**< Minimum layer thickness */
    int       ntr;			/**< number of tracers */

    /**@name
	 * These values may change during a run, and are read
     * and written by readBMphysData() and writeBMphysData()
     * and readBMTracerData() and writeBMTracerData().
     */
	/*@{*/
    int      topk;			/**< Index of first non-empty layer */
    double   biodepth;		/**< Max depth for biological activity */
	double   detdepth;		/**< Max depth for detritus (changes with time) */
	double	 oxdepth;		/**< Oxygen horizon (changes with time) */
	double   biodens;		/**< Measure of biological activity (animals
								* per square metre?) */
	double	 irrigenh;		/**< Scalar of biological activity enhancement
								due to the actions of infaunal species. */
	double	 turbenh;		/**< Scalar of biological activity enhancement
								due to the actions of infaunal species. */
	FPTYPE   *volume;		/**< layer volumes */
	FPTYPE   *eflux;		/**< net horizontal exchange for the layer */
	FPTYPE   *vflux;		/**< net vertical exchange for the layer */
	FPTYPE   *hdsource;		/**< number of boxes feeding each layer */
	FPTYPE   *hdsink;		/**< number of boxes fed by each layer */
	FPTYPE   *dz;			/**< Layer thicknesses */
	double   *gridz;		/**< Layer interface z-coords, referenced
								* to the bottom of the water column and
								* progressing downwards.
								*/
    double   *cellz;	   /**< Layer centre z-coords, referenced
								* as for gridz above
								*/
    double   *filltime;    /**< Time layer became full */
    double   *css;         /**< Critical shear stress */
    double   *er;          /**< Erosion rate constant (ms-1) */
    FPTYPE   *porosity;    /**< Porosity (fraction by volume which is water) */
    double   *dissol_kz;   /**< diffusion cfft for dissolved things */
    double   *partic_kz;   /**< diffusion cfft for particulate things */
    FPTYPE   **tr;         /**< tracer values */
	FPTYPE   *fisheries;   /**< Fisheries statistics */
	/*@}*/
} SedModel;


/* Box types */
#define  INTERNAL   (0)
#define  BOUNDARY   (1)
/*******************************************************************//**
The box structure

The model has a number of boxes - they are defined by the model input files.
Each box has a number of layers including water column layers and sediment layers.
The number of water column layers is constant across all boxes ( ? i think )
but the number of sediment layers varies from box to box depending on the model
input parameters.


Not sure what the faces are ? Are these the faces of each box?


Note that for any arrays in the box which have vertical
extent, vertical indices (k values) start with 0 at the
deepest layer.
*********************************************************************/

typedef struct
{

    int       n;	       /**< box number (starts at 0) */
    int       type;        /**< box type (boundary or internal */
	int		  edge_type;   /**< switch to show whether boundary box is standard,
							  absorptive or relfective */
    int       nz;	       /**< number of water column layers */
	int		  numlayers;   /**< number of water column layers for print out */
    int       ntr;	       /**< number of tracers */

    /**@name
	 * These values don't change during a run, and are read
     * and written by readBoxGeom() and writeBoxGeom()
     */
	/*@{*/
    char      label[BMSLEN]; /**< box label */
    dpoint    inside;	    /**< a point inside the box */
    int       nconn;	    /**< number of connections (number of
							   entries in iface and ibox below) */
    int      *iface;  	/**< array of open face indices */
    int      *ibox;    	/**< array of neighbour box indices
						   (same order as iface) */
    double    botz;		/**< z-coord of bottom (-depth) */
	double    current_botz;  /**< Current bottom depth )only differs
							      to botz if tidal */
    double   *gridz;	/**< nominal layer interface z-coords (nz+1
						   values - includes eta) */
    double   *cellz;	/**< nominal layer centre z-coords */
    polyline *bnd;	    /**< boundary of box */
    double    area;	    /**< area of box */
	double    horizmix; /**< horiz mixing rate for that box */
	double    vertmix;  /**< vertical mixing rate for that box */
	/*@}*/
    /**@name
	 * These values may change during a run, and are read
     * and written by readBMTracerData() and writeBMTracerData(),
     * readBMphysData() and writeBMphysData().
     */
	/*@{*/
    FPTYPE   *volume;	    /**< volume of box layers */
    FPTYPE   *eflux;	    /**< net horizontal exchange for the layer */
    FPTYPE   *vflux;	    /**< net vertical exchange for the layer */
    FPTYPE   *hdsource;     /**< number of boxes feeding each layer */
	FPTYPE   *hdsink;       /**< number opf boxes fed by each layer */
    FPTYPE   *dz;			/**< thickness of box layers */
    double   *kz;			/**< diffusion cfft at layer interfaces */
    FPTYPE  **tr;			/**< tracer values for each layer - note
								that this array is allocated so
								that value for tracer n for layer k
								is tr[k][n] */
    SedModel  sm;			/**< Sediment model for this box - see
								SedModel structure above for details */
    FPTYPE   *epi;			/**< Epibenthos variables - these
								are a special compartment in each
								box where the sediment surface biology
								 happens! */
    FPTYPE   *diagnost;		/**< Diagnostic outputs - this where growth
								and mortality values are stored */
    FPTYPE   *fishstat;		/**< Fisheries statistics - this is where
								the fisheries catch, effort and observer
								data is stored */
	FPTYPE ***vert_vdistrib; /**< distribution of vertebrates per box
									- so can condition time series of catch */

	double erosion_rate;	/**< Erosion rate (m s-1) */
    double swr;             /**< Short-wave radiation input */
	double stress;			/**< Bottom stress input*/
	double reef;            /**< Percent rocky bottom */
    double soft;            /**< Percent soft sediments */
    double flat;            /**< Percent flat sediments */
    double canyon;          /**< Percentage area made up by canyons */
	double eddy;			/**< Strength of eddy in the box */
	double bottNH;			/**< Original bottom NH for use in resetting flux through open bottom boundary
							   layer in open ocean boxes */
	double bottNO;			/**< Original bottom NO for use in resetting flux through open bottom boundary
							   layer in open ocean boxes */
	double bottSi;			/**< Original bottom Si for use in resetting flux through open bottom boundary
							   layer in open ocean boxes */
	double bottFe;			/**< Original bottom Fe for use in resetting flux through open bottom boundary
							   layer in open ocean boxes */

	int    zone;            /**< Fishing zone the box is in */

	double  prop_light_time;  /**< proportion of the time step that is daylight in this box */

	HomeRange    *HomeRangeInfo;  /**< Information on home ranges for groups in this box */
	/*@}*/

	ExportInfo *export;   /**< Export structure for linking to other models like EwE */

	/**@name
	 * pH related, so can modify behaviour based on pH changes.
	 * Note current value in the layer is stored in pH_i tracer
	 */
	/*@{*/
	double *pH_change;
	double *last_pH;

	/*@}*/

} Box;


/*******************************************************************//**
The face structure. The face geometry is defined by the two points
p1 and p2. The positive direction for fluxes etc is defined
to be to the right when looking from p1 to p2. I'm not sure whether
this is compatible with John Hunters definition or not.
*********************************************************************/
typedef struct
{
    /**@name
	 * These values don't change during a run, and are read
     * and written by readFaceGeom() and writeFaceGeom()
     */
	/*{@*/
    int         n;			/**< face number (starts at 0) */
    dpoint      p1;			/**< first point coordinates */
    dpoint      p2;			/**< second point coordinates */
    double	len;			/**< length of face */
    double      cos;	    /**< cos angle from face normal to x-axis */
    double      sin;	    /**< sin angle from face normal to x-axis */
    int         ibl;	    /**< index of box to left */
    int         ibr;	    /**< index of box to right */
	/*@}*/
} Face;


/*******************************************************************//**
The hydrodynamic model data input structure
*********************************************************************/
typedef struct
{
    /**@name
	 * Input file management
	 */
	/*@{*/
    char **fname;          /**< List of file names */
    int nfiles;            /**< Number of input files */
    int curfile;           /**< Index of currently used file */
	/*@}*/

    /**@name
	 * Time variables
	 */
	/*@{*/
    double t;              /* Hydrodynamic time (as obtained from
							* hydrodynamic model - this may get
							* used to access other forcing files
							*/
    char t_units[BMSLEN];  /**< Hydrodynamic time units */
    double dt;             /**< Hydrodynamic time step */
    double tleft;          /**< Time left in this hydrodynamic time
							* step.
							*/
	/*@}*/

    /**@name
	 * Data buffers - these hold data for possibly several time steps
	 */
	/*@{*/
    double *tbuf;          /**< Buffer for time values */
    FPTYPE  ****ebuf;      /**< Buffer for cell exchange data */
    int     ****bbuf;      /**< Buffer for cell exchange b indices */
    int     ****kbuf;      /**< Buffer for cell exchange k indices */
	/*@}*/

    /**@name
	 * Info used for accessing buffers
	 */
	/*@{*/
    long        nbuf;       /**< Number of time steps in buffers */
    long        bufstart;   /**< First time step in buffers */
    long        bufend;     /**< Last time step in buffers */
    long        nextrec;    /**< Next record to be used */
	/*@}*/

    /**@name
	 * Info about input file
	 */
	/*@{*/
    int         fid;        /**< netCDF id for input file */
    int         t_did;      /**< t dimension id */
    int         b_did;      /**< b dimension id */
    int         z_did;      /**< z dimension id */
    int         d_did;      /**< dest dimension id */
    int         t_vid;      /**< time variable id */
    int         e_vid;      /**< exchange variable id */
    int         b_vid;      /**< dest_b variable id */
    int         k_vid;      /**< dest_k variable id */
    long        nstep;      /**< Number of time steps in file */
    long        dsize;      /**< size of dest dimension */
	/*@}*/

    /**@name
	 * Pointers to input data for 1 time step - these
     * will be set to point to data for one time step
     * contained in the input buffers above
     */
	/*@{*/
    FPTYPE   ***exch;       /**< Buffer for cell exchange data */
    int      ***b;          /**< Buffer for cell exchange b indices */
    int      ***k;          /**< Buffer for cell exchange k indices */
	/*@}*/

} HydroData;


/*******************************************************************//**
The temperature and salinity data input structure
*********************************************************************/
typedef struct
{
    /**@name
	 * Input file management
	 */
	/*@{*/
	int 	ntempFiles;
	int 	nsaltFiles;
    char **tempfname; /**< Temperature file names */
    char **saltfname; /**< Temperature file names */
    int curTempFile;           /**< Index of currently used temperature file */
    int curSaltFile;           /**< Index of currently used salnity file */
	/*@}*/

    /**@name
	 * Time variables
	 */
	/*@{*/
    double tt;			    /**< Temperature time */
    char tt_units[BMSLEN];  /**< Temperature time units */
    double tdt;             /**< Temperature time step */
    double ttleft;          /**< Time left in this Temperature time step.*/
	/*@}*/

    /**@name
	 * Time variables
	 */
	/*@{*/
    double st;			    /**< Salinity time */
    char st_units[BMSLEN];  /**< Salinity time units */
    double sdt;             /**< Salinity time step */
    double stleft;          /**< Time left in this Salinity time step.*/
	/*@}*/

	/**@name
	 * Data buffers - these hold data for possibly several time steps
	 */
	/*@{*/
    double *ttbuf;         /**< Buffer for temperature time values */
    FPTYPE  ***tempbuf;    /**< Buffer for cell exchange data */
    double *stbuf;         /**< Buffer for salinity time values */
    FPTYPE  ***saltbuf;    /**< Buffer for cell exchange b indices */
	/*@}*/

    /**@name
	 * <br><b>Info used for accessing temperature buffers </b>
	 */
	/*@{*/
    long        tnbuf;      /**< Number of time steps in buffers */
    long        tbufstart;  /**< First time step in buffers */
    long        tbufend;    /**< Last time step in buffers */
    long        tnextrec;   /**< Next record to be used */
	/*@}*/

	/**@name
	 * Info used for accessing salinity buffers
	 */
	/*@{*/
    long        snbuf;      /**< Number of time steps in buffers */
    long        sbufstart;  /**< First time step in buffers */
    long        sbufend;    /**< Last time step in buffers */
    long        snextrec;   /**< Next record to be used */
	/*@}*/

    /**@name
	 * Info about input file
	 */
	/*@{*/
    int         tempfid;    /**< netCDF id for temperature input file */
    int         saltfid;    /**< netCDF id for salt input file */
    int         tt_did;     /**< t dimension id for temperature input file */
    int         tb_did;     /**< b dimension id for temperature input file */
    int         tz_did;     /**< z dimension id for temperature input file */
    int         st_did;     /**< t dimension id for salinity input file */
    int         sb_did;     /**< b dimension id for salinity input file */
    int         sz_did;     /**< z dimension id for salinity input file */
    int         tt_vid;     /**< temperature time variable id */
    int         temp_vid;   /**< temperature variable id */
    int         st_vid;     /**< salt time variable id */
    int         salt_vid;   /**< salinity variable id */
    long        tnstep;     /**< Number of time steps in temperature file */
    long        snstep;     /**< Number of time steps in salinity file */
	/*@}*/

    /**@name
	 * Pointers to input data for 1 time step - these
     * will be set to point to data for one time step
     * contained in the input buffers above
     */
	/*@{*/
    FPTYPE   **degC;       /**< Buffer for temperature data */
	FPTYPE   **ppt;        /**< Buffer for salinity data */
	/*@}*/

} TempSaltData;

/*******************************************************************//**
The Box Model structure
*********************************************************************/
typedef struct
{
    /**Description of this model */
    char        title[BMSLEN];

    /** Command line arguments/parameter file names */
    char        params[6*BMSLEN];

    /**@Logging */
    char logFileName[100];
    int logFileIndex;
    FILE *logFile;

	/**@name
	 * Flags indicating which libraries are in active use - biology and physics are
	 * always assumed to be in use
	 */
	/*@{*/
	int		flagecon_on;			 /**< flag indicating economics in use */
	int		flag_fisheries_on;		 /**< flag indicating fisheries active */
	/*@}*/

	int		flagasta;  /**< flag to reverse a bug fix so Asta's long runs self consistent */

    /**@name
	 * I/O file info for this model
	 */
	/*@{*/
    char	ncIfname[BMSLEN];        /**< tracer input file name */
    int        	ncIfdump;            /**< tracer input file dump - dump indicates where in input file to start*/
    char	geomIfname[BMSLEN];      /**< geometry input file name */
    char	ncOfname[BMSLEN];        /**< tracer output file name */
    char	ncOFishfname[BMSLEN];    /**< fisheries output file name */
    char	ncOSumfname[BMSLEN];     /**< fisheries output file name */
    char	ncOPCfname[BMSLEN];      /**< growth and consumption output file name */
	char	ncODetFishfname[BMSLEN]; /**< detailed fisheries data output file name */
	char    ncIDfname[BMSLEN];		 /**< diagnostics input file name */
    char    ncIDfsname[BMSLEN];		 /**< fisheries statistics input file name */
    int         ncOfdump;            /**< number of next output dump for biological and physics data */
    int         ncOfishdump;         /**< number of next output dump for fisheries data */
    int         ncOsumdump;          /**< number of next output dump for summary data */
    int         ncOpcdump;           /**< number of next output dump for growth/consumption data */
    int         ncOdetfishdump;      /**< number of next output dump for detailed fisheries data */
    int         ncOfid;              /**< netCDF id for general output file */
    int         ncOfishfid;          /**< netCDF id for fisheries output file */
    int         ncOsumfid;           /**< netCDF id for summary output file */
    int         ncOpcfid;            /**< netCDF id for growth/consumption output file */
    int         ncOdetfishfid;       /**< netCDF id for detailed fisheries output file */
    char	runprmIfname[BMSLEN];    /**< run parameter file */
    char	physprmIfname[BMSLEN];   /**< physics parameter file */
    char	bioprmIfname[BMSLEN];    /**< biology parameter file */
	char    fishprmIfname[BMSLEN];   /**< fisheries parameter file */
	char    assessprmIfname[BMSLEN]; /**< assessment model parameter file */
    char    forceIfname[BMSLEN];     /**< forcing file */
	char    econprmIfname[BMSLEN];   /**< economics model parameter file */
	char    functionGroupIfname[BMSLEN];   /**< functional group parameter file */
	char    CLAMLinkageprmIfname[BMSLEN];   /**< The parameter file for the CLAM linkage code */
	char	destFolder[BMSLEN];			/**< Destination folder */
	double  clamDay;

	char    startfname[BMSLEN];		 /**< output base name - readin from command line and
									    stored here so can create other files with this
										as start/basis */
	/*@}*/

    /**@name
	 * Geometry data for this model
	 */
	/*@{*/
    int         nbox;	    /**< number of boxes */
	int         nboundary;  /**< number of boundary boxes */
    int         nface;	    /**< number of open faces */
    int         wcnz;	    /**< number of layers in water column */
    int         sednz;	    /**< max number of layers in sediment */
	int         first_box;  /**< index of first box (starting from zero and ascending) that is a
							   non-boundary box */

	int			top_layer;  /* top layer of first box */
	int         last_box;   /* index of last box that is a non-boundary box */
	double      maxwcbotz;  /* depth at which water column becomes open lower boundary  (if not hit bottom yet) */
    double      maxseddz;   /* Max thickness for any sediment layer */
    double      minseddz;   /* Min thickness for any sediment layer */
    double      max_erosion;/* Max erosion thickness per timestep */
    polyline    *bnd;	    /* boundary of the model */
    Box         *boxes;	    /* array of boxes */
    Face        *faces;	    /* array of open faces */
    MapProjection *projection; /* Information about the model projection */

    /* Run parameters */
    double      tstop;      /* stop time */
    double      toutstart;  /* output start time */
    double      toutinc;    /* output time increment for biological and physical data */
    double      toutfinc;   /* output time increment for fisheries data */
    double      dt;         /* time step */
	double      tburnday;	/* day of run where burn-in conditions relaxed */

    /* Physical  parameters */
	int       tidal;	  /* Whether model tidal or not - based on dt used (if dr < 43200) */
	int		  max_nconn;  /* Maximum number of connections for any one box in the model domain */
	double    *hc;        /* Concentrations to diffuse */
	double    *hk;        /* Diffusion coefficients */
	double    *hx;        /* X-coordinates of boxes diffusing */

    double a_wc;            /* Water column diffusion scheme */
    double a_sed;           /* Sediment diffusion scheme */
    double wc_kz;           /* Water column mixing cfft PILOT MODEL */
    double resusp;          /* Resuspension rate PILOT MODEL */
    double wc_dz_tol;       /* Fractional dz change allowed in water column */

	/* Vertical mixing rate due to upwelling */
	double mix_injection;   /* Upwelling injection (mixing) rate; */
	double mix_season_kz;   /* Winter increase in mixing rate (due to mixed-layer breakdown) */
	double mix_deep_depth;  /* Depth counted as deep ocean, boxes deeper than this will get deep ocean mixing */
	int    mix_deep;		/* Flag indicating whether deep ocean mixing turned on */
    /* Bio-irrigation rates */
    double bi_dissol_kz;    /* Dissolved diffusion cfft */
    double bi_exchange;     /* Exchange rate */
    double bi_injection;    /* Injection rate */
    /* Bio-turbation rates */
    double bt_partic_kz;    /* Particulate diffusion cfft */
	double bt_exchange;		/* Exchange rate */
	double bt_expulsion;	/* Expulsion rate */
	/* Profile of activity in sediments */

    char   biosedprofile;
	char   biooxprofile;    /** Oxygen profile */
	/*@}*/

	int	   constrain_wc;	/**< Switch to show whether water column depth is constrained */
	int	   injection;		/**< Point source switch */
	int	   atmospherics;	/**< Atmospheric exchange switch */
	int	   settling;		/**< Settling switch */
	int	   bioirrigation;	/**< Bioirrigation switch */
	int	   bioturbation;	/**< Bioturbation switch */
	int    resuspension;	/**< Resuspension switch */
	int    horiz_diffusion;	/**< Horizontal diffusion switch */
	int    vert_diffusion;	/**< Vertical diffusion switch */
	int    vert_mix;		/**< Forced vertical mixing switch */
	int    advect_diffusion;/**< Transport model (advection diffusion) switch */
	int    decay_wc;		/**< Decay in watercolumn switch */
	int    decay_sed;		/**< Decay in sediments switch */
	double decay_sed_scale;	/**< Decay in sediments scalar */
	int    scale_transport;	/**< Scale transports switch */
	double prcnt_exchange;	/**< Constant scalar for exchanges */
	double ka_exchange;		/**< Conefficient of area dependent scaling for exchanges */
    int    cascade_flows;	/**< Cascading flows switch */
	double width;			/**< Distance across the model domain in metres */
	double baseline_temp;	/**< Base temperature of the model */
	double temp_amplitude;	/**< Amplitude of temperature variation in the model */
	double **eddy_seasonal;	/**< Eddy arrays */

	int	   supplied_stress;  /**< Flag showing whether stress values must be read from
							   time series file or supplied in initial conditions netcdf file */
	double min_channel_depth; /**< Minimum channel depth when still counted as flowing vs dry (as tidally emptied) */

	/**@name
	 * Run Time variables
	 */
	/*@{*/
    double  tstart;           /**< model start time */
    double  t;                /**< current model time */
    double  tout;             /**< next output time for biological and physical data */
	double  tfishout;         /**< next output time for fisheries data */
	double  tsumout;          /**< period between fish stock state output */
	double  tsumoutnext;      /**< next stock summary output time */
	int     fishout;		  /**< switch indicating if fisheries data output necessary
								on = 1, off = 0
							  */
    char    t_units[BMSLEN];  /**< time units */
    long    nt;               /**< Number of time steps taken so far */
	int	    flagreusefile;    /**< flag indicating whether want to reuse existing output
							     file (i.e. whether want to append on the end of it
								 no = 0, yes = 1, replace = 2
								 */
	int		coming_to_end;	  /**< Counter to keep track of whether ending the program so need
							     print out in case of chaining */
	/*@}*/

	/**@name
	 * Model Time variables
	 */
	/*@{*/
    double  dayt;           /**< current model time (day since start of run) */
    double  predayt;        /**< last day in model time */
    double  HowFar;			/**< relative spot in current quarter */
	int     TofY;           /**< day in the year (assumes 365 days in a year) */
	int		MofY;			/**< month of the year (assumes 13 lunar months) */
	int     DofM;		    /**< day of the month (assumes 30 days per month and any days lost
							   = fairly universal rest days like Christmas) */
	int		lastMofY;		/**< last month of the year (i.e. previous to this month) */
	int		newmonth;		/**< flag indicating new month has ticked over */
	int     DofW;		    /**< day of the week */
	int		newweek;		/**< flag indicating new week has ticked over */
	int     QofY;		    /**< quarter in the year (0-3) */
	int     NextQofY;		/**< next quarter in the year (0-3) */
	int     DofQ;		    /**< day of the quarter */
	int		BiM;			/**< bimonthly period of the year */
	int		LastBiM;		/**< previous bimonthly period of the year */
	int     flagday;        /**< flag identifying whether day or night: 0 = night, 1 = day */
	int		thisyear;		/**< year in model time */

	/*@}*/

	/**@name
	 * Model debugging aids and diagnostic flags
	 */
	/*@{*/
	int		flag_skip_biol;	/**< Flag indicating biology to be skipped while decoding physics or fisheries fast */
	int		flag_skip_phys;	/**< Flag indicating physics to be skipped while decoding ecology or fisheries fast */
	int		debug;			/**< Flag enabling lots of debugging output code
								- different values of this flag indicate different debuging options.*/
	int		debug_it;		/**< Flag checking for adaptive timestep bottlenecks */
	int     flagannual_Mest; /**< Flag checking whether mortality per predator outputs only annually
							      - its useful to do it less than annually if calibrating */
	int		fishmove;		/**< Flag turning fish movement on/off */
	int		which_fleet;	/**< Flag indicating which fleet to track fluxes for */
	int		which_check;	/**< Flag indicating which group to track fluxes for */
	int	    move_check;		/**< Flag indicating whether checking movement calculations */
	int		checkNH;		/**< Flag indicating want diagnostic output for NH */
	int		checkDL;		/**< Flag indicating want diagnostic output for DL */
	int		checkDR;		/**< Flag indicating want diagnostic output for DR */
	int		checkbox;		/**< Current box of interest for printout */
	int		checkbiom;		/**< Flag indicating whether want diagnostic biomass output */
	double	checkstart;		/**< Start writing output as of this day */
	double	checkstop;		/**< Stop writing output as of this day */
	double	***DebugInfo;	/**< Array to store debug variable term values */
	double **DebugFluxInfo; /**< Array to store debug flux values */
	/*@{*/

	/**@name
	 * Tracer info and data storage
	 */
	/*@{*/
    int         ntracer;    /**< number of tracers */
    TracerInfo *tinfo;      /**< array of tracer info */
    FPTYPE   ***wctr;       /**< water column values */
    FPTYPE   ***sedtr;      /**< sediment values */
    int         waterid;    /**< index of water tracer variable */
	int		 flagscaleinit; /**< flag indicating whether or not need
								to scale initial conditions using init_scalar */
	double   *init_scalar;  /**< scalar for vertebrate initial densities.
								Only for use in emergencies (should really
								redo cdf file with correct values) */
	char **spSTRNAME;		/**< Array of species long names (for dtrong search
								when rescaling inital conditions using init_scalar) */
	/*@{*/

    /**@name
	 * Epibenthos info and data storage
	 */
	/*@{*/
    int         nepi;       /**< number of epibenthos variables */
    EpiInfo    *einfo;      /**< array of epibenthos variable info */
    FPTYPE    **epi;        /**< epibenthos values */
	/*@}*/

    /**@name
	 * Diagnostic info and data storage
	 */
	/*@{*/
    int         ndiag;      /**< number of diagnostic variables */
    DiagInfo    *dinfo;     /**< array of diagnostic variable info */
    FPTYPE    **diagnost;   /**< diagnostic values */
	/*@}*/

    /**@name
	 * Fisheries statistics info and data storage
	 */
	/*@{*/
    int         nfstat;     /**< number of fisheries statistics variables */
    FstatInfo   *finfo;     /**< array of fisheries statistics variable info */
    FPTYPE    **fishstat;   /**< fisheries statistics and data values */
	/*@}*/

    /**@name
	 * Physical data storage
	 */
	/*@{*/
    FPTYPE    **nom_dz;     /**< Nominal cell thicknesses */
    FPTYPE    **dz;         /**< Time varying cell thicknesses */
    FPTYPE    **vol;        /**< Cell volumes */
    FPTYPE    **por;        /**< Porosity */
	FPTYPE    **hddrain;    /**< Hydrodynamicc exchanges (transports) sources */
	FPTYPE    **hdpool;     /**< Hydrodynamicc exchanges (transports) sinks */
	FPTYPE    **efluxes;	/**< Hydrodynamic exchanges (transports) net horizontal exchange */
	FPTYPE    **vfluxes;	/**< Hydrodynamic exchanges (transports) net vertical exchange */
	atPhysicsStructure *atPhysicsModule;
	/*@}*/

    /**@name
	 * Point source/sink list and constants
	 */
	/*@{*/
    int    npss;            	/**< Number of point source/sinks */
    PointSourceSink *pss;  		/**< List of point source/sinks */
//	double ***pss_mult;         /**< Multiplier for gradually inc/dec nutrient inputs */
//	int    ***pss_period;       /**< Period over which point source nutrients inc/dec */
//	int    ***pss_start;       	/**< Day increase/decreas of nutrients will begin */
//	int    *pssNumChanges;  	/**< The number of nutrient changes for each point source.. */
//	int    maxNumPssChanges;	/**< The max number of changes */
	int    pulsechange;     	/**< Switch to turn pulse of nutrient change on */
	int    nutrientChange;     	/**< Switch to turn pulse of nutrient change on */
//	int 	maxPSSVariables;	/**< The maximum number of variables that are defined in any point source input */
////	double *nut_mult2;       	/**< Multiplier for second round of gradually inc/dec nutrient inputs */
////	int    *pss_period2;     	/**< Period over which second round of point source nutrients inc/dec */
////	int    *pss_start2;      	/**< Day second round of increase/decreas of nutrients will begin */
////	int    change2;         	/**< Switch to turn second gradual nutrient change on */
//
//
//    int    ***psschange;  		/**< array of flags indicating whether pss can be scaled.
//								 A value per variable in each point source input file*/
//	/*@}*/

	/**@name
	 * Precipitation and evaporation
	 */
	/*@{*/
    TimeSeries *precip;
    int precip_id;
    TimeSeries *evap;
    int evap_id;
	/*@}*/


    /**@name
	 * Bottom stress
	 */
	/*@{*/
    TimeSeries *stress;
    int stress_id;
	/*@}*/


    /**@name
	 * Solar radiation
	 */
	/*@{*/
    TimeSeries *swr;
    int swr_id;
	int swr_rewindid;
	/*@}*/


    /**@name
	 * Temperature and salinity model data input structure
	 */
	/*@{*/
    int              use_tempfiles; /**< Flag to indicate whether using temperature forcing files */
	int              use_saltfiles; /**< Flag to indicate whether using salinity forcing files */
	TempSaltData     tsinput;
	int              tempid;        /**< Tracer id for temperature */
	int              saltid;        /**< Tracer id for salinity */
	int		**checkedalready;		/**< Array of flags to indicate whether local temperature
									   and salinity modifications have been made */
	int 			 use_pHfiles; /**< Flag to indicate whether using salinity forcing files */
	/*@}*/

    /**@name
	 * Time series for forcing ecological properties
	 */
	/*@{*/

	TimeSeries *tr_areainp; /**< Area inputs of tracers (mass flux)  */
	TimeSeries *env_force;	/**< Environmental recruitment forcing */
	TimeSeries *tsRecruit;	/**< Environmental recruitment forcing */
	TimeSeries *tslinearMort;
	TimeSeries *tsSizeChange; /* Size change forcing */
	TimeSeries *tsGrowthRateChange; /* Growth rate change forcing */
	TimeSeries *tsFSPBChange; /* FSPB change forcing */
	/*@}*/

    /**@name
	 * Time series and parameters to do with atmospheric pCO2
	 */
	/*@{*/

	TimeSeries *tspCO2; /* pCO2 forcing */
	int pCO2_id;
	double pH_surface_depth;   /**< Water depth marking surface waters */
	double pH_mid_depth;   /**< Water depth marking mid waters */
	// Coefficients for Bostock et al 2012 alkalinity model
	double pH_surface_coefft_T;
	double pH_surface_coefft_S;
	double pH_surface_coefft_O;
	double pH_surface_const;
	double pH_mid_coefft_T;
	double pH_mid_coefft_S;
	double pH_mid_coefft_O;
	double pH_mid_const;
	double pH_deep_coefft_T;
	double pH_deep_coefft_S;
	double pH_deep_coefft_O;
	double pH_deep_const;

	/*@}*/

    /**@name
	 * Hydrodynamic date
	 */
	/*@{*/
    HydroData        hd;	/**< Hydrodynamic model data input structure */
	/*@{*/

	/**@name
	 *	Model restrictions
	 */
	/*@{*/
	double	min_pool;	   /**< Minimum size of a pool before it was ignored as negligible */
	double	min_dens;
	double	max_depth;     /**< The seward depth boundary of the model layers */
	/*@}*/


	/* Model Space variables - so can reference arrays correctly and easily */
	int current_box;       /* Location tracking - current box */
	int current_layer;     /* Location tracking - current layer in current box */

	double cell_vol;	   /* Volume of current cell */

    /* Flags and parameters potentially required by biological and harvesting models */
	int ecotest;
	int do_assessing;      /**< Flags indicating whether assessments and scientific sampling carried out */
	int do_availflag;	   /**< Flag indicating whether want to use Activeflag code */
	int flagrandom;		   /**< Flag indicating whether or not have small non-zero random fluctuation in
							  dates of recruitment and migration */

	int K_num_bed_types;   /**< Total number of seabed types in the model */
	int K_num_cover_types; /**< Total number of benthic habitat (cover) types in the model */
	int K_num_cohorts;     /**< Total number of vertebrate cohorts in the model */
	int K_num_invmig;      /**< Total number of invertebrate migrant groups in the model */
	int K_num_migout;      /**< Total number of migrant groups in the model */
	int K_num_tot_sp;      /**< Total number of groups in the model with no juvenile invertebrates */
	int K_num_vert_sp;     /**< Total number of vertebrate groups in the model */
	int K_num_stocks_per_sp; /**< Maximum number of stocks per vertebrate group in the model */
	int	K_num_invert;      /**< Total number of invertebrate groups in the model */
	int K_num_invcohorts;  /**< Total number of invertebrate cohorts for age structured
						      invertebrates like cephalopods and prawns */
	int K_num_physiochem;  /**<Total number of physiochemical properties */
	int K_num_homerange;   /**< Total number of home ranges */

	int K_num_reg;          /* Number of biomass reporting regions */
	int K_num_active_reg;	/* Number of active managment or biomass reporting regions (rather than max number needed for read-in */
	int DIN_id;				/* ID of entry in totbiom and totfishpop arrays for DIN

							- for overall total "stock size" output record keeping purposes */

	int flag_age_output;  /* If want age structured output */

	int flag_avgTcorr_output;  /* If want avg Tcorr output for calibration purposes */

	/*@}*/


	/**@name
	 * Ecosystem model parameters and flags
	 */
	/*@{*/
	atEcologyStructure *atEcologyModule;
	int O2case;				/**< Flag indicating oxygen limitation case */
	int flagtrackpops;		/**< Flag indicating whether to store information on overall
							   stock size */
	int flagseason;			/**< Flag indicating whether use seasonal variation */
	int flaglight;			/**< Flag indicating whether using light adaption formulations */
	int	flagIsEstuary;		/**< Flag indicating model is estuary. If this is true then the sediment tracer will be read in from the
							initial conditions file and used in the light model */
	int flaglightopt;		/**< Flag indicating which light model to use */
	int lim_sun_hours;    /**< whether to worry about finely resolved daylight hours */
	int flagmodeltemp;		/**< Flag indicating which seasonal temperature variation
							   formulation to use */
	int flagq10;			/**< Flag indicating whether q10 considerations on */
	int flaghemisphere;		/**< Flag indicating hemisphere model is in (so get
							   seasonal temperature sequence correct */
	int flagmodelpH;		/**< Flag indicating whether using pH data or algorithm related to salinity */
	int flagnut;			/**< Flag indicating what form of nutrient limitation to use */
	int flagmicro;			/**< Flag indicating whether to use micro-nutrient limitation or not */
	int flagtempchange;		/**< Flag indicating whether baseline temperature is changing */
	int flagsaltchange;		/**< Flag indicating whether baseline salinity is changing */
	int flagpHchange;		/**< Flag indicating whether baseline pH is changing */

	int flagstarve;			/**< Flag indicating whether reporting starvation */
	int flaggape;			/**< Flag indicating whether reporting gape limitation */
	int flagchecksize;		/**< Flag indicating whether reporting current size vs
							   initial conditions */
	int flagdietcheck;		/**< Flag inidcating whether reporting realised diet matchups */
	int flagagecheck;		/**< Flag check age structure when reporting on size of vertebrates (flagchecksize) */
	int flagdegrade;		/**< Flag indicating whether have habitat degradation */
	int flaghabdepend;		/**< Flag indicating whether habitat dependency (especially
							   refugia from predation) */
	int flagroc;			/**< Flag indicating which forage dependency to use in movement routines */
	int flaghomog_sp;		/**< Flag indicating whether size is localised or smeared
							   across entire domain */
	int flagagestruct;		/**< Flag indicating whether to track age-class distribution
							   within age phase */
	int flagtempdepend;		/**< Flag indicating whether ecological activities
							   (e.g. movement and spawning) temperature dependent */
	int flagsaltdepend;		/**< Flag indicating whether ecological activities
							   (e.g. movement and spawning) salinity dependent */
	int flagO2depend;		/**< Flag indicating whether ecological activities
							   (e.g. movement and spawning) oxygen dependent */
	int flagsenesce;		/**< Flag indicating whether oldest individuals senesce */
	int flagtsforcerecruit; /**< Flag indicating whether there is time series forcing
							   of recruitment */
	int flagfishrates;		/**< Flag indicating whether absolute or relative fish
							   clearance and growth rates entered */
	int flagavgmig;		    /**< Flag indicating whether to average size for migrants
							   or simply pass individuals */

	int flag_macro_model; 	/**< FLag indicates which macrophyte model to use */

	double X_CN;			/**< C:N ratio for use in Redfield or conversion AFDW to wet weight (typically 5.7) */

	int p_BFDsplit;			/**< Flag indicating whether to use lumped ontogentic diet connections or large pSPeat
							   array when BFD is the prey */
	int p_BMDsplit;			/**< Flag indicating whether to use lumped ontogentic diet connections or large pSPeat
							   array when BMD is the prey */

	double **SP_prms;		/* Array of species specific parameters */
	int	num_active_funcGroups;

	double ***stock_struct_prop;  /**< Array of proportional stock structure (here so fisheries code can
								     access for use in setting regional TACs */
	double **pFLEET;		/**< Array of catch (as diet item) availability */
	double **pSPeat;		/**< Array of diet item availability */
	double ***pSPageeat;	/**< Array of age specific diet availability
							   (for finer scale ontogentic shifts in prey availability) */


	double **pSP_SG_eat;		/**< Array of diet available for each cohort of seagrass for each predator  - this is only allocated and used if the flag_macro_model value is set to true.*/

	double ****pSPFCeat;	/**< Array of availability of catch as prey */
	double ****pSPVERTeat;	/**< Array of diet availabilty to vertebrates */
	double *INVERT_PREYeaten; /**< Array of consumed invertebrates in latest time-step */
	double **INVERT_PREYeatenGlobal; /**< Array of consumed invertebrates carried through
										adaptive time-steps for those groups that only
										act on it_count == 1 (from variable speed splitting) */

	double **VERT_PREYeaten;	 /* Array of consumed vertebrates in latest time-step */
	//double ***distribINVERT;	 /* Array of invertebrate distributions in each quarter */
	//double ****distribVERT;		 /* Array of vertebrate distributions in each quarter */
	double ****distrib;		 /* Array of vertebrate distributions in each quarter */
	double **NutsProd;			 /* Array of nutrients produced in current time-step */
	double **NutsLost;			 /* Array of nutrients lost in current time-step */
	double ***NutsProdGlobal;	 /* Array of nutrients produced only in it_count == 1

									that need to carry through adaptive time-steps */
	double ***NutsLostGlobal;	 /**< Array of nutrients lost only in it_count == 1
									that need to carry through adaptive time-steps */
	double **DetritusProd;		 /**< Array of detritus produced in latest time-step */
	double **DetritusLost;		 /**< Array of detritus lost in latest time-step */
	double ***DetritusProdGlobal; /**< Array of detritus produced only in it_count == 1
								  that need to carry through adaptive time-steps */
	double ***DetritusLostGlobal; /**< Array of detritus lost only in it_count == 1
								  that need to carry through adaptive time-steps */

	double ****tempVERTpopratio; /**< Ratio of age classes within age phases (store it here so
								    can use it in assessment library) */

	double ****agingVERT;		/* Storage for newly aged vertebrates */
	double **agingMIG;			/* Storage for newly aged vertebrates in migration array */
	double **scaled_C_spVERT;			/* Clearance rates for vertebrates */
	double **C_spVERT;			/* Clearance rates for vertebrates */
	double **FSPB;				/* Spawning ogives for vertebrates */
	double **scaled_FSPB;		/* Scaled spawning */
	double **mum_spVERT;		/* Growth rates for vertebrates */
	double **scaled_mum_spVERT; /* Scaled Growth rates for vertebrates */
	double **recruit_hdistrib;	/* Spatial distribution for vertebrate recruits */
	double ***mS;				/* Additional seasonal mortality rates for vertebrates */
	double ***refuge_status;	/* Refuge status of habitat for vertebrates */

	double **coveramt;		    /* Proportional cover by each substrate type per box */
	double *totbiom;		    /* Total biomass for each group */
	double **totagepop;			/* Total biomass per age group per functional group */

	double **reg_prop;		    /* Biomass split between reporting regions for reporting of biomass output */
	double **initreg_prop;	    /* Inital split of biomasses between reporting regions for biomass output */
	double **lastreg_prop;	    /* Inital split of biomasses between reporting regions for biomass output */

	int ***scaling_indices; 	/** Array to store scaling indices - used for size, mum and efficency rates */
	int *PREYid;				/* ID for prey groups - used for calculating overall biomasses */
	int *SPtoGUILD;				/* Mapping from species ID to guild ID */
	int *GUILDtoSP;				/* Mapping from guild ID to species ID */
	int *regID;				    /* ID for each box indicating which biomass reporting region it is in */
	int ***HABITATlike;			/* Habitat preferences */
	int *SPnid2guild;			/* ID mapping of vertebrate forage ids to guild ids */
	int *SPmove2guild;			/* ID mapping of invertebrate movement ids to guild ids */
	int **stock_struct;			/* Array mapping stocks to boxes */
	int **v_stock_struct;		/* Array mapping stocks to layers */

	char **spNAME;			    /**< Array of species names (as strings so meaningful codes
								   output in error and log messages) */

	double ***HomeRangeTotal;    /**< Array of total numbers of each species in each home range */

	/** Larval Dispsersion matrices */
	int use_larvalfiles;
	int larval_rewind;
	int larvalYears; /* Number of years there is larval data in the input netcdf file */
	double **larvaldistrib;
	double ****connectivitymatrix;

	/*@}*/

	/**@name
	 * Invading species parameters and flags
	 */
	/*@{*/

	int invading_sp_model;		/**< Invading species model */
	int InvaderIndex;			/**< Invading species guild index */
	int minInvaderAge;			/**< Minimum cohort entering as invading species */
	int maxInvaderAge;			/**< Maximum cohort entering as invading species */
	int InvaderEntryBox;		/**< Entry box for invading species */
	double InvaderStartDay;		/**< Day invading species enters the system */
	double InvaderEndDay;		/**< Day invading species stops entering the system */
	double InvaderSatDay;		/**< Day when entire area is covered with invading species */
	double InvaderScalar;		/**< Increase per year of invading species */
	double InvaderSpeed;		/**< Speed of spread of invading species */
	double InvaderMinDepth;		/**< Minimum depth invading species tolerates */
	double InvaderMaxDepth;		/**< Maximum depth invading species tolerates */

	int Invadendt;				/**< Number of entries in InvadeArray */
	int InvaderPID;				/**< Invading species tracer index */
	double Invadedt;			/**< Number of days marking time between invading species spreading distribution snapshots */
	double **InvadeArray;		/**< Array mapping invading species spread */

	/*@}*/

	/**@name
	 * Size of fish eating invertebrates (needed here as required in ecology
	 * and assessment libraries
	 */
	/*@{*/
	//double CEP_sn;				/**< Structural size equivalent for adult Cephalopods */
	//double jCEP_sn;				/**< Structural size equivalent for juvenile Cephalopods */
	//double ZG_sn;				/**< Structural size equivalent for gelatinous zooplankton */
	//double BMS_sn;				/**< Structural size equivalent for shallow macrozoobenthos */
	//double BML_sn;				/**< Structural size equivalent for megabenthos */
	//double BMD_sn;				/**< Structural size equivalent for deep macrozoobenthos */
	//double PWN_sn;				/**< Structural size equivalent for adult Prawns */
	//double jPWN_sn;				/**< Structural size equivalent for juvenile Prawns */
	/*@}*/


	double temp_influence;	/** Temperature correction for recruitment  */

	/**@name
	 * Eddy influence
	 */
	/*@{*/
	double eddy_scale;			/**< Scalar for eddys on phytoplankton growth */
	double eddy_mixscale;		/**< Scalar for eddys on vertical mixing */
	int	   eddy_vertmix;		/**< Flag indicating whether to scal vertical mixing by eddy strength */
	/*@}*/

	/**@name
	 * Port information
	 */
	/*@{*/
	int K_num_ports;


	double **Port_info;		/* Port information */
	double **Port_distance;	/* Distance from each point to each box */
	double ***PortContrib;	/* Contribution of each port to effort of each fleet - taking into account distance as measure of cost */
	double **totPortContrib; /* Sum of port contributions (totaled per fishery) so proportional allocation can be made) */

	/** Fisheries and management model information **/
	atManageStructure *atManageModule; /* The management structure */
	double invert_incidmort; /* Proportion of discarded iverts that survive */
	double KDEP_fishery;  	/* Depth fishery gear penetrates into sediment */
	double Speed_boat;		/* Speed of fishing boats */
	double Speed_recboat;	/* Speed of recreational fishing boats */

	int K_num_fisheries;    /* Maximum number of fisheries in the model */
	int K_num_subfleet;		/* Maximum number of subfleets (vessel types) in the model */
	int K_num_impacted_sp;  /* Maximum number of groups impacted by fishing directly or indirectly */
	int	K_num_fished_sp;    /* Maximum number of groups directly impacted by fisheries */
	int	K_num_fishedtac_sp; /* Maximum number of groups under a TAC in the model */
	int K_max_num_zoning;   /* Maximum number of fisheries zonings in the model */
	int K_num_basket;       /* Maximum number of groups in a basket or companion quota in the model */
	int K_num_catchqueue;   /* Length of the catch queue in days for use in running average of
							   recent catch (typically a week or month) */

	int need_pops;			/* Flag indicating populations need tracking for fisheries purposes */
	int Council_needed;		/* Flag indicating whether need to visit management councils in US-like framework */
	int min_fstatid;		/* Minimum fisheries statistics fstat ID - for use in refreshing pools
							   for cumulative records */
	int max_fstatid;		/* Maximum fisheries statistics fstat ID - for use in refreshing pools
							   for cumulative records */

	int conflict_id;		/* ID number of gear conflict indicator in data structure */

	int flagfinfish;		/* Flag inficating fish fin-fish */
	int flagincidmort;		/* Flag indicating incidental mortality on */
	int flagendangered;		/* Flag indicating whether using management based on PET groups */
	int flagmpa;			/* Flag indicating form of spatial management used */
	int flagrollingmpa;     /* Flag indicating whether have rolling spatial management or not */
	int flaginfringe;		/* Flag indicating whether there are management infringements */
	int flag_sel_with_mFC;	/* Flag indicating whether use selectivity to indicate ages where fishing mortality applied */
	int flagdisplace;		/* Flag indicating whether effort displaced */
	int flagbuffereffort;	/* Flag indicating whether to buffer effort changes */
	int flagchangeeffort;	/* Flag indicating whether using "effort change" scenarios */
	int flagchangediscard;	/* Flag indicating whether using "discard change" scenarios */
	int flagchangesel;		/* Flag indicating whether using "selectivity change" scenarios */
	int flagchangeF;		/* Flag indicating whether using "forced fishing mortality change" scenarios */
	int flagchangeq;		/* Flag indicating whether using "catchability change" scenarios */
	int flagchangep;		/* Flag indicating whether using "availability change" scenarios */
	int flagchangecap;	    /* Flag indicating whether using "effort cap change" scenarios */
	int flagchangeswept;	/* Flag indicating whether using "swept area change" scenarios */
	int flagnewport;		/* Flag indicating whether new ports come on line */
	int flagchangepop;		/* Flag indicating whether using "human poopulation change" scenarios */
	int forcedTACchange;    /* FLag indicating whether using "forced TAC changes" scenarios */
	int flagreinitpop;		/* Flag indicating whether use alternative (non zero)
							   date for specifiying virgin biomasses */
	int flagdepend_dis;		/**< Flag at least one fishery uses density dependent discards */
	int flagimposeglobal;   /**< Flag indicating whether single global or individually spatially explicit
							   historical catch time series are in use */
	int flaghighgrading;    /**< Flag indicating whether high grading */
	int flagmarketdiscard;  /**< Flag indicating whether have market-based discarding */
	int UpdateMaxSalePrice; /**< Flag indicating whether want max_sale_price updated (1) or not (0) */
	int flagdyn_coupdate;	/**< Flag indicating whether to use static or dynamic catch rations in companion
							   TAC calculations */
	int dynanyway;			/**< Flag indicating whether want dynamic effort allocation and pseudo assessment or
							   pseudo movement to go with the pseudo assessment */
	int DynDAS;				/**< Flag indicating whether using dynamic days-at-sea */
	int TradeEffort;		/**< Flag indicating whether using ITE tradable effort model */

	int flagTACincludeDiscard; /* Flag indicating whether TACs include discards in the account keeping */
	int flagQuotaBound;		/* Flag indicating whether want to bound dynamic TAC to be a band around original TAC */
	int flagForceRec;		/* Flag indicating whether using forced recreational fishing or economically driven version */
	int flagTradeTACvsMPA;  /* Flag indicating whether trade spatial closures for reduction in TAC */

	int manage_reg;			/* Whether using management region or stocks as defining regional TACs */

	int *reg_season;		/* Flag of whether seasonal closures are only applied in specific regions */


	double reinit_pop_day;	/**< day to use for date of virgin biomass re-initialisation */

	double recruitRange;	 /**< max relative magnitude (strength) of large age classes for vertebrates
								with occasional strong recruitment pulses */
	double recruitRangeFlat; /**< max relative magnitude (strength) of large age classes for vertebrates
								without occasional strong recruitment pulses */

	FPTYPE ****vvdistrib;   /**< Vertical distributions of vertebrates (so can condition
							   time series of catch) */

    int    ntsCatch;        /**< Number of catch time series (should match one per box at most,
							   but keep this int as check) */
	int    tsCatchtype;		/**< Whether to use interpolated or last valid entries from time-series */
	int	   *tscatchid;		/**< Array matching boxmodel species ids to catch time series entry ids */
    FisheryTimeSeries *tsCatch;    /**< List of catch time series (one per box) */

    int    ntsDiscard;        /**< Number of discard time series (should match one per box at most,
							   but keep this int as check) */
	int    tsDiscardtype;	  /**< Whether to use interpolated or last valid entries from time-series */
	int	   *tsdiscardid;	  /**< Array matching boxmodel species ids to discard time series entry ids */
    FisheryTimeSeries *tsDiscard; /**< List of discard time series (one per box) */

	int    ntsEffort;         /**< Number of effort time series (must match one per box,
							   but keep this int as check) */
	int    tsEfforttype;	  /**< Whether to use interpolated or last valid entries from time-series */
	int	   *tseffortid;		  /**< Array matching boxmodel species ids to effort time series entry ids */
    FisheryTimeSeries *tsEffort;  /**< List of effort time series (one per box) */

    int    ntsMPA;            /**< Number of MPA time series (should match one per box at most,
							     but keep this int as check) */
	int    tsMPAtype;		  /**< Whether to use interpolated or last valid entries from time-series */
	int	   *tsMPAid;		  /**< Array matching boxmodel fisheries ids to catch time series entry ids */
    FisheryTimeSeries *tsMPA; /**< List of MPA time series (one per box) */

	double **FISHERYprms;	  /**< Array of fisheries specific parameters */
	double ***SP_FISHERYprms; /**< Array of species specific fisheries parameters */
	//char **SP_FISHERYprmsName;	  /**< Array of species specific fisheries parameters names*/
	int	*SPid;				  /**< ID mapping of species ids to fisheries species ids */
	int *SPtoCATid;			  /**< ID mapping of fisheries species ids to species ids */
	int **sp_basket;		  /**< ID of species in basket */
	int **FISHERYtarget;      /**< Fishery targeting (flag indicating whether group is targeted by fishery) */
	int ***SUBFISHERYtarget;  /**< Targeting per subfishery - used in the effort model to weight interest in fishing */

	int **pSPcheck;			  /**< Array of flags to indicate whether cohort is depleted and
							     CatchTS_agedistrib squeeze required */

	double **FCcocatch;	      /**< Ratio of discards of species x to catch of species y - used to
								determine discarding if use depend_discard */
	double **FishingResults;  /**< Immediate (this time-step, this box) catch results for
								 assigning in current time-step */

	double ***FCcaughttemp;	  /**< Catch available as prey pool in current time-step */
	double **FCcaught;		  /**< Cumulative fisheries catch statistics for storage and model output */
	double **FCdiscard;		  /**< Cumulative fisheries discard statistics for storage and model output */
	double ***FCtsCarryOver;  /**< Carry over uncaught hisorical timeseries catch per box */

	double ****Catch;		  /**< Current time-step fine scale (per box and age group)
							     catch statistics for storage and model output - seems to be in tonnes - already multiplied by box volume and dt.*/
	double ****CumCatch;	  /**< Cumulative fine scale catch statistics */
	double ***LastCatch;	  /**< Running average of the recent catch - for calculating recent
							     CPUE for some effort models */
	double ****CatchQueue;    /**< List fo recent catches - for use in LastCatch */
	double ****MPAlist;		  /**< List of potential zoning (spatial management) */
	double **MPA;			  /**< Active zoning (spatial management) */
	double ***FFCDR;		  /**< Array of discard rates */
	double ***Discards;		  /**< Current time-step fine scale discard statistics */
	double ***CumDiscards;	  /**< Cumulative fine scale discard statistics */
	double ***DependDiscardsTot;	/**< Discards dependent on catch of other species - outside own fishery interaction */
	double ***CatchTS_agedistrib;       /**< Proportion of time series catch due to each age group */
	double ***CatchTS_agedistribOrig;   /**< Proportion of time series catch due to each age group */
	double ***DiscardTS_agedistrib;     /**< Proportion of time series discard due to each age group */
	double ***DiscardTS_agedistribOrig; /**< Proportion of time series discard due to each age group */
	double ***Effort_hdistrib;          /**< Relative spatial distribution of effort - if read in it is
										   by quarter, but if calculated by the economics model it is
										   per month */
	double ***MPAendangeredlist;        /**< List of potential zoning (spatial management) based on
								           PET species needs */

	double **MPAoverfishedlist;         /* List of potential zoning (spatial management) based on
								           overfished species (for US-like system) */
	double ***RegionalData;				/* Regional management information */
	double ***LeverQueue;				/* MSY-based management queue */

	double explore_thresh_effort;       /* Threshold proportion of effort (e.g 0.1) beyond which will

										   expend exploratory fishing in adjacent cells, if fleet
										   dynamics model uses exploratory fishing */
	double **CumEffort;		  /**< Cumulative effort statistics */
	double **GhostEffort;	  /**< Cumulative effort statistics - including effort penalties if using effort cap and spatial incentives */
	double **EffortPenalty;	  /**< Spatial incentives/penalties */

	double **OldCumEffort;	  /**< Previous year's cumulative effort statistics */
	double *TotOldCumEffort;  /**< Total of pervious year's cumulative effort statistics for each fishery */
	double **Effort;		  /**< Current time-step effort statistics */
	double **OldEffort;		  /**< Previous effort statistics */
	double **RecCatch;		  /**< Recreational catch statistics */
	double **targetspbiom;	  /**< Biomass map to condition fisheries effort allocation
								 and targeting of trips */

	double ***TACamt;		  /* Array of total allowable catch levels */
	double ****BiTACamt;	  /* Array of bimonthly total allowable catch levels */
	double ****BiTAC_sp;	  /* Regional bimonthly total allowable catch levels for each species - US-like system */
	double **TAC_trigger;	  /* Array of switches showing if TAC-based closures have been triggered */
	double **TempCPUE;		  /* CPUE for use in conditioning fisheries effort allocation

							     and targeting of trips */
	double *TotCumRecCatch;	  /**< Total cumulative recreational catch over the entire region (or stock) */
	double **TotOldCumCatch;  /**< Total cumulative catch over the entire region (or stock) for previous year(s) */
	double **TotCumCatch;	  /**< Total cumulative catch over the entire region (or stock) for current year */
	double **TotCumBiCatch;	  /**< Total cumulative bimonthly catch over the entire region (or stock) - per fishery */
	double **TripCatch;       /**< Total catch taken in this trip - mainly for economically driven effort model */
	double *totcatch;		  /**< Total catch per species in local box - for output storage */
	double *totCPUE;		  /**< Total previous CPUE (to normalise distribution used for
							     conditioning fisheries effort allocation and targeting of trips */
	double *totdiscards;	  /**< Total discards per species in local box - for output storage */
	double **TotCumDiscards;	  /**< Total cumulative discards over the entire region (or stock) - per fishery */
	double **TotOldCumDiscards;	  /**< Total cumulative discards over the entire region (or stock) - per fishery for the previous year(s)*/
	double *totinitpop;		  /**< Array of overall (per species) virgin biomasses */
	double *totfishpop;		  /**< Current per species biomasses */
	double *totOldEffort;	  /**< Array of previous effort levels (for use when
								 buffering effort changes) */
	double *totNewEffort;	  /**< Array of near future effort levels (for use
								 when buffering effort changes) */
	double *DAScalc;		 /**<Array for calculation new days-at-sea */

	double ***POPchange;	  /**< Array storing human population change information */


	int ***TAC_over;		  /* Record of groups, stocks and fisheries that have had TAC exceeded */
	int **inQuota;			  /* Whether fishery involved in fisheries quota or not */
	int **FC_HABITATlike;	  /* Fisheries habitat preferences (accessibility) */
	int **Port_Fishery;		  /* Array of ports used by each fishery */


	char **fisheryNAME;		  /**< Array of fisheries names (as strings so meaningful codes
							     output in error and log messages) */
	char **fisheryParamNAME;/**< Array of fisheries parameter names */


	double **phased_out;	  /* Array indicating whether TAC for the group being phased out */
	double	targ_refA;		  /* Target reference point A (e.g. B48) for tiered harvest rules */
	double	targ_refB;		  /* Target reference point B (e.g. B40) for tiered harvest rules */
	double	targ_refC;		  /* Target reference point C (e.g. B60) for tiered harvest rules */
	double	targ_refD;		  /* Target reference point D (e.g. B50) for tiered harvest rules */
	double	lim_ref;		  /* Limit reference point for assessments and TAC setting */
	double	forage_refA;	  /* Target reference point A (e.g. B48) for forage species in tiered harvest rules */
	double	forage_refB;	  /* Target reference point B (e.g. B40) for forage species in tiered harvest rules */
	double	forage_refC;	  /* Target reference point C (e.g. B60) for forage species in tiered harvest rules */
	double	forage_refD;	  /* Target reference point D (e.g. B50) for forage species in tiered harvest rules */
	double	forage_lim_ref;	  /* Limit reference point for forage species in assessments and TAC setting */
	double  TAC_multiyr;	  /* Length of CPUE trend before act on TAC resetting */
	double  TACbound;		  /* Maxmimum proportional increase in TAC above initial level at start of run */
	double  prop_incTAC;	  /* Proportional increase in TAC when its rising */
	double  prop_decTAC;	  /* Proportional decrease in TAC when its dropping */
	double  critCPUE;		  /* Critical drop in CPUE before drop TAC */
	double  RBCalpha;		  /* Controlling coefficient in tier 4 harvest rule */
	double  TAC_crit_change;  /* Proportional change before worth making TAC shift */
	int do_MSY;				  /* Whether doing MSY related management for any species or not */
	int bulkTAC;			  /* Whether multi-year TACs are one total for the entire period or if
								 it is annual quota to track just not doing an assessment for x years */
	int OldCatchReset;		  /* Whether need to reset the OldCatchSum and TotOldCumCatch arrays */

	double  highgrade_thresh; /**< High grading catch composition threshold (if age class typically
							     makes up less than this proportion of the catch then discard it
								 if high grading) */
	double  salethresh;		  /**< If a group has a saleprice less than this proportion of the
							     maximum sale price then it will be discarded under market-driven
	                             discarding */

	/*@}*/

	int			sample_now;		   /* flag indicating whether an sampling in this survey instance */
	int			annual_assess;	   /* flag indicating whether time for annual calculation and output of indicators */
	int			annual_sample;	   /* flag indicating whether an annual sample is being taken */
	int			flagecosysassess;  /* flag indicating whether ecosystem indicators calculated */
	int			flagobsdata;	   /* flag indicating whether observer data calculated */
	int			flagareacorrect;   /* flag indicating whether to area correct biomass indices for sampling output */

	double      totarea;           /* Total area sampled */
	double      inshorearea;       /* Relative area modelled that is inshore */
	double      offshorearea;      /* Relative area modelled that is offshore */

    /* Assessment run parameters */
	int			samplediet;		   /* flag indicating whether sampled diet matrices are output */
	int			ageout;			   /* flag indicating whether sample age info is output */

	double		last_snap;		   /* time of last intensive sampling */
	double      tassessstart;      /* time assessments should start */
	double      tClassicalAssessStart;  /* time formal assessment model kicks in */
	double      tassessinc;        /* increment between assessments */
    double		teatassessinc;	   /* increment between "years of the stomach" */
	double		tassess;		   /* next time the sample colection and assessment code should run */
	double      teatassess;        /* next time diet sampling should occur */
	double		minfreq;		   /* Minimum frequency of patchy sampling */
	double		maxfreq;		   /* Maximum frequency of patchy sampling */
    int         flaggen;      	   /* Whether generating or loading random number sequences */
    int         flagpatchy;        /* Whether using patchy sampling */
    int         flagcont;	       /* Whether using continuous within year sampling for vertebrates */
    int         nsbox;      	   /* Number of sampling locations */
	int         nsbox_i;      	   /* Number of sampling locations - intensive sampling */
	int         nsbox_o;      	   /* Number of sampling locations - other (less intensive) sampling */
	int         nfzones;    	   /* Number of fishing zones */
	int         *nsboxes;   	   /* Identity of the sampling locations */
	int         *nsboxes_intense;  /* Identity of the sampling locations */
	int         *nsboxes_other;    /* Identity of the sampling locations */
	int         K_num_tot_assess;  /* Total number of groups in the assessment model */
	int			K_num_macrofauna;  /* Total number of macrofauna */
	int			K_num_microfauna;  /* Total number of microfauna */
	int			K_num_bacteria;	   /* Total number of bacteria */
	int         K_num_live; 	   /* Total number of living groups in the model */
	int			K_num_detritus;    /* Total number of detritus groups in the model */
	int			K_num_eweinvert;   /* Total number of invertebrate groups in the ecopath submodel */
	int			K_num_charis;      /* Total number of charismatic groups in the model */
	int			K_num_prod;		   /* Number of invertebrates record production for */
	int			K_num_eat;		   /* Number of invertebrates record comsumption for */
	int			K_num_invfished;   /* Number of fished invertebrate groups */
	int			K_num_size;		   /* Number of vertebrate size bins */
	int			K_num_sampleage;   /* Number of age classes sampled */
	int			K_num_pelbin;	   /* Number of pelagic bins in biomass size spectra */
	int			K_num_sedbin;	   /* Number of sediment bins in biomass size spectra */
	int         K_num_abcbin;      /* Number of bins in the ABC curve calculation */
	int         K_num_trophbin;    /* Number of bins in trophic spectrum */
	int			maxage;     	   /* Maximum recorded age of any vertebrate in the model */
	int         maxTL;      	   /* Maximum number of trophic levels for Lindeman network analysis */
	double      cdz;        	   /* Critical depth defining inshore-offshore break */

	double      **calcFnum;		   /* Array for storing pseudo fishing mortality estimates - only counts fished cohort not all cohorts.*/
	double      **calcMnum;		   /* Array for storing pseudo natural mortality estimates - only counts fished cohort not all cohorts.*/
	double      ***calcMnumPerPred;  /* Array for storing pseudo natural mortality estimates per predator */
	double      **calcNstart;	   /* Array for storing pseudo recruit estimates - total numbers of fished cohort. */
	double      **calcNstartPerPred; /* Array for storing pseudo number estimates - for population level M estimates */
	double 		****calcTrackedMort;  /* Array tracking specific natural mortality per species */
	double 		*****calcTrackedPredMort;  /* Array tracking specific natural mortality per predator species */

	double 		**calcMLinearMort;	/* Array for storing vertebrate linear mortality values */
	double 		**calcMQuadMort;
	double 		**calcMPredMort;

	int			***rep_box_of_zone;	/* Representative box for the zone for the species */

	double		***rand;		   /* Array of random numebrs used in pseudo assessment,
								      either generate internally or load from previous file,
									  so can be sure of consistency between runs */
	double      *estBo;            /* Array for virgn biomass estimates for pseudo assessment */
	double		**tassPatchy;	   /* String of gaps between samples (for patchy sampling) */
	int		    pseudo_assess;     /* Flag indicating whether using pseudo assessments */


	/**@name
	 * Assessment model parameters
	 */
	/*@{*/
	double ****SizeCatch;		   /**< Sampled catch */
	double ****SizeDiscard;		   /**< Sampled discards */
	atAssessStructure *atAssessModule;



	/**@name
	 * Globals to do with calculating system wide indicator values
	 */
	/*@{*/
	double	  globalHabstep1;      /**< For habitat index */
	double	  globalHabstep2;
	double    globalstep1;	       /**< For nppb index */
	double    globalstep2;
	double    globalAscen;         /**< For ascendency index */
	double    globalOverhead;
	double    globalCapacity;
	double    globalTruPut;
	double    globalsysom;         /**< For soi index */
	double    globalsysdenom;
	double    globaldiscards;      /**< For discard rate index */
	double    globalcatches;
	double    globalNcep;	       /**< For PBR index */
	double    globalPBRcatcep;
	/*@}*/

	/**@name
	 * Fisheries assesment parameters and arrays
	 */
	/*@{*/
	double ***EffortRecord;		   /**< Effort statistics on annual basis */
	double ****CatchRecord;		   /**< Catch statistics on annual basis */
	double **NAssess;			   /**< Assessment results */
	double *estinitpop;			   /**< Estimated virgin biomass */

	char **NAssessNAME;		       /**< name of estimated assessment parameters and variables */

	double    Assess_Tol;          /**< Fractional convergence tolerance of minimisation
									routine (Amoeba) for assessments */
	double    Assess_Btol;         /**< Fractional convergence of BrefA calculations */
	int		  Assess_Max_Int;      /**< Maxiumum number of iterations of Amoeba */
	int		  assessnyr;		   /**< Number of years to run out assessment "long term" stability runs */

	char	cabspot[BMSLEN];	   /**< pathname for cab.exe for use in integrated assessment */
	char	cabIfname[BMSLEN];	   /**< name of cab input file for use in integrated assessment */
	char	cabOfname[BMSLEN];	   /**< name of cab output file (contains integrated assessment
									    results to read back into Atlantis) */
	/*@}*/

	/**@name
	 * Economic model parameters
	 */
	/*@{*/
	atEconomicStructure *atEconomicModule;
	int     immed_cost_only;       /**< Whether to use immediate or all costs */
	int		UseConstPrice;		   /**< Whether use constant fish prices through time (1) or dynamically update using market prices */
	int		UseEconQuotaDefine;	   /**< Whether using econ file TAC in place of harvest file TAC (1) or adding them (0) */
	int		UseMinValue;		   /**< Whether to use minimum value for a fish in setting quota price (i) or ignore price terms if price is zero (0) */
	int		MultiPlanEffort;	   /**< Economic model in use - Fulton = 1, Holland = 0 */
	int     OrigEconCalc;		   /**< Whether to use the original economic driver calculation (1) or use one that is total price - total cost */
	int		EconLimDemand;		   /**< Whether to limit trading based on potential effort levels vs days left in month (yes = 1, no = 0) */
	int		reset_month_val;	   /**< Flag to indicate whether or not to reset monthly values - need to do this after indicators calculated */
	int		econweekly;			   /**< Whether finest economically driven effort allocation is weekly or otherwise */
	int		quota_trading;		   /**< Whether quota trading in effect in the economic model */
	int	    K_num_markets;         /**< Number of markets in the model */
	int		hist_only;	  		   /**< Flag indicating whether historic spatial effort used or whether dynamically updated */
	double  hist_only_timeout;	   /**< Day of run when the hist_only flag times out (so can have forced and dynamic periods) */
	double  DVstart;			   /**< Day of run when management using deemed values starts */
	double  TaxStart;			   /**< Day of run when management using taxes starts */
	int		TaxDone;			   /**< Flag indicating whether the taxes have been initialised */

	int     UseVPUE;			   /**< Flag to indicate whether using CPUE or VPUE to dictate effort distributions */
	int		stochastic_effort;	   /**< Flag indicating whether stochastic or deterministic effort models used */
	int		fish_withoutQ;	  	   /**< Flag indicating whether can fish without quota */
	int		flagsupp_allowed;	   /**< Whether flexible shortterm gear switching/supplementing is allowed */
	int     flagnewboat;		   /**< Flag indicating whether new boats are allowed to enter a fishery
								      (not always the case in reality as may only have vessel exit strategy
									  so can contain effort) */
	int     flagslowsell;          /**< Whether want boats to slowly leave fishery if close-run thing or whether want
								      to sell up as soon as trigger tripped
									*/
	int     flagallmonths;         /**< Whether adjust effort mon-by-month or through the year simultaneously,
								      as new knowledge comes in */
	int		flagswitch;			   /**< Flag indicating whether can switch gear at will or not */
	int		sp_by_sp;			   /**< Flag indicating whether trading model treats
									  species independently or as a single unit */

	int		flagLoadDiscardHist;   /* Flag indicating on whether loading discards black book style or creating them from quasi-perfect knowledge */

	int		flagLease;			   /* Flag indicating which lease price model to use */
	double  month_scalar;		   /* Scalar to indicate number of days per month to apply when calcualting max_month_effort */
	int		max_month_effort;	   /* Maximum effort possible per month */
	int		min_month_effort;	   /* Minimum effort possible per month */
	double	interest_rate;		   /* Interest rate to use in economic calculations */
	double  high_price;			   /* Arbitary high price for species where quota exceeded - used in Holland ITQ model */
	int		ITQ_think_ahead;	   /* Flag indicating whether Dan Holland ITQ showing forethought */
	int		yr_horizon;			   /* Number years into the future fishers think during economic calculations */


	double  shorecost;             /**< Costs of being ashore - if accumulated cash < than this then will not go to see
								      unless tot_marg_rent > 0 */
	double  prop_leave;			   /**< Maximum proportion of the fleet that can leave in any non-buyout month */
	double  prop_switch;		   /**< Maximum proportion of the fleet that can switch gears in any month */
	double  prop_supp;			   /**< Maximum proportion of the fleet that can flexibility supplement gears in any month */
	double  prop_boatbound;        /**< Lower bound on proportion of the starting fishery which remains over simulated period */
	double ***SUBFLEET_ECONprms;   /**< Paramters per subfleet / vessel type */
	double ***ECON_INDprms;		   /**< Paramters for calculation of economic indicators
								      based on ecological and harvest indicators using
									  functional responses defined by Gerry Geen and
									  Tom Kompas */
	double ****QuotaAlloc;		   /**< Quota allocation for each subfleet of each fished group
									  (equivalent of Rich's Qallocation and purchasedQuota)
									  with entry 0 = owned, 1 = leased amounts,
									  2 = target classification (whether target/byproduct/unwanted)
									  3 = unit cost to catch (per kg), 4 = marginal profit value
									  5 = current catch, 6 = marginal rent, 7 = utility, */
	double ****QuotaTrade;		   /**< Trades between different fisheries per species */
	double ****EffortSchedule;	   /**< Monthly effort schedule with entry 0 = historical, 1 = expected
									  (equivalent of Rich's Eschedule) */
	double *****BlackBook;		   /**< Monthly historical catch record */
	double *****SpatialBlackBook;  /**< Spatial historical effort record */
	double ****MargProfit;		   /**< Monthly marginal profit record */
	double ****MargRent;		   /**< Monthly marginal rent record */
	double ****MonthAlloc;		   /**< Monthly allocations of fishing effort and expected catch */
	double ****BoxAlloc;		   /**< Array used in effort allocation calculations */
	double ****SpatialCPUE;		   /**< Spatial CPUE map */
	double ****SpatialVPUE;		   /**< Spatial VPUE map */
	double ****SpatialDisPUE;	   /**< Spatial discards map */
	double ***MARKETprms;		   /**< Market specific parameters - usually to do with fish prices */
	double ***MARKETmonth;		   /**< Month specific market parameters - to capture seasonality
									  in prices due to demand cycles */
	double *FUELprms;		       /**< Fuel specific parameters - usually to do with fish prices */
	double *FUELmonth;			   /**< Month specific fuel parameters - to capture seasonality in fuel prices */
	int **Trades;				   /**< Record of number of trades per month at a species level */
	int ***EffortTrades;			/**< Record of number of effort trades per month at a fishery level */

	double *****ECONexprice;	   /**< Region specific prices */

	int	   GDP_id;				   /**< GDP entry id */
	int	   FuelCost_id;			   /**< Fuel cost entry id */
    FisheryTimeSeries *tsGDP;      /**< GDP time series (one for entire model) */

	double recon_buffer;		   /**< Size of minimum reconciliation of quota for ITQ */
	double effort_reduction;       /**< Proportion of boats that don't fish each month once debt is crippling */
	double cripple_nboat;		   /**< Proportion of boats that leave the fishery once debt is crippling */
	int cripple_period;			   /**< Number of months before debt considered crippling */

								   /**< Coefficients for Newell et al lease price model */
	double price_Coefft;
	double price_CoefftSq;
	double cost_Coefft;
	double prev_fill_Coefft;
	double prev_fill_CoefftSq;
	double part_fill_Coefft;
	double part_fill_CoefftSq;
	double bind_Coefft;
	double tac_trend_Coefft;
	double const_Coefft;
	double GDP_Coefft;

	double minValue;			  /**< Minimum value (cents) of a fish per kg */

	double decom_return_coefft;	   /**< Coefficients for vessel exiting model - from Thebaud et al 2006 */
	double resale_coeff;
	double decom_crew_coefft;

	double switch_return_coefft;   /**< Coefficients for vessel fleet switching - from Guyader 2002,
								      with modifications inspired by Thebaud et al 2006 formulations */
	double switch_coefft;

	double min_size_buffer;		   /**< Minimum bound (on boat size - as a proportion of boat_size_id value)
								      of boats allowed in a subfleet */
	double max_size_buffer;		   /**< Maximum bound (on boat size - as a proportion of boat_size_id value)
								      of boats allowed in a subfleet */

	double new_return_coefft;	   /**< Coefficients for buying a new vessel - inspired by Guyader 2002,
								      and Thebaud et al 2006 formulations */
	double new_coefft;

	double perm_coefft;			   /**< Coefficients for cost of permanent leasing quota vs temporary lease */
	double buy_coefft;			   /**< Coefficients for cost of buying quota vs temporary lease */

	double targetscale;			   /**< Scalar on CPUE distribution so weight for targeting */
	double prop_within;			   /**< Proportion of quota filled when start seeking more */
	double prop_spareend;		   /**< Proportion of quota filled when no longer willing to trade quota */

	int    ntsResid;               /**< Number of time series, but as only one its really effectively a flag to say
	                                  whether this time series is in use or not */
	int    tsResidtype;			   /**< Whether to use interpolated or last valid entries from time-series */
	int	   *tseconid;	  		   /**< Array matching species ids to time series of residuals entry ids */
    FisheryTimeSeries *tsResid;    /**< Time series of residuals for the fish price model */
	/*@}*/


	/**@name
	 * Performance Measure arrays and variables
	 */
	/*@{*/
	int smallID;				   /**< ID of smallest vertebrate (for size spectra calcs) */
	int largeID;				   /**< ID of largest vertebrate (for size spectra calcs) */
	double smallsize;			   /**< individual size of smallest vertebrate (for size spectra calcs) */
	double largesize;			   /**< individual size of largest vertebrate (for size spectra calcs) */

	double *ecolindx;			   /**< ecological performance measures (other biomass) */
	double **harvestindx;		   /**< fisheries performance measures */
	double **manageindx;	       /**< management performance measures */
	double **econindx;		       /**< socioeconomic performance measures */
	double **portindx;		       /**< port-based socioeconomic performance measures */

	char **ecolindxNAME;		   /**< name of ecological performance measures (other biomass) */
	char **harvestindxNAME;		   /**< name of fisheries performance measures */
	char **manageindxNAME;		   /**< name of management performance measures */
	char **econindxNAME;		   /**< name of socioeconomic performance measures */
	char **SUBFLEETeconindxNAME;   /**< subfleet specific socioeconomic parameters and performance measures */
	char **portindxNAME;		   /**< name of port-based socioeconomic performance measures */

	double tepcoefft;			   /**< Coefficient for TEP impacts on social acceptance index */
	double sharkcoefft;			   /**< Coefficient for shark impacts on social acceptance index */
	double habcoefft;			   /**< Coefficient for habitat impacts on social acceptance index */
	double enforce_coefft;		   /**< Coefficient for enforcement costs of spatial vs TAC management */

	/**< Bycatch incentive parameters */
	int UsingEffortIncentive;		/**< Flag indicating whether using effort-based incentives */
	int BycatchCountDiscards;		/**< Flag indicating whether bycatch counts discards */
	int	TemporalBycatchAvoid;		/**< Flag indicating whether using economic penalties to encourage avoidance of bycatch, by
									       directing effort away from months where expecte high bycatch */
	int SpatialBycatchAvoid;		/**< Flag indicating whether using economic penalties to encourage avoidance of bycatch, by
									       directing effort away from locations where expecte high bycatch */

	int renewTrade;					/**< Flag indicating whether to refresh the trade matrix */

	/**< Linking model parameters */
	//double *ConvertPRM;			   /**< parameters for linking to models like EwE - loaded from server app */
	EwELinkStruct *eweLinkModule;

	/*@}*/

} MSEBoxModel;


typedef struct
{
    char *name;		/* Name of tracer/epibenthos */
    int  *index;	/* pointer to tracer/epibenthos index */
    int   Flux;		/* flag of diagonostic variable, 1=yes, 0=no */
    int   Tol;		/* flag of tolerance checking variable, 1=yes, 0=no,
						2=do only once a timestep, 3=do once a timestep
						and don't reset to minpool */
	int   Bio;      /* flag indicating whether flag_id sensitive, 1=yes, 0=no */
}  Namelist;


/*********************************************************************
Global variables
*********************************************************************/
double 	**dvol, ***dtr;

int it_count, waterboundary;

extern int    verbose;
extern int    fishtest;
extern int    noudunits;

/*********************************************************************
Prototypes
*********************************************************************/

/* MSEBoxModel handling prototypes */
void    freeMSEBoxModel(MSEBoxModel *bm);
void    freeMSEBoxModelGeom(MSEBoxModel *bm);
void    readMSEBoxModel(char *name, long dump, MSEBoxModel *bm, FILE *llogfp);
void	readBoxGeom(FILE *fp, Box *b);
void    readMSEBoxModelGeom(char *name, MSEBoxModel *bm);
void	readFaceGeom(FILE *fp, Face *f);
void	writeBoxGeom(FILE *fp, Box *b);
void    writeMSEBoxModelGeom(FILE *fp, MSEBoxModel *bm);
void	writeFaceGeom(FILE *fp, Face *f);

/* Parameter and tracer IO prototypes */
int		createBMDataFile(char *destFolder, char *name, MSEBoxModel *bm, int dtype);
int		createBMSummaryDataFile(char *destFolder, char *name, MSEBoxModel *bm);
int	    readkeyprm_darray_checked(FILE *fp, int entry_type, char *key, double **p, int *size, int verifsize);
int 	readkeyprm_iarray_checked(FILE *fp, int entry_type, char *key, int **p, int *size, int verifsize);
void    alloc_names(MSEBoxModel *bm);
void    readBMEpiData(int fid, int dump, MSEBoxModel *bm);
void    readBMEpiInfo(int fid, MSEBoxModel *bm);
void	readBMphysData(int fid, int dump, MSEBoxModel *bm, FILE *llogfp);
void	readBMphysInfo(int fid, MSEBoxModel *bm);
void	readBMTracerData(int fid, int dump, MSEBoxModel *bm);
void	readBMTracerInfo(int fid, MSEBoxModel *bm);
void	readBMDiagInfo(int fid, MSEBoxModel *bm);
void	readBMFisheriesInfo(int fid, MSEBoxModel *bm);
void    read_bm_ts(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, char *varname, char *varunit, int *id, void (*err)(char *format, ...) );
void    read_bm_ts_rewind(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, char *varname,
				char *varunit, int *id, int *rid, void (*err)(char *format, ...));
void	readEnviroForcing(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void (*err)(char *format, ...));
void	readRecruitTimeSeries(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void (*err)(char *format, ...));
void 	readLinearMortalityTimeSeries(MSEBoxModel *bm, char *key, TimeSeries **ts,	char *t_units, void(*err)(char *format, ...)) ;

void 	readSizeChangeTimeSeries(MSEBoxModel *bm, char *key, TimeSeries **ts,	char *t_units, void(*err)(char *format, ...)) ;
void 	readGrowthRateTimeSeries(MSEBoxModel *bm, char *key, TimeSeries **ts,	char *t_units, void(*err)(char *format, ...));
void 	readFSPBTimeSeries(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void(*err)(char *format, ...));
void    readpCO2TimeSeries(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void(*err)(char *format, ...));

void 	Setup_Linear_Mortality_Indicies(MSEBoxModel *bm) ;
void 	Setup_Change_Indicies(MSEBoxModel *bm, TimeSeries *ts, int index);
void    readRunParams(char *name, MSEBoxModel *bm);
void    readSourceSink(char *name, MSEBoxModel *bm);
void    writeBMEpiData(int fid, int dump, MSEBoxModel *bm, int dtype);
void    writeBMEpiInfo(int fid, MSEBoxModel *bm, int dtype);
void	writeBMphysData(int fid, int dump, MSEBoxModel *bm, int dtype);
void	writeBMphysInfo(int fid, MSEBoxModel *bm, int dtype);
void	writeBMTracerInfo(int fid, MSEBoxModel *bm, int dtype);
void	writeBMTracerData(int fid, int dump, MSEBoxModel *bm, int dtype);
void	writeBMDiagInfo(int fid, MSEBoxModel *bm, int dtype);
void	writeBMDiagData(int fid, int dump, MSEBoxModel *bm, int dtype);
void	writeBMFisheriesInfo(int fid, MSEBoxModel *bm, int dtype);
void	writeBMFisheriesData(int fid, int dump, MSEBoxModel *bm, int dtype);
void    writeBMSummaryEpiData(int fid, int dump, MSEBoxModel *bm);
void    writeBMSummaryEpiInfo(int fid, MSEBoxModel *bm);
void	writeBMSummaryInfo(int fid, MSEBoxModel *bm);
void	writeBMSummaryData(int fid, int dump, MSEBoxModel *bm);

/* Initialisation prototypes */
void	AllocateArrayMemory(MSEBoxModel *bm, FILE *llogfp);
void	Distance_to_Port(MSEBoxModel *bm);
void    hydro_init(MSEBoxModel *bm);
void    tempsalt_init(MSEBoxModel *bm);
void	initAssess(MSEBoxModel *bm, FILE *llogfp);
void    initBiology(MSEBoxModel *bm, FILE *llogfp);
void    initEconomic(MSEBoxModel *bm, FILE *llogfp);
void	initManage(MSEBoxModel *bm, FILE *llogfp);
void    initPhysics(MSEBoxModel *bm);
void 	freePhysics(MSEBoxModel *bm);
void    closeHydroFinal(MSEBoxModel *bm);
void    close_tempsalt(MSEBoxModel *bm, int index);
void    initPopulations(MSEBoxModel *bm, FILE *llogfp);
void    setAssessNameID(MSEBoxModel *bm);
void    setEcolIndxNameID(MSEBoxModel *bm);
void    setEconIndxNameID(MSEBoxModel *bm);
void	setfisheryNameID(MSEBoxModel *bm);
void	setfisheryParamNameID(MSEBoxModel *bm);
void    setHarvestIndxNameID(MSEBoxModel *bm);
void    setManageIndxNameID(MSEBoxModel *bm);
void    setPortIndxNameID(MSEBoxModel *bm);
void	setspNameID(MSEBoxModel *bm);
void    sourcesink_init(MSEBoxModel *bm);
void 	freeSourceSink(MSEBoxModel *bm);

/* Run time library call prototypes */
void    biology(MSEBoxModel *bm, Box *bx, double t, double dt, FILE *llogfp);
void    physics(MSEBoxModel *bm, FPTYPE ***newwc, FPTYPE ***newsed, FILE *llogfp);

/* Box and layer accounting prototypes */
int     diagIndex(DiagInfo *dinfo, int n, char *name);
int     epiIndex(EpiInfo *einfo, int n, char *name);
int		fstatIndex(FstatInfo *finfo, int n, char *name);
int     ext_trIndex(void *dummy, char *name);
int     ext_xyztoijk(void *dummy, double x, double y, double z, int *i, int *j, int *k);
int     sedzbtok(double z, Box *bp);
int     trIndex(TracerInfo *tinfo, int n, char *name);
int     wczbtok(double z, Box *bp);
int     xytobox(double x, double y, MSEBoxModel *bm);
void    boundaries(MSEBoxModel *bm, FPTYPE ***newwc, FPTYPE ***newsed, FILE *llogfp);
void    dz_from_volume(MSEBoxModel *bm);
void    nz_from_nomdz(MSEBoxModel *bm);
void    layer_coords(MSEBoxModel *bm, FILE *llogfp);
void    sed_layer_coords(SedModel *sm);
void    setIndexBM(MSEBoxModel *bm);
void    volume_from_dz(MSEBoxModel *bm);

/* Physical routine prototypes */
double  bioprofile(MSEBoxModel *bm, double z, double scale);
void    deposit(MSEBoxModel *bm, Box *bp, FPTYPE *m, FPTYPE **newwc, FPTYPE **newsed, FILE *llogfp);
void    sedprops(MSEBoxModel *bm);
void    transfer_sed(SedModel *sm, int src_k, int dst_k, double a);
void    vertgeom(MSEBoxModel *bm, FILE *llogfp);

/* Migration prototypes */
void    InvadingSpecies(MSEBoxModel *bm, double dt, FILE *llogfp);
void    Invert_Migration(MSEBoxModel *bm, double dt, FILE *llogfp);
void	Total_Verts_And_Migration(MSEBoxModel *bm, double dt, FILE *llogfp);

/* Warning and testing prototypes */
void	boundary_check(MSEBoxModel *bm, FILE *llogfp);
void    check_vals(MSEBoxModel *bm, FPTYPE ***val, int nz, char *msg);
void    Starve_Notice(MSEBoxModel *bm, FILE *llogfp);
void    TestFishTotal(MSEBoxModel *bm, FPTYPE ***valtr, int calltype, char *spotcall, FILE *llogfp);

/* Biological prototypes */
double Spawn(int species, double KSPA_SP, double FSP_SP, double SN, double RN, double FSPB_SP, FILE *llogfp);

void    Annual_biology(MSEBoxModel *bm, double t, double dt, FILE *llogfp);
void    Avail_Fish(MSEBoxModel *bm, FILE *llogfp, int guildcase, int chrt, double SC, double *availfish, double ***SP);
void	Do_Vertebrate_Living(MSEBoxModel *bm, FILE *llogfp, int guildcase, int level_id,
						  double PB_DL, double PB_DR, double BB_DL, double BB_DR,
						  double sDLscale, double sDRscale, double sDCscale,
						  double BO, double BD, double BC, double MBsed,
						  double DLsed, double DRsed, double DCsed, double *totSP,
						  double *spPREYinfo, double *spGRAZEinfo, double ***spSPinfo);



void Eat(MSEBoxModel *bm, FILE *llogfp, int flagcase, int sp_id, int guild, int cohort, double sp,
         double C_sp, double mum_sp, double KL_sp, double KU_sp,
         double vl_sp, double ht_sp, double E1_sp, double E2_sp, double EDL_sp,
         double EDR_sp, double KDEP_sp, int sp_feed_while_spawn, int sp_spawn_now,
         double chrt_mat, double *spPREYinfo, double *spGRAZEinfo );

void	OutputMortEst(MSEBoxModel *bm, FILE *llogfp);
void	OutputMortPerPredEst(MSEBoxModel *bm, FILE *llogfp);
void 	OutputMigrationData(MSEBoxModel *bm, FILE *llogfp);
void 	OutputSizeData(MSEBoxModel *bm);


void	ParameterQ10(MSEBoxModel *bm, Box *pBox, double dayt, int numwclayer, double cdepth,
				   int clayer, double midpoint, int flagmodel, FILE *llogfp);
void    Partition_grazed_fish(MSEBoxModel *bm, int guildcase, int chrt, double SC, double availfish,
							  double grazedfish, double ***SP, FILE *llogfp);

void Prey_Avail(MSEBoxModel *bm, FILE *llogfp, int guild, double BO, double BD, double BC, double MBsed, double DLsed, double DRsed,
                double DCsed, double KDEP_sp, double sDLscale, double sDRscale, double sDCscale,
                double *spPREYinfo, double *avail_BB);

void Primary_Production(MSEBoxModel *bm, FILE *llogfp, int sp_id, int micro_case, int lim_case,
                        int macro_producer, double sp, double DIN, double NH, double NO,
                        double Si, double Fe, double IRR, double mum, double E_sp,
                        double mL_other, double SPmax, double area_hab);
void Grow_Macrophytes(MSEBoxModel *bm, FILE *llogfp, int sp_id, int cohort, int micro_case, int lim_case, int macro_producer,
		double sp_biom, double sp_biom_sed, double sp_biom_epi,
		double DINs, double NHs, double NOs, double DIN, double NH, double NO, double Si, double Fe, double IRR,
		double E_sp, double mL_other, double SPmax, double area_hab );


void    TemperatureAtDepth(MSEBoxModel *bm, Box *pBox, double dayt, int numwclayer, double cdepth,
			int clayer, double midpoint, int flagmodel, double *ansH2Otemp, FILE *llogfp);
void	TotalAbundance(MSEBoxModel *bm, double dt, int call_type, FILE *llogfp);
void	Update_Aged_Cohorts(MSEBoxModel *bm, FILE *llogfp);
void	Update_Invert_Cohorts(MSEBoxModel *bm, FILE *llogfp);
void 	Ecology_Update_Scaled_Values(MSEBoxModel *bm);
void    Vertebrate_Activities(MSEBoxModel *bm, FILE *llogfp, int guildcase, double SC, double RC,
						   double NUMS, int predcase, int chrt, double E1_sp,
						   double E2_sp, double E3_sp, double E4_sp, double KDEP_sp,
						   double PB_scale, double BB_scale, double bact_DL, double bact_DR,
						   double sedbact_DL, double sedbact_DR,
						   double *spPREYinfo, double *spGRAZEinfo, double ***spSPinfo,
						   double *Growth, double *GrazeLive, double *FRCsp, double *Tot_sp,
						   double *Mort, double *ReleaseNH, double *ProdnDL, double *ProdnDR);

/* Error checking */
void	Call_Diagnostics(MSEBoxModel *bm, int level_id, FILE *llogfp, int qnancall);
void    MaxFluxCheck(MSEBoxModel *bm, double ***spSPinfo, int callerid, int *fluxsp, int *fluxid, int *fluxpool, int *fluxn, FILE *llogfp);
void	PrintFlux(MSEBoxModel *bm, int level_id, double ***spSPinfo, int qnancheck_id, double wcFlux, double wcFlux1,
			   double wcFlux2, double wcFlux3, double wcFlux4, double smFlux, double epiFlux,
			   double TotFlux, double FishingFlux, FILE *llogfp);

void printEatDiagnostics(MSEBoxModel *bm, FILE *llogfp, int guild, int processType, int diagType);

/* Time related prototypes */
void    TimeCheck(MSEBoxModel *bm, double t, double dt, FILE *llogfp);
void    TimeOYr(MSEBoxModel *bm, double thisday);

/* Dummy routine to use when biology turned off so can quickly test fisheries */
void	Catch_Skip_Biology(MSEBoxModel *bm, FILE *llogfp);

/* Fisheries related prototypes */
void    Annual_Fisheries_Mgmt(MSEBoxModel *bm, FILE *llogfp);
void    Annual_Fisheries_Reset(MSEBoxModel *bm, FILE *llogfp);
void	Annual_Assess_Schedule(MSEBoxModel *bm, FILE *llogfp);
void	Assess_resources(MSEBoxModel *bm, FILE *llogfp);
void    FisheryActive(MSEBoxModel *bm, FILE *llogfp);
void    Fishing_And_Bycatch(MSEBoxModel *bm, FILE *llogfp, int guildcase, int chrt, double SC, double RC, double NUMS,
		 double **FishingRes, double *numsdead, double *waste, int maxdeep, int totaldeep, int nz);
int 	Harvest_Update_CatchSum(MSEBoxModel *bm);
void    Init_Fisheries_Arrays(MSEBoxModel *bm, int ij, FILE *llogfp);
void	Init_Fisheries_Layer_Arrays(MSEBoxModel *bm, int ij, int nl, FILE *llogfp);
void	Recalc_TsDistrib(MSEBoxModel *bm, double **sptotden, int sp, int decdis, FILE *llogfp);
void	refresh_FC(MSEBoxModel *bm);
void	Report_Fisheries_Stats(MSEBoxModel *bm, FILE *llogfp);
void	setSPid(MSEBoxModel *bm);
void	Total_effort(MSEBoxModel *bm, FILE *llogfp);
void	Visit_Council(MSEBoxModel *bm, FILE *llogfp);
void    Update_Habitat_Overlap(MSEBoxModel *bm, int b);
void    UpdateTempCatchArray(MSEBoxModel *bm, FILE *llogfp);
void 	Harvest_Scale_Q(MSEBoxModel *bm, int species, int fishery, double start, double period, double mult ,FILE *llogfp);

/* Sampling error routines */
double  Add_Error(int er_case, double true_val, double a, double v);
double  Get_Physical_Sampled_Value(MSEBoxModel *bm, int sample, int zone);
double 	Get_Physical_Sampled_SD(MSEBoxModel *bm, int sample, int zone);
double Get_Process_Sampled_Value(MSEBoxModel *bm, int sample, int b);
double Get_Biomass_Sampled_Value(MSEBoxModel *bm, int sample, int b);

/* Assessment model routines */
void    Psuedo_Estimate_Prm(MSEBoxModel *bm, int sp, FILE *ofp);

/* Economics related prototypes */
void    Annual_Economics(MSEBoxModel *bm, FILE *llogfp);
void	Economics(MSEBoxModel *bm, FILE *llogfp);
void	Economic_Indicators(MSEBoxModel *bm, FILE *llogfp);
void	Port_Growth(MSEBoxModel *bm, FILE *llogfp);

/* Log file definition */
FILE * initLogFile(MSEBoxModel *bm);
FILE *checkLogFileSize(FILE *llogfp, MSEBoxModel *bm);

/* Halt file creation */
void	initHaltFile(MSEBoxModel *bm);

/* Output text file call routines */
void	Output_Econ_Indx(MSEBoxModel *bm, FILE *llogfp);
void    Output_Econ_Meas(MSEBoxModel *bm);
void	Output_EffortSchedule(MSEBoxModel *bm);
void 	Output_Indices(MSEBoxModel *bm);
void    Output_Port_Meas(MSEBoxModel *bm);
void	Output_RealisedSchedule(MSEBoxModel *bm);
void 	Output_ExpectedCatchPerMonth(MSEBoxModel *bm);
void	Output_Trades(MSEBoxModel *bm);
void	Report_Annual_Fisheries_Stats(MSEBoxModel *bm, FILE *llogfp);
void	Textfile_Dump(MSEBoxModel *bm, FILE *llogfp);

/* Memory allocation routines */
double  *****d_alloc5d(long int n1, long int n2, long int n3, long int n4, long int n5);
void    d_free5d(double *****ppppp);

/* Memory freeing routines (for shutdown) */
void    freeAssess(MSEBoxModel *bm);
void    freeBMDiagInfo(MSEBoxModel *bm);
void    freeBMEpiInfo(MSEBoxModel *bm);
void    freeBMFisheriesInfo(MSEBoxModel *bm);
void    freeBMphysInfo(MSEBoxModel *bm);
void    freeBMTracerInfo(MSEBoxModel *bm);
void    freeEcology(MSEBoxModel *bm);
void    freeEconomic(MSEBoxModel *bm);
void    freeFishery(MSEBoxModel *bm);
void    modelshutdown(MSEBoxModel *bm);



void Invert_Activities(MSEBoxModel *bm, FILE *llogfp, int sp_id, int guild, int cohort, double SP, double E_SP,
				   double EDL_SP, double EDR_SP, double bact_DL, double bact_DR,
				   double sedbact_DL, double sedbact_DR, double PB_scale, double BB_scale,
				   double mL_other, double FDL_SP,
				   double DL, double DR, double DLsed, double DRsed, double *spPREYinfo,
				   double *spGRAZEinfo, double KDEP_sp);


void TrackTcorr(MSEBoxModel *bm, FILE *llogfp, int guild);
