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

                    29/09/2008 Bec Gorton
                    Removed the bm->sp_parms array. These are now stored in speciesParams and cohortSpeciesParams in the
                    FunctGroup structure.
                    Changed the parameters indices to be an enum that excluded the cohort dep parameters.
                    These have been moved into a seperate cohort.

                    19/10/2008 Bec Gorton
                    Removed the bm->INVERT_PREYeatenGlobal and bm->INVERT_PREYeaten arrays. This data
                    has been moved into the function group structured and resized to store habitat (WC, SED, EPI)
                    data.

					03/11/2008 Bec Gorton
					Added the flux_thresh_id and flux_damp_id species params.

					2-02-2009 Beth Fulton
					Added new home range code.

					02-02-2009 Bec Gorton
					Simplified the code to add new species parameters. Also increased the number of species params
					to allow for the home range parameters.


					23-03-2009 Bec Gorton
					Moved the following arrays into the EcologyModule:

						FPTYPE	***DebugInfo;	//< Array to store debug variable term values
						FPTYPE **DebugFluxInfo; //< Array to store debug flux values

					07-04-2009 Bec Gorton
					Added the map projection parameter to the box model to handle the projection of the box model.
					This will allow us to calculate the number of day hours in a time step to accurately adjust the
					primary producer light limitation.

					The new lim_sun_hours has also be added. This is read in from the biology input file.


					22-04-3009 Bec Gorton
					Added each of the module header files to this file.
					Added the definitions:
						#define MAXSEDIMENTDEPTHSTR "100000"
						#define MAXSEDIMENTDEPTH 100000
					so that we can define the default depth boundaries of the epibenthic
					groups.

					Also added the following additional species params:
					 age_structured_prey_id, KTUR_id, KIRR_id, vl_id, ht_id, KN_id, KS_id, KF_id, KI_T15_id,
					 KI_id, KLYS_id, mD_id, mO_id, mS_id, mS_T15_id, KO2_id, KO2LIM_id,
					 max_id, low_id, thresh_id, sat_id, min_depth_id, max_depth_id, flagchannel_id

					Added references to each of the module data structures in the BoxModel structure.
					Moved the definitions to the ecology functions that don't need to be globally defined such as Eat
					inte the atEcology module.


					02-06-2009 Bec Gorton
					Added support for log files to be rolled over when they get to a default size.
					By default the max size is MAX_LOG_FILE_SIZE 1.024e9. If the code is compiled
					with -D SMALL_LOG_FILE_SIZE then the max log file size is  MAX_LOG_FILE_SIZE 1.024e3.
					It was done this way to make for quicker testing - its easier to compare lots of small
					files instead of many really big files.

					10-06-2009 Bec Gorton
					Added the SEAGRASS invertebrate group.

					15-06-2009 Bec Gorton
					Changed the k_trans value to be a species parameter. The k_trans value is now used for the
					BFS, BFF and BFD values. For the rest of the groups 1.0 is used. parseFileSingleLine is used in convertAtlantis
					to create the new XML.

					02-07-2009 Bec Gorton
					Added the FC_case_id fishery parameters - the FC_case values will now be stored in bm->SP_FISHERYprms array.
					Added the harvestModuel structure to the box model structure.

					20-07-2009 Bec Gorton
					Added support for the user to provide more than one temperature and salinity input file.

					24-07-2009 Bec Gorton
					Changed the point source scaling to store a value per point source instead of a single mult, period and start
					value for all sources. Will require changes to input files - documented on the wiki.

					28-10-2009 Bec Gorton
					Added new species params that have been created. These were values that were stored in seperate arrays
					but could easily be moved into the speciesParam array.
					Also change the fishing params to be an enum instead of a set of #define values.

					30-10-2009 Bec Gorton
					Removed the K_num_invcohorts value.

					03-11-2009 Bec Gorton
					Removed the SPtoCATid array as these values are no longer required

					04-11-2009 Bec Gorton
					Merged in Beths fishing bycatch incentive code. - revision 961.

					05-11-2009 Bec Gorton
					Removed the #defined tot_prms value and added it to the end of the enum for
					the species params.
					Also changed the Subfleet (average vessel) characteristics and economic parameters value
					to be defined as a enum instead of #define values.

					10-11-2009 Bec Gorton
					Merged with trunk - revision 1423
					Added the calcMLinearMort, calcMQuadMort and calcMPredMort arrays to store different mortality values.

					15-12-2009 Bec Gorton
					Trunk merge 1437 - Added the atCLAMModule header file. Normally this would only be
					included in a win environment but for now it shall be included regardless of the environment.
                    Also added an additional debugging option for the CLAM.

                    29-01-2010 Bec Gorton
                    Removed the fisheryNAME array. A number of variables and functions have been moved into the harvest
                    and management libraries.

                    03-02-2010 Bec Gorton
                    Removed the atHarvestModule and the atManageModule as they are no longer required.

                    26-02-2010 Bec Gorton
                    Removed the following arrays:
						bm->NutsProd = AllocInit2DArrayDouble(K_num_global_nonliving, epi_id, 0.0);
						bm->NutsProdGlobal = AllocInit3DArrayDouble(K_num_global_nonliving, epi_id, nlevel_id, 0.0);
						bm->NutsLost = AllocInit2DArrayDouble(K_num_global_nonliving, epi_id, 0.0);
						bm->NutsLostGlobal = AllocInit3DArrayDouble(K_num_global_nonliving, epi_id, nlevel_id, 0.0);
						bm->DetritusProd = AllocInit2DArrayDouble(K_num_global_nonliving, epi_id, 0.0);
						bm->DetritusProdGlobal = AllocInit3DArrayDouble(K_num_global_nonliving, epi_id, nlevel_id, 0.0);
						bm->DetritusLost = AllocInit2DArrayDouble(K_num_global_nonliving, epi_id, 0.0);
						bm->DetritusLostGlobal = AllocInit3DArrayDouble(K_num_global_nonliving, epi_id, nlevel_id, 0.0);

					These are now stored in the BoxLayerValues structure that is allocated in Bio_Process - this
					stores values in the current box layer. Getting rid of the global arrays will assists us to
					move to a parallel platform in the future.
					Removed the atEcologyStructure from the model.

					01-03-2010 Bec Gorton
                    Added variables to the MSEBoxModel structure to store information about larval dispersion.

                    19-04-2010 Bec Gorton
                    Increased the number of physical parameters that are sampled in the assessment module.

					17-05-2010 Bec Gorton
					Replaced the K_num_prod value with a check for isVertebrate = FALSE && IsDetritus = FALSE.
					Replaced the K_num_eat with with a check for isVertebrate = FALSE && isGrazer = TRUE.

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
*********************************************************************/
//TODO: Change all defines to capitals or enums.
//TODO: dtype - chnage to enum.
//TODO: Split box model into more structs - one struct per data type.

//#include <atlantisMem.h>
#include <atLinkModule.h>
#include <atAssessModule.h>
#include <atPhysicsModule.h>
#include <atEconomicModule.h>

#ifndef WIN32
	int _isnan( FPTYPE v );
	int _finite( FPTYPE v );
#endif


#define ROUNDGUARD (FPTYPE)0.00000000000001
#define MAXSEDIMENTDEPTHSTR "100000"
#define MAXSEDIMENTDEPTH 100000
#define MAX_GROUPCODE_LENGTH 50 /* The max length of the group code to be read in from the functional group input file */
#define MAX_FISHERYCODE_LENGTH 50 /* The max length of the group code to be read in from the functional group input file */
#define MAX_XML_COMMENT_LENGTH 20000
#define STRLEN 2000

/** This allows for setting at compilation */
#ifndef SMALL_LOG_FILE_SIZE
	#define MAX_LOG_FILE_SIZE 1.024e9
#else
	#define MAX_LOG_FILE_SIZE 1.024e5
#endif

#define TRUE		1
#define FALSE		0
#define INT_NAN -123456
#define DOUBLE_NAN -123456.00


/* Note if you add an additional species parameter make sure you
 * add the line in the conversion code (in ecol_convertSetup()) to
 * tag the parameters.
 */
//#define numSpeciesParams 93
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


typedef enum
{
	WC,
	SED,
	EPIFAUNA
}HABITAT_TYPES;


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
int _isnan(FPTYPE);
*/

/* Linux specific prototypes
int _isnan(FPTYPE);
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

//
//#define PL_id 0
//#define ZG_id 1
//#define ZL_id 2
//#define ZM_id 3
//#define ZS_id 4
//#define aCEP_id 5
//#define aPWN_id 6
//#define BO_id 7
//#define BD_id 8
//#define BC_id 9
//#define MB_id 10
//#define BG_id 11
//#define BFS_id 12
//#define BFF_id 13
//#define BFD_id 14
//#define BMS_id 15
//#define BML_id 16
//#define BMD_id 17
//#define SG_id 18
//#define MA_id 19
//#define DL_id 20
//#define DC_id 21
//#define jCEP_id 22
//#define jPWN_id 23
//#define PB_id 24  // Also do bacteria so that can get total biomasses for them
//#define BB_id 25
//#define PS_id 26
//#define DF_id 27
//#define DR_id 28
//#define CEP_id 29
//#define PWN_id 30
//
//#define K_num_prey 29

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

//
//#define PLinv_id 0
//#define DFinv_id 1
//#define PSinv_id 2
//#define ZSinv_id 3
//#define ZMinv_id 4
//#define ZLinv_id 5
//#define ZGinv_id 6
//#define CEPinv_id 7
//#define PWNinv_id 8
//#define PBinv_id 9  /* If reorder and move microfauna before this group then need to update calculation of K_num_bacteria */
//#define BBinv_id 10
//#define BOinv_id 11 /* If reorder and move bacteria after this group then need to update calculation of K_num_bacteria */
//#define BDinv_id 12	/* If reorder and move microfauna after this group then need to update calculation of K_num_microfauna */
//#define BCinv_id 13
//#define BFSinv_id 14
//#define BFFinv_id 15
//#define BFDinv_id 16
//#define BGinv_id 17
//#define BMSinv_id 18
//#define BMLinv_id 19
//#define BMDinv_id 20
//#define MAinv_id 21
//#define SGinv_id 22
//#define MBinv_id 23
//#define DLinv_id 24
//#define DCinv_id 25
//#define DRinv_id 26
//#define DLsedinv_id 27
//#define DCsedinv_id 28
//#define DRsedinv_id 29
//#define MBwcinv_id 30

//#define ZLmigrateout_id 0
//#define BMLmigrateout_id 1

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

//#define CEPspawn_id 0
//#define PWNspawn_id 1

#define Not_fished_id 51
#define K_num_inv_aging 2
#define K_num_inv_move 9
#define K_num_det 6
#define K_max_num_mig 3
#define K_num_migrating_inverts 4

/* For Eat() need following ids in addition to inv_id above */
#define availfish_id 31
#define availcatch_id 32
#define nprey_id 33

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

#define light_orig 0
#define light_bott 1
#define light_top 2
#define light_mid 3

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
//#define not_tracking_flux 80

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
//
//#define BCrec_id 0
//#define BCtrawl_id 1
//#define BCtrawl2_id 2
//#define BCtrawl3_id 3
//#define BCtrawl4_id 4
//#define BCptrawl_id 5
//#define BCtrawl5_id 6
//#define BCtrap_id 7
//
//#define BDdredge_id 0
//#define BDdive_id 1
//#define BDrec_id 2
//#define BDtrawl_id 3
//#define BDtrawl2_id 4
//#define BDtrawl3_id 5
//#define BDtrawl4_id 6
//#define BDptrawl_id 7
//#define BDtrawl5_id 8
//#define BDtrap_id 9
//#define BDtrawl6_id 10
//#define BDtrap2_id 11
//#define BDmow_id 12
//
//#define BFSdredge_id 0
//#define BFSrec_id 1
//#define BFStrawl_id 2
//#define BFSptrawl_id 3
//#define BFStrawl2_id 4
//#define BFStrawl3_id 5
//#define BFStrawl4_id 6
//#define BFStrawl5_id 7
//#define BFStrawl6_id 8
//#define BFStrap_id 9
//
//#define BFFdredge_id 0
//#define BFFdive_id 1
//#define BFFrec_id 2
//#define BFFtrawl_id 3
//#define BFFptrawl_id 4
//#define BFFtrawl2_id 5
//#define BFFtrawl3_id 6
//#define BFFtrawl4_id 7
//#define BFFtrawl5_id 8
//#define BFFtrawl6_id 9
//#define BFFtrap_id 10
//#define BFFmow_id 11
//
//#define BFDrec_id 0
//#define BFDtrawl_id 1
//#define BFDtrawl2_id 2
//#define BFDdredge_id 3
//#define BFDtrawl3_id 4
//#define BFDtrawl4_id 5
//#define BFDptrawl_id 6
//#define BFDtrawl5_id 7
//#define BFDtrawl6_id 8
//#define BFDtrap_id 9
//
//#define BGdive_id 0
//#define BGdredge_id 1
//#define BGrec_id 2
//#define BGtrawl_id 3
//#define BGtrawl2_id 4
//#define BGtrawl3_id 5
//#define BGtrap_id 6
//#define BGptrawl_id 7
//#define BGtrawl4_id 8
//#define BGtrawl5_id 9
//#define BGtrap2_id 10
//
//#define BMStrawl_id 0
//#define BMStrap_id 1
//#define BMSptrawl_id 2
//#define BMSdive_id 3
//#define BMSrec_id 4
//#define BMStrawl2_id 5
//#define BMStrawl3_id 6
//#define BMStrap2_id 7
//#define BMSdredge_id 8
//#define BMStrawl4_id 9
//#define BMStrawl5_id 10
//#define BMStrawl6_id 11
//#define BMStrap3_id 12
//
//#define BMLtrap_id 0
//#define BMLdive_id 1
//#define BMLptrawl_id 2
//#define BMLrec_id 3
//#define BMLdredge_id 4
//#define BMLtrap2_id 5
//#define BMLtrawl_id 6
//#define BMLtrawl2_id 7
//#define BMLtrawl3_id 8
//#define BMLtrawl4_id 9
//#define BMLtrawl5_id 10
//#define BMLtrap3_id 11
//#define BMLmow_id 12
//
//#define BMDrec_id 0
//#define BMDtrawl_id 1
//#define BMDdredge_id 2
//#define BMDtrawl2_id 3
//#define BMDtrawl3_id 4
//#define BMDtrap_id 5
//#define BMDptrawl_id 6
//#define BMDtrawl4_id 7
//#define BMDtrawl5_id 8
//#define BMDtrap2_id 9
//#define BMDtrap3_id 10
//
//#define MAmow_id 0
//#define MArec_id 1
//#define MAtrawl_id 2
//#define MAdredge_id 3
//#define MAtrawl2_id 4
//#define MAptrawl_id 5
//#define MAtrawl3_id 6
//#define MAtrawl4_id 7
//#define MAtrap_id 8
//
//#define SGrec_id 0
//#define SGtrawl_id 1
//#define SGdredge_id 2
//#define SGtrawl2_id 3
//#define SGptrawl_id 4
//#define SGtrawl3_id 5
//#define SGtrawl4_id 6
//#define SGtrawl5_id 7
//#define SGtrap_id 8
//
//#define MBrec_id 0
//#define MBtrawl_id 1
//#define MBtrawl2_id 2
//#define MBtrawl3_id 3
//#define MBtrawl4_id 4
//#define MBptrawl_id 5
//#define MBtrawl5_id 6
//#define MBtrap_id 7
//
//#define ZGrec_id 0
//#define ZGtrawl_id 1
//#define ZGtrawl2_id 2
//#define ZGtrawl3_id 3
//#define ZGptrawl_id 4
//#define ZGmidwc_id 5
//#define ZGjig_id 6
//#define ZGseine_id 7
//#define ZGtrawl4_id 8
//#define ZGmidwc2_id 9
//#define ZGtrap_id 10
//#define ZGmow_id 11
//
//#define ZLmidwc_id 0
//#define ZLrec_id 1
//#define ZLmidwc2_id 2
//#define ZLmidwc3_id 3
//#define ZLdredge_id 4
//#define ZLmidwc4_id 5
//#define ZLptrawl_id 6
//#define ZLjig_id 7
//#define ZLseine_id 8
//#define ZLtrawl_id 9
//#define ZLtrawl2_id 10
//#define ZLtrawl3_id 11
//#define ZLmidwc5_id 12
//#define ZLtrap_id 13
//#define ZLmow_id 14
//
//#define CEPtrawl_id 0
//#define CEPmidwc_id 1
//#define CEPjig_id 2
//#define CEPrec_id 3
//#define CEPtrawl2_id 4
//#define CEPmidwc2_id 5
//#define CEPdredge_id 6
//#define CEPseine_id 7
//#define CEPtrap_id 8
//#define CEPtrawl3_id 9
//#define CEPtrawl4_id 10
//#define CEPmidwc3_id 11
//#define CEPtrawl5_id 12
//#define CEPmidwc4_id 13
//#define CEPptrawl_id 14
//#define CEPtrap2_id 15
//#define CEPmow_id 16
//
//#define PWNptrawl_id 0
//#define PWNmidwc_id 1
//#define PWNtrap_id 2
//#define PWNrec_id 3
//#define PWNmidwc2_id 4
//#define PWNmidwc3_id 5
//#define PWNdredge_id 6
//#define PWNtrawl_id 7
//#define PWNtrawl2_id 8
//#define PWNtrawl3_id 9
//#define PWNtrawl4_id 10
//#define PWNmidwc4_id 11
//#define PWNtrap2_id 12
//#define PWNmow_id 13
//
//#define FMMtrawl_id 0
//#define FMMmidwc_id 1
//#define FMMmidwc2_id 2
//#define FMMtrawl3_id 3
//#define FMMtrap_id 4
//#define FMMrec_id 5
//#define FMMmidwc3_id 6
//#define FMMseine_id 7
//#define FMMtrawl2_id 8
//#define FMMptrawl_id 9
//#define FMMtrap2_id 10
//#define FMMtrap3_id 11
//
//#define FMNtrawl_id 0
//#define FMNtrawl3_id 1
//#define FMNline_id 2
//#define FMNtrap_id 3
//#define FMNrec_id 4
//#define FMNmidwc_id 5
//#define FMNmidwc2_id 6
//#define FMNtrap2_id 7
//#define FMNtrawl2_id 8
//#define FMNline2_id 9
//#define FMNptrawl_id 10
//#define FMNtrap3_id 11
//
//#define FPLmidwc_id 0
//#define FPLpseine_id 1
//#define FPLtrawl_id 2
//#define FPLrec_id 3
//#define FPLtrawl2_id 4
//#define FPLdseine_id 5
//#define FPLmidwc2_id 6
//#define FPLtrawl3_id 7
//#define FPLmidwc3_id 8
//#define FPLjig_id 9
//#define FPLpseine2_id 10
//#define FPLtrawl4_id 11
//#define FPLmidwc4_id 12
//
//#define FPSmidwc_id 0
//#define FPSpseine_id 1
//#define FPStrawl_id 2
//#define FPSrec_id 3
//#define FPStrawl2_id 4
//#define FPSptrawl_id 5
//#define FPSmidwc2_id 6
//#define FPStrawl3_id 7
//#define FPSmidwc3_id 8
//#define FPSjig_id 9
//#define FPStrawl4_id 10
//#define FPSmidwc4_id 11
//
//#define FPOmidwc_id 0
//#define FPOpseine_id 1
//#define FPOtrawl_id 2
//#define FPOtrawl3_id 3
//#define FPOtrawl4_id 4
//#define FPOdseine_id 5
//#define FPOpseine2_id 6
//#define FPOtrap_id 7
//#define FPOdline_id 8
//#define FPOnet_id 9
//#define FPOrec_id 10
//#define FPOtrawl2_id 11
//#define FPOptrawl_id 12
//#define FPOmidwc2_id 13
//#define FPOmidwc3_id 14
//#define FPOjig_id 15
//#define FPOmidwc4_id 16
//
//#define FBPtrawl_id 0
//#define FBPpseine_id 1
//#define FBPmidwc_id 2
//#define FBPmidwc4_id 3
//#define FBPrec_id 4
//#define FBPptrawl_id 5
//#define FBPmidwc2_id 6
//#define FBPnet_id 7
//#define FBPtrawl2_id 8
//#define FBPtrawl3_id 9
//#define FBPmidwc3_id 10
//#define FBPtrawl4_id 11
//
//#define FDDtrawl_id 0
//#define FDDmidwc_id 1
//#define FDDnet_id 2
//#define FDDdline_id 3
//#define FDDnet2_id 4
//#define FDDtrap_id 5
//#define FDDtrap2_id 6
//#define FDDrec_id 7
//#define FDDtrawl2_id 8
//#define FDDtrap3_id 9
//#define FDDtrawl3_id 10
//#define FDDptrawl_id 11
//#define FDDdline2_id 12
//
//#define FDStrawl_id 0
//#define FDSdseine_id 1
//#define FDSnet_id 2
//#define FDSnet2_id 3
//#define FDStrawl2_id 4
//#define FDStrawl3_id 5
//#define FDSline_id 6
//#define FDSmidwc_id 7
//#define FDSmidwc2_id 8
//#define FDSpseine_id 9
//#define FDSline3_id 10
//#define FDStrap3_id 11
//#define FDSrec_id 12
//#define FDStrawl4_id 13
//#define FDSptrawl_id 14
//#define FDStrawl5_id 15
//#define FDSnet3_id 16
//#define FDStrap_id 17
//#define FDStrap2_id 18
//#define FDSline2_id 19
//#define FDSmow_id 20
//
//#define FDBtrawl_id 0
//#define FDBdseine_id 1
//#define FDBtrap_id 2
//#define FDBdline_id 3
//#define FDBnet_id 4
//#define FDBtrawl2_id 5
//#define FDBpseine_id 6
//#define FDBrec_id 7
//#define FDBptrawl_id 8
//#define FDBmidwc_id 9
//#define FDBtrawl3_id 10
//#define FDBtrawl4_id 11
//#define FDBmidwc2_id 12
//#define FDBtrawl5_id 13
//#define FDBmidwc3_id 14
//#define FDBmidwc4_id 15
//#define FDBdline2_id 16
//#define FDBmow_id 17
//
//#define FDCtrawl_id 0
//#define FDCnet_id 1
//#define FDCdline_id 2
//#define FDCtrap_id 3
//#define FDCrec_id 4
//#define FDCtrawl2_id 5
//#define FDCdredge_id 6
//#define FDCtrawl3_id 7
//#define FDCtrawl4_id 8
//#define FDCptrawl_id 9
//#define FDCtrap2_id 10
//#define FDCmow_id 11
//#define FDCtrap3_id 12
//#define FDCtrawl5_id 13
//
//#define FDOtrawl_id 0
//#define FDOtrawl2_id 1
//#define FDOrec_id 2
//#define FDOnet_id 3
//#define FDOptrawl_id 4
//#define FDOtrap_id 5
//
//#define FDEtrap_id 0
//#define FDEline_id 1
//#define FDEnet_id 2
//#define FDEtrawl_id 3
//#define FDEmidwc_id 4
//#define FDEseine_id 5
//#define FDEtrawl2_id 6
//#define FDEtrawl3_id 7
//#define FDEmidwc2_id 8
//#define FDErec_id 9
//#define FDEptrawl_id 10
//#define FDEdseine_id 11
//#define FDEmidwc3_id 12
//#define FDEmidwc4_id 13
//#define FDEmow_id 14
//
//#define FDFnet_id 0
//#define FDFtrawl_id 1
//#define FDFline_id 2
//#define FDFtrawl3_id 3
//#define FDFline3_id 4
//#define FDFrec_id 5
//#define FDFdredge_id 6
//#define FDFtrawl2_id 7
//#define FDFptrawl_id 8
//#define FDFnet2_id 9
//#define FDFtrap_id 10
//#define FDFtrap2_id 11
//#define FDFtrawl4_id 12
//#define FDFline2_id 13
//#define FDFtrap3_id 14
//#define FDFmow_id 15
//
//#define FDMtrawl_id 0
//#define FDMtrawl3_id 1
//#define FDMdseine_id 2
//#define FDMpseine_id 3
//#define FDMtrap2_id 4
//#define FDMdline_id 5
//#define FDMnet_id 6
//#define FDMrec_id 7
//#define FDMtrap_id 8
//#define FDMtrawl2_id 9
//
//#define FDPmidwc_id 0
//#define FDPnet_id 1
//#define FDPtrap_id 2
//#define FDPtrap2_id 3
//#define FDPtrawl_id 4
//#define FDPtrawl2_id 5
//#define FDPtrawl3_id 6
//#define FDPmidwc2_id 7
//#define FDPline_id 8
//#define FDPpseine_id 9
//#define FDPptrawl_id 10
//#define FDPtrap3_id 11
//#define FDPline2_id 12
//#define FDPrec_id 13
//
//#define FVOpline_id 0
//#define FVOpseine_id 1
//#define FVOnet_id 2
//#define FVOtrawl2_id 3
//#define FVOnet3_id 4
//#define FVOdseine_id 5
//#define FVOrec_id 6
//#define FVOmidwc_id 7
//#define FVOtrawl_id 8
//#define FVOpseine2_id 9
//#define FVOtrap_id 10
//#define FVOnet2_id 11
//
//#define FVDtrawl_id 0
//#define FVDmidwc_id 1
//#define FVDdline_id 2
//#define FVDtrap_id 3
//#define FVDrec_id 4
//#define FVDnet_id 5
//#define FVDtrawl2_id 6
//#define FVDptrawl_id 7
//#define FVDtrawl3_id 8
//#define FVDtrawl4_id 9
//#define FVDdline2_id 10
//#define FVDmow_id 11
//#define FVDdline3_id 12
//
//#define FVVtrawl_id 0
//#define FVVtrawl2_id 1
//#define FVVtrawl3_id 2
//#define FVVdline_id 3
//#define FVVdline2_id 4
//#define FVVrec_id 5
//#define FVVptrawl_id 6
//#define FVVtrawl4_id 7
//
//#define FVSdline_id 0
//#define FVSpseine_id 1
//#define FVStrawl_id 2
//#define FVSdline2_id 3
//#define FVStrawl3_id 4
//#define FVStrawl2_id 5
//#define FVSrec_id 6
//#define FVSdseine_id 7
//#define FVSptrawl_id 8
//#define FVSnet_id 9
//#define FVSseine_id 10
//#define FVStrawl4_id 11
//#define FVSmidwc_id 12
//#define FVSnet2_id 13
//#define FVStrap_id 14
//#define FVStrap2_id 15
//
//#define FVTpline_id 0
//#define FVTpseine_id 1
//#define FVTtrawl_id 2
//#define FVTpseine2_id 3
//#define FVTrec_id 4
//#define FVTmidwc_id 5
//#define FVTnet_id 6
//#define FVTdline_id 7
//#define FVTtrawl2_id 8
//#define FVTtrap_id 9
//
//#define FVBline_id 0
//#define FVBseine_id 1
//#define FVBtrap_id 2
//#define FVBnet_id 3
//#define FVBtrawl_id 4
//#define FVBmidwc_id 5
//#define FVBseine2_id 6
//#define FVBtrawl6_id 7
//#define FVBseine3_id 8
//#define FVBmidwc3_id 9
//#define FVBrec_id 10
//#define FVBptrawl_id 11
//#define FVBtrawl2_id 12
//#define FVBdredge_id 13
//#define FVBnet2_id 14
//#define FVBtrawl3_id 15
//#define FVBline2_id 16
//#define FVBmidwc2_id 17
//#define FVBtrawl4_id 18
//#define FVBtrawl5_id 19
//#define FVBjig_id 20
//
//#define SHBnet_id 0
//#define SHBdline_id 1
//#define SHBtrawl_id 2
//#define SHBrec_id 3
//#define SHBdseine_id 4
//#define SHBtrawl2_id 5
//#define SHBptrawl_id 6
//#define SHBtrawl3_id 7
//#define SHBmidwc_id 8
//#define SHBnet2_id 9
//#define SHBtrawl4_id 10
//#define SHBtrawl5_id 11
//#define SHBdline2_id 12
//#define SHBtrap_id 13
//#define SHBtrap2_id 14
//#define SHBdline3_id 15
//#define SHBdline4_id 16
//#define SHBtrap3_id 17
//#define SHBmidwc2_id 18
//
//#define SHDnet_id 0
//#define SHDdline_id 1
//#define SHDpline_id 2
//#define SHDseine_id 3
//#define SHDtrawl_id 4
//#define SHDrec_id 5
//#define SHDtrawl2_id 6
//#define SHDtrawl3_id 7
//#define SHDptrawl_id 8
//#define SHDnet2_id 9
//#define SHDtrawl4_id 10
//#define SHDtrawl5_id 11
//#define SHDdline2_id 12
//#define SHDtrawl6_id 13
//#define SHDdline3_id 14
//#define SHDtrap_id 15
//#define SHDdline4_id 16
//
//#define SHCnet_id 0
//#define SHCdline_id 1
//#define SHCdline3_id 2
//#define SHCrec_id 3
//#define SHCtrawl_id 4
//#define SHCtrawl2_id 5
//#define SHCtrawl3_id 6
//#define SHCtrawl4_id 7
//#define SHCtrawl5_id 8
//#define SHCnet2_id 9
//#define SHCdline2_id 10
//
//#define SHPline_id 0
//#define SHPline2_id 1
//#define SHPline3_id 2
//#define SHPnet2_id 3
//#define SHPseine_id 4
//#define SHPrec_id 5
//#define SHPnet_id 6
//#define SHPptrawl_id 7
//#define SHPtrawl_id 8
//#define SHPtrawl2_id 9
//#define SHPmidwc_id 10
//
//#define SHRtrawl_id 0
//#define SHRtrawl3_id 1
//#define SHRseine_id 2
//#define SHRnet_id 3
//#define SHRnet2_id 4
//#define SHRline_id 5
//#define SHRrec_id 6
//#define SHRline2_id 7
//#define SHRtrawl2_id 8
//#define SHRtrawl4_id 9
//#define SHRtrap_id 10
//#define SHRmidwc_id 11
//#define SHRmidwc2_id 12
//#define SHRmow_id 13
//
//#define SSKtrawl_id 0
//#define SSKrec_id 1
//#define SSKtrawl2_id 2
//#define SSKptrawl_id 3
//#define SSKseine_id 4
//#define SSKtrawl3_id 5
//#define SSKtrawl4_id 6
//#define SSKnet_id 7
//#define SSKtrawl5_id 8
//#define SSKdline_id 9
//#define SSKdline2_id 10
//#define SSKdline3_id 11
//#define SSKnet2_id 12
//#define SSKtrap_id 13
//#define SSKtrap2_id 14
//#define SSKtrap3_id 15
//#define SSKtrawl6_id 16
//#define SSKseine2_id 17
//
//#define SBrec_id 0
//#define SBline_id 1
//#define SBline2_id 2
//#define SBline3_id 3
//#define SBline4_id 4
//#define SBline5_id 5
//#define SBnet_id 6
//#define SBtrawl_id 7
//#define SBmidwc_id 8
//#define SBseine_id 9
//#define SBtrawl2_id 10
//#define SBseine2_id 11
//#define SBtrap_id 12
//
//#define SPmidwc2_id 0
//#define SPseine2_id 1
//#define SPtrawl3_id 2
//#define SPnet_id 3
//#define SPtrawl4_id 4
//#define SPtrawl5_id 5
//#define SPrec_id 6
//#define SPnet2_id 7
//#define SPnet3_id 8
//#define SPmidwc_id 9
//#define SPjig_id 10
//#define SPseine_id 11
//#define SPtrawl_id 12
//#define SPmidwc3_id 13
//#define SPseine3_id 14
//#define SPtrap_id 15
//#define SPtrawl2_id 16
//
//#define REPtrawl2_id 0
//#define REPline4_id 1
//#define REPrec_id 2
//#define REPline_id 3
//#define REPptrawl_id 4
//#define REPline2_id 5
//#define REPline3_id 6
//#define REPtrawl_id 7
//#define REPnet_id 8
//#define REPnet2_id 9
//#define REPtrap_id 10
//
//#define PINcull_id 0
//#define PINrec_id 1
//#define PINtrawl_id 2
//#define PINmidwc_id 3
//#define PINnet_id 4
//#define PINtrawl2_id 5
//#define PINtrawl3_id 6
//#define PINtrawl4_id 7
//#define PINptrawl_id 8
//
//#define WDGrec_id 0
//#define WDGptrawl_id 1
//#define WDGnet_id 2
//#define WDGnet2_id 3
//#define WDGtrap_id 4
//
//#define WHBcull_id 0
//#define WHBrec_id 1
//#define WHBnet_id 2
//#define WHBnet2_id 3
//#define WHBline_id 4
//#define WHBtrap_id 5
//#define WHBtrawl_id 6
//#define WHBline2_id 7
//#define WHBtrawl2_id 8
//#define WHBtrap2_id 9
//
//#define WHTcull_id 0
//#define WHTrec_id 1
//#define WHTpseine_id 2
//#define WHTnet_id 3
//#define WHTptrawl_id 4
//#define WHTpseine2_id 5
//#define WHTnet2_id 6
//#define WHTtrap_id 7
//
//#define WHSrec_id 0
//#define WHSnet_id 1
//#define WHSnet2_id 2
//#define WHStrap_id 3
//#define WHSpseine_id 4
//#define WHSpseine2_id 5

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

/* id numbers for FishingResults array from Harvest_Do_Fishing_And_ByCatch() routine */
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
#define saleprice_id 22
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
#define FC_case_id 47
#define avail_id 48
#define origtax_id 49
#define taxpaid_id 50
#define FixedMinTax_id 51           /**< Fixed tax value */
#define larger_extant_id 52
#define mFC_scale_id 53

#define tot_sp_specif_fishing_prms 54

/* id numbers for fisheries parameters */

typedef enum{
	fisheriesactive_id,
	flagchangeSEL_id,
	SEL_num_changes_id,
	sel_b_id,
	sel_lsm_id,
	sel_normlsm_id,
	sel_normsigma_id,
	sel_lognormlsm_id,
	sel_lognormsigma_id,
	sel_gammalsm_id,
	sel_gammasigma_id,
	flagmanage_id,
	flagchangeP_id,
	P_num_changes_id,
	flageffortmodel_id,
	max_num_sp_id,
	flagchangeEFF_id,
	EFF_num_changes_id,
	flagseasonal_id,
	mEff_max_id,
	mEff_a_id,
	flagmpa_id,
	max_mpa_sequence_id,
	infringe_id,
	FC_restrict_id,
	FC_period_id,
	FC_period2_id,
	FC_restrict_endangered_id,
	FC_endanger_period_id,
	TACchange_id,
	flagchangeseason_id,
	seasonopen_id,
	seasonclose_id,
	selcurve_id,
	mFCscale_id,
	flagchangeSWEPT_id,
	SWEPT_num_changes_id,
	swept_area_id,
	mEff_offset_id,
	mEff_thresh_id,
	mEff_thresh_top_id,
	mEff_shift_id,
	mEff_testfish_id,
	flagdropEFF_id,
	fisheriesflagactive_id,
	sel_bilsm1_id,
	sel_bilsm2_id,
	sel_bisigma_id,
	flagdempelfishery_id,
	nvessel_id,
	flagconflict_id,
	nsubfleets_id,
	nlicence_id,
	relconflict_id,
	conflict_contrib_id,
	maxsaleprice_id,
	EffortLevel_id,
	CPUE_effort_scale_id,
	CPUE_effort_thresh_id,
	flagcap_id,
	flagchangeCAP_id,
	CAP_num_changes_id,
	cap_id,
	ntargets_id,
	reset_id,
	closenotice_id,
	maxFCdepth_id,
	flagexplore_id,
	minFCdepth_id,
	flagrecfish_id,
	flagMultiSpEffort_id,
	landallTAC_sp_id,
	buybackdate_id,
	flagTACpartipcate_id,
	flaguse_preveffort_id,
	visitcouncil_id,
	mpadepth_id,
	depthoption_id,
	fisheries_need_port_id,
	tStart_id,
	tEnd_id,
	q_lsm_id,
	q_sigma_id,
	assess_selcurve_id, /* Need to talk to beth about why this is different to the harvest values */
	flagcap_peak_id,
	mFCpeak_id,
	flaguseall_id,
	flagDV_id,
	start_manage_id,
	end_manage_id,
	flagADJUSTmanage_id,
	manage_on_id,
	use_min_lever_id,
	use_msy_effort_id,
	tot_fisheries_prms	/* The total number of values should always be last */
} FISHERY_PARAMS;

//#define fisheriesactive_id 0
//#define flagchangeSEL_id 1
//#define SEL_num_changes_id 2
//#define sel_b_id 3
//#define sel_lsm_id 4
//#define sel_normlsm_id 5
//#define sel_normsigma_id 6
//#define sel_lognormlsm_id 7
//#define sel_lognormsigma_id 8
//#define sel_gammalsm_id 9
//#define sel_gammasigma_id 10
//#define flagmanage_id 11
//#define flagchangeP_id 12
//#define P_num_changes_id 13
//#define flageffortmodel_id 14
//#define max_num_sp_id 15
//#define flagchangeEFF_id 16
//#define EFF_num_changes_id 17
//#define flagseasonal_id 18
//#define mEff_max_id 19
//#define mEff_a_id 20
//#define flagmpa_id 21
//#define max_mpa_sequence_id 22
//#define infringe_id 23
//#define FC_restrict_id 24
//#define FC_period_id 25
//#define FC_period2_id 26
//#define FC_restrict_endangered_id 27
//#define FC_endanger_period_id 28
//#define TACchange_id 29
//#define flagchangeseason_id 30
//#define seasonopen_id 31
//#define seasonclose_id 32
//#define selcurve_id 33
//#define mFCscale_id 34
//#define flagchangeSWEPT_id 35
//#define SWEPT_num_changes_id 36
//#define swept_area_id 37
//#define mEff_offset_id 38
//#define mEff_thresh_id 39
//
//#define mEff_thresh_top_id 40
//#define mEff_shift_id 41
//#define mEff_testfish_id 42
//#define flagdropEFF_id 43
//#define fisheriesflagactive_id 44
//#define sel_bilsm1_id 45
//#define sel_bilsm2_id 46
//#define sel_bisigma_id 47
//#define flagdempelfishery_id 48
//#define nvessel_id 49
//#define flagconflict_id 50
//#define nsubfleets_id 51
//#define nlicence_id 52
//#define relconflict_id 53
//#define conflict_contrib_id 54
//#define maxsaleprice_id 55
//#define EffortLevel_id 56
//#define CPUE_effort_scale_id 57
//#define CPUE_effort_thresh_id 58
//#define flagcap_id 59
//#define flagchangeCAP_id 60
//#define CAP_num_changes_id 61
//#define cap_id 62
//#define ntargets_id 63
//#define reset_id 64
//#define closenotice_id 65
//#define maxFCdepth_id 66
//#define flagexplore_id 67
//#define flagrecfish_id 68
//#define flagMultiSpEffort_id 69
//#define landallTAC_sp_id 70
//#define buybackdate_id 71
//#define flagTACpartipcate_id 72
//#define flaguse_preveffort_id 73
//#define visitcouncil_id 74
//#define mpadepth_id 75
//#define depthoption_id 76
//#define fisheries_need_port_id 77
//#define tStart_id 78
//#define tEnd_id 79

//#define tot_fisheries_prms 80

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
enum{
 crew_size_id,
 capital_cost_id,
 max_trip_length_id, 	   // used as if equivalent of Rich's EffortPerTrip
 var_cost_id,
 boat_size_id,
 home_port_id,
 nboat_id,
 flag_econind_id,
 cpue_ind_id,
 yield_ind_id, 				/* total catch (equivalent of Rich's RS_C) */
 size_ind_id,
 comp_ind_id,
 zone_ind_id,
 gear_ind_id,
 mgmt_cost_ind_id,
 res_cost_ind_id,
 discards_ind_id,
 gvp_ind_id,
 rev_land_ind_id,
 rev_effort_ind_id,
 cost_ind_id, 				// equivalent of Rich's trip Cost
 boat_cash_ind_id, 			// equivalent of Rich's MP
 invest_return_ind_id,
 cap_util_ind_id,
 leased_Q_val_ind_id,
 sale_Q_val_ind_id,
 Q_trade_ind_id,		// equivalent of Rich's totalPurchasedQuota
 cost_ton_ind_id,
 flag_indtype_id,
 Expectedeffort_id, 		// equivalent of Rich's RS_E (note Rich's q dealt with elsewhere in fisheries params)
 marg_rent_id, 				// equivalent of Rich's MR
 totPlanEffort_id, 			// equivalent of Rich's totalPlannedEffort
 totPlanCatch_id, 			// equivalent of Rich's totalPlannedCatch
 AnnualCatch_id,				// equiavlent of Rich's annualC
 CurrentCatch_id, 			// equivalent of Rich's currentC
 ShotLength_id,
 effortDiscount_id, 		// equivalent of Rich's effortDiscount
 CurrentEffort_id, 			// equivalent of Rich's currentEffort
 AnnualEffort_id, 			// equivalent of Rich's annualEffort
 AnnualUtility_id, 			// equivalent of Rich's annualUtility
 ExpectCPUE_id,				/* Expected CPUE based on historical take for that month
								   (for use in calculating the quota) */
 totcatch_saleprice_id, 	/* Sum of total price obtained for the groups landed by the subfleet */
 totQuota_id, 				/* Total catch of all groups allowed (allocation + leased quota) */
 ExpectedCatch_id, 			// equivalent of Rich's RS_C (??)
 OpUtility_id, 			    /* Operators share of the utility (crew share taken from total) */
 crewshare_id, 			    /* Percentage of the profits that belong to the crew */
 OldQuota_id, 				/* Last years total quota (owned and leased) */
 flexweight_id, 			/* Weighting of history when interpolating between accumulated history
									   and most recent CPUE map */
 resale_id, 				/* Resale value of that boat type */
 switch_cost_id, 			/* Cost of refitting this type of boat to work in another fleet */
 fuel_cost_id,
 gear_cost_id,
 unload_cost_id,
 fixed_cost_id,
 buyout_id,
 newboat_id,
 switchboat_id,
 newboat_cost_id, 			/* Cost of buying new boat */
 lostboat_id,
 down_time_id,
 tot_cash_id,
 tied_up_id,
 mth_tiedup_id,
 revenue_ind_id,
 minrev_ind_id,
 maxleased_Q_val_ind_id,
 effortquotaprice_id,
 eleased_Q_val_ind_id,
 margprofit_id,
 tax_ind_id,
 dv_ind_id,
 tol_debt_id,
 last_pi_id ,				/* Previous years expected profitability */
 months_crippled_id, 		/* Number of months under crippling debt */
 cripples_lost_id 	,		/* Number of extra cripples lost within the year */
 FCwgtscale_id,
 flexweight_orig_id, 		/* So can restore flexweights once historical effort forcing period is over */
 choicebuffer_id 	,		/* So can buffer effort reductions if catch exceeds expectations */
 lasttot_cash_id,
 propbuyback_id,
 fleet_thresh_id,
 nboat_orig_id,
 betarev_id,
 minprob_id,
 supp_cost_id, 				/* Cost of flexibly using gear type of choice */
 mgmt_cost_id,
 hold_capacity_id, 			/* Capacity of hold of avaerge vessel in the subfleet */
 bycatchDiscount_id,		/* Bycatch related equivalent of Rich's effortDiscount */
 pereffort_cost_ind_id,

 K_sub_fleet_params,
 K_sub_fleet_reporting 	/* Number of entries that will be reported on (so doesn't report tol_debt onwards) */
};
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
#define spexpectvalue_id 25			/* Expected value per species so can do targetting based on value not catch */

#define K_num_sp_econ_prms 26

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
#define cohortDepParams 11

/* id numbers for parameters, groups and properties */
typedef enum {
 active_id ,
 AgeClassSize_id ,
 age_mat_id ,
 BHalpha_id ,
 BHbeta_id ,
 Bcov_juv_id ,
 Bcov_ad_id ,
 catcheater_id ,
 ddepend_move_id ,
 E1_id ,
 E2_id ,
 E3_id ,
 flag_id ,
 flagactive_id ,
 flagdem_id ,
 fisheater_id ,
 flagrecruit_id ,
 FDMort_id ,
 FDG_id ,
 FDL_id ,
 FSBDR_id ,
 FSP_id ,
 habitat_dependent_id ,
 hta_id ,
 htb_id ,
 KA_id ,
 KB_id ,
 Kcov_juv_id ,
 Kcov_ad_id ,
 KDENR_id ,
 KDEP_id ,
 KL_id ,
 KLP_id ,
 KSPA_id ,
 KST_id ,
 KWSR_id ,
 KWRR_id ,
 KU_id ,
 KUP_id ,
 Ktmp_id ,
 log_mult_id ,
 PP_id ,
 pR_id ,
 recover_mult_id ,
 recover_start_id ,
 Speed_id ,
 vla_id ,
 vlb_id ,
 predcase_id ,
 vla_T15_id ,
 Recruit_Period_id ,
 Recruit_Time_id ,
 li_a_id ,
 li_b_id ,
 min_li_mat_id,
 flagfish_id ,
 access_thru_wc_id ,   /* Access identifier - whether a species can be accessed throughout	the water column
    	regardless of respective vertical distributions (1=yes, 0=no) */
 assess_flag_id ,
 assess_bootstrap_id ,
 assess_nat_mort_id ,
 flag_prod_model_id ,
 top_pcnt_id ,
 bot_pcnt_id ,
 flagtempsensitive_id ,
 temp_influence_id ,
 Ralpha_id ,
 Rbeta_id ,
 FDGDL_id ,
 FDGDR_id ,
 flagseperate_id ,
 min_move_temp_id ,
 max_move_temp_id ,
 min_spawn_temp_id ,
 max_spawn_temp_id ,
 min_move_salt_id ,
 max_move_salt_id ,
 min_spawn_salt_id ,
 max_spawn_salt_id ,
 min_O2_id,
 need_update_id ,
 E4_id ,
 PBscale_id ,
 BBscale_id ,
 flagq10eff_id ,
 flaglocalrecruit_id ,
 flagbearlive_id ,
 flagmother_id ,
 E1orig_id ,
 E2orig_id ,
 E3orig_id ,
 E4orig_id ,
 ismammal_id ,
 isbird_id ,
 isfish_id ,
 isshark_id ,
 flagplankfish_id ,
 numstock_id ,
 stockstruct_type_id ,
 hstockstruct_id ,
 vstockstruct_id ,
 basket_size_id ,	/* Basket quotas - FIX these may need to be SP_FISHERYprms not SP_prms */
 envforce_id ,
 feed_while_spawn_id ,
 spawn_period_id ,
 tsrecruit_id ,
 need_recupdate_id ,
 need_matupdate_id ,
 firstrecday_id ,
 flagrecpeak_id ,
 flagimpose_id ,
 basketSP_id ,	/* Flag to indicate whether a basket quota member */
 tier_id ,		/* Harvest management assessment tire */
 coType_id ,
 isbiogenhab_id ,
 Age50pcntV_id ,
 Age95pcntV_id ,
 regionalSP_id ,	/* Flag to indicate whether a regional quota member */
 co_sp_id ,
 co_sp2_id ,
 calcupdate_date_id ,
 calcPerPredupdate_date_id,
 spawn_now_id ,
 TACorig_id ,
 BrefA_id ,
 BrefB_id ,
 BrefC_id ,
 BrefD_id ,
 Blim_id ,
 primary_fishery_id,            /* Main fishery targeting a group - for use in assessment code */
 flux_thresh_id,
 flux_damp_id,
 num_migrate_id,
 k_trans_id,
 age_structured_prey_id,
 KTUR_id,
 KIRR_id,
 vl_id,
 ht_id,
 KN_id,
 KS_id,
 KF_id,
 KI_T15_id,
 KI_id,
 KLYS_id,
 mD_id,
 mO_id,
 mS_id,
 mS_T15_id,
 KO2_id,
 KO2LIM_id,
 /* Space restrictions for sedentary (epibenthic) groups and deposit feeders */
 max_id,
 low_id,
 thresh_id,
 sat_id,
 mindepth_id,
 maxdepth_id,
 flagchannel_id,
 homerangerad_id,
 rangeoverlap_id,
 sp_concern_id,	/* Identification of species of concern */
 flagFonly_id,
 FrefA_id,
 /* Assessment params */
 samplesize_id,
 allometic_li_a_id,					/* lwprm[0] */
 allometic_li_b_id,					/* lwprm[1] */
 allometic_bin_size_id,				/* lwprm[2] */
 allometic_bin_start_id,			/* lwprm[3] */
 max_length_id,
 r_max_id,
 avg_inv_size_id,
 q10_id,
 q10_method_id,
 q10_optimal_temp_id,
 q10_correction_id,
 use_lever_id,
 assessDataStream_id,
 tot_prms

} SPECIES_PARAMS;



typedef enum {
    mQ_T15_id,
    mL_T15_id,
   // num_migrate_id,
    Time_Spawn_id ,
    Time_Age_id,
    mL_id ,
    mQ_id,
    mL_scale_id,

} COHORT_SPECIES_PARAMS;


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

/* Economic indicators */
enum{
fleetnum_id,
fleet_switch_id,
avgboatsze_id,
overallrent_id,
GrossVal_id,
SubfleetCash_id,
LeaseVal_id,
InvestReturn_id,
RevPerT_id,
TradeExtent_id,
RevPerEffort_id,
GrossTax_id,
GrossDV_id,

K_num_econ_indx
};

#define portwgt_id 0
#define portpop_id 1

#define K_num_port_indx 2

/**
 * Fisheries time series structure
 */
typedef struct
{
    FPTYPE     x;            /**< Location x coordinate */
    FPTYPE     y;            /**< Location y coordinate */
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
    FPTYPE decay;	     /**< Decay rate */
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
	FPTYPE svel;	     /**< Settling velocity */
    FPTYPE xvel;	     /**< Extra "settling" velocity due to migration or
							nutrient limitation (from ERSEM formulations) */
    FPTYPE psize;            /**< Particle size */
    FPTYPE b_dens;           /**< Particle bulk density */
    FPTYPE i_conc;           /**< Initial deposit concentration */
    FPTYPE f_conc;           /**< Compacted deposit concentration */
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

	FPTYPE **bcellarea;	/**< Area of overlap between the external model cell and Atlantis box */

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
    FPTYPE   maxdz;         /**< Maximum uncompacted layer thickness */
    FPTYPE   mindz;         /**< Minimum layer thickness */
    int       ntr;			/**< number of tracers */

    /**@name
	 * These values may change during a run, and are read
     * and written by readBMphysData() and writeBMphysData()
     * and readBMTracerData() and writeBMTracerData().
     */
	/*@{*/
    int      topk;			/**< Index of first non-empty layer */
    FPTYPE   biodepth;		/**< Max depth for biological activity */
	FPTYPE   detdepth;		/**< Max depth for detritus (changes with time) */
	FPTYPE	 oxdepth;		/**< Oxygen horizon (changes with time) */
	FPTYPE   biodens;		/**< Measure of biological activity (animals
								* per square metre?) */
	FPTYPE	 irrigenh;		/**< Scalar of biological activity enhancement
								due to the actions of infaunal species. */
	FPTYPE	 turbenh;		/**< Scalar of biological activity enhancement
								due to the actions of infaunal species. */
	FPTYPE   *volume;		/**< layer volumes */
	FPTYPE   *eflux;		/**< net horizontal exchange for the layer */
	FPTYPE   *vflux;		/**< net vertical exchange for the layer */
	FPTYPE   *hdsource;		/**< number of boxes feeding each layer */
	FPTYPE   *hdsink;		/**< number of boxes fed by each layer */
	FPTYPE   *dz;			/**< Layer thicknesses */
	FPTYPE   *gridz;		/**< Layer interface z-coords, referenced
								* to the bottom of the water column and
								* progressing downwards.
								*/
    FPTYPE   *cellz;	   /**< Layer centre z-coords, referenced
								* as for gridz above
								*/
    FPTYPE   *filltime;    /**< Time layer became full */
    FPTYPE   *css;         /**< Critical shear stress */
    FPTYPE   *er;          /**< Erosion rate constant (ms-1) */
    FPTYPE   *porosity;    /**< Porosity (fraction by volume which is water) */
    FPTYPE   *dissol_kz;   /**< diffusion cfft for dissolved things */
    FPTYPE   *partic_kz;   /**< diffusion cfft for particulate things */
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
	int		edge_type;   /**< switch to show whether boundary box is standard,
							  absorptive or relfective */
    int       nz;	       /**< number of water column layers */
	int		numlayers;   /**< number of water column layers for print out */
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
    FPTYPE    botz;		/**< z-coord of bottom (-depth) */
    FPTYPE    current_botz;  /**< Current bottom depth )only differs
							      to botz if tidal */
    FPTYPE   *gridz;	/**< nominal layer interface z-coords (nz+1
						   values - includes eta) */
    FPTYPE   *cellz;	/**< nominal layer centre z-coords */
    polyline *bnd;	    /**< boundary of box */
    FPTYPE    area;	    /**< area of box */
	FPTYPE    horizmix; /**< horiz mixing rate for that box */
	FPTYPE    vertmix;  /**< vertical mixing rate for that box */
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
    FPTYPE   *kz;			/**< diffusion cfft at layer interfaces */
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
    FPTYPE erosion_rate;	/**< Erosion rate (m s-1) */
    FPTYPE swr;             /**< Short-wave radiation input */
	FPTYPE stress;			/**< Bottom stress input*/
	FPTYPE reef;            /**< Percent rocky bottom */
    FPTYPE soft;            /**< Percent soft sediments */
    FPTYPE flat;            /**< Percent flat sediments */
    FPTYPE canyon;          /**< Percentage area made up by canyons */
	FPTYPE eddy;			/**< Strength of eddy in the box */
	FPTYPE bottNH;			/**< Original bottom NH for use in resetting flux through open bottom boundary
							   layer in open ocean boxes */
	FPTYPE bottNO;			/**< Original bottom NO for use in resetting flux through open bottom boundary
							   layer in open ocean boxes */
	FPTYPE bottSi;			/**< Original bottom Si for use in resetting flux through open bottom boundary
							   layer in open ocean boxes */
	FPTYPE bottFe;			/**< Original bottom Fe for use in resetting flux through open bottom boundary
							   layer in open ocean boxes */

	int    zone;            /**< Fishing zone the box is in */

	double  prop_light_time;  /**< proportion of the time step that is daylight in this box */

	HomeRange    *HomeRangeInfo;  /**< Information on home ranges for groups in this box */
	/*@}*/

	ExportInfo	 *export;   /**< Export structure for linking to other models like EwE */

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
    FPTYPE	len;			/**< length of face */
    FPTYPE      cos;	    /**< cos angle from face normal to x-axis */
    FPTYPE      sin;	    /**< sin angle from face normal to x-axis */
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
    FPTYPE t;              /* Hydrodynamic time (as obtained from
							* hydrodynamic model - this may get
							* used to access other forcing files
							*/
    char t_units[BMSLEN];  /**< Hydrodynamic time units */
    FPTYPE dt;             /**< Hydrodynamic time step */
    FPTYPE tleft;          /**< Time left in this hydrodynamic time
							* step.
							*/
	/*@}*/

    /**@name
	 * Data buffers - these hold data for possibly several time steps
	 */
	/*@{*/
    FPTYPE *tbuf;          /**< Buffer for time values */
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
    FPTYPE tt;			    /**< Temperature time */
    char tt_units[BMSLEN];  /**< Temperature time units */
    FPTYPE tdt;             /**< Temperature time step */
    FPTYPE ttleft;          /**< Time left in this Temperature time step.*/
	/*@}*/

    /**@name
	 * Time variables
	 */
	/*@{*/
    FPTYPE st;			    /**< Salinity time */
    char st_units[BMSLEN];  /**< Salinity time units */
    FPTYPE sdt;             /**< Salinity time step */
    FPTYPE stleft;          /**< Time left in this Salinity time step.*/
	/*@}*/

	/**@name
	 * Data buffers - these hold data for possibly several time steps
	 */
	/*@{*/
    FPTYPE *ttbuf;         /**< Buffer for temperature time values */
    FPTYPE  ***tempbuf;    /**< Buffer for cell exchange data */
    FPTYPE *stbuf;         /**< Buffer for salinity time values */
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
	char    fisheryIfname[BMSLEN];   /**< Fishery parameter file */
	char    CLAMLinkageprmIfname[BMSLEN];   /**< The parameter file for the CLAM linkage code */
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
	FPTYPE      maxwcbotz;  /* depth at which water column becomes open lower boundary  (if not hit bottom yet) */
    FPTYPE      maxseddz;   /* Max thickness for any sediment layer */
    FPTYPE      minseddz;   /* Min thickness for any sediment layer */
    FPTYPE      max_erosion;/* Max erosion thickness per timestep */
    polyline    *bnd;	    /* boundary of the model */
    Box         *boxes;	    /* array of boxes */
    Face        *faces;	    /* array of open faces */
    MapProjection *projection; /* Information about the model projection */

    /* Run parameters */
    FPTYPE      tstop;      /* stop time */
    FPTYPE      toutstart;  /* output start time */
    FPTYPE      toutinc;    /* output time increment for biological and physical data */
    FPTYPE      toutfinc;   /* output time increment for fisheries data */
    FPTYPE      dt;         /* time step */
    double      tburnday;	/* day of run where burn-in conditions relaxed */

    /* Physical  parameters */
	int       tidal;	  /* Whether model tidal or not - based on dt used (if dr < 43200) */
	int		  max_nconn;  /* Maximum number of connections for any one box in the model domain */
	FPTYPE    *hc;        /* Concentrations to diffuse */
	FPTYPE    *hk;        /* Diffusion coefficients */
	FPTYPE    *hx;        /* X-coordinates of boxes diffusing */

    FPTYPE a_wc;            /* Water column diffusion scheme */
    FPTYPE a_sed;           /* Sediment diffusion scheme */
    FPTYPE wc_kz;           /* Water column mixing cfft PILOT MODEL */
    FPTYPE resusp;          /* Resuspension rate PILOT MODEL */
    FPTYPE wc_dz_tol;       /* Fractional dz change allowed in water column */

	/* Vertical mixing rate due to upwelling */
	FPTYPE mix_injection;   /* Upwelling injection (mixing) rate; */
	FPTYPE mix_season_kz;   /* Winter increase in mixing rate (due to mixed-layer breakdown) */
	FPTYPE mix_deep_depth;  /* Depth counted as deep ocean, boxes deeper than this will get deep ocean mixing */
	int    mix_deep;		/* Flag indicating whether deep ocean mixing turned on */
    /* Bio-irrigation rates */
    FPTYPE bi_dissol_kz;    /* Dissolved diffusion cfft */
    FPTYPE bi_exchange;     /* Exchange rate */
    FPTYPE bi_injection;    /* Injection rate */
    /* Bio-turbation rates */
    FPTYPE bt_partic_kz;    /* Particulate diffusion cfft */
	FPTYPE bt_exchange;		/* Exchange rate */
	FPTYPE bt_expulsion;	/* Expulsion rate */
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
	FPTYPE decay_sed_scale;	/**< Decay in sediments scalar */
	int    scale_transport;	/**< Scale transports switch */
	FPTYPE prcnt_exchange;	/**< Constant scalar for exchanges */
	FPTYPE ka_exchange;		/**< Conefficient of area dependent scaling for exchanges */
    int    cascade_flows;	/**< Cascading flows switch */
	FPTYPE width;			/**< Distance across the model domain in metres */
	FPTYPE baseline_temp;	/**< Base temperature of the model */
	FPTYPE temp_amplitude;	/**< Amplitude of temperature variation in the model */
	FPTYPE **eddy_seasonal;	/**< Eddy arrays */

	int	   supplied_stress;  /**< Flag showing whether stress values must be read from
							   time series file or supplied in initial conditions netcdf file */
	double min_channel_depth; /**< Minimum channel depth when still counted as flowing vs dry (as tidally emptied) */

	/**@name
	 * Run Time variables
	 */
	/*@{*/
    FPTYPE  tstart;           /**< model start time */
    FPTYPE  t;                /**< current model time */
    FPTYPE  tout;             /**< next output time for biological and physical data */
	FPTYPE  tfishout;         /**< next output time for fisheries data */
	FPTYPE  tsumout;          /**< period between fish stock state output */
	FPTYPE  tsumoutnext;      /**< next stock summary output time */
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
    FPTYPE  dayt;           /**< current model time (day since start of run) */
    FPTYPE  predayt;        /**< last day in model time */
    FPTYPE  HowFar;			/**< relative spot in current quarter */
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
	HABITAT_TYPES		habitat_check;	/**< Flag indicating which habitat to track fluxes in */
	int	    move_check;		/**< Flag indicating whether checking movement calculations */
	int		checkNH;		/**< Flag indicating want diagnostic output for NH */
	int		checkDL;		/**< Flag indicating want diagnostic output for DL */
	int		checkDR;		/**< Flag indicating want diagnostic output for DR */
	int		checkbox;		/**< Current box of interest for printout */
	int		checkbiom;		/**< Flag indicating whether want diagnostic biomass output */
	FPTYPE	checkstart;		/**< Start writing output as of this day */
	FPTYPE	checkstop;		/**< Stop writing output as of this day */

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
	FPTYPE   *init_scalar;  /**< scalar for vertebrate initial densities.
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
//	FPTYPE ***pss_mult;         /**< Multiplier for gradually inc/dec nutrient inputs */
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


    TimeSeries *tr_areainp; /**< Area inputs of tracers (mass flux)  */
	TimeSeries *env_force;	/**< Environmental recruitment forcing */
	TimeSeries *tsRecruit;	/**< Environmental recruitment forcing */
	TimeSeries *tslinearMort;


    HydroData        hd;	/**< Hydrodynamic model data input structure */
	/*@}*/

	/**@name
	 *	Model restrictions
	 */
	/*@{*/
	FPTYPE	min_pool;	   /**< Minimum size of a pool before it was ignored as negligible */
	FPTYPE	min_dens;
	FPTYPE	max_depth;     /**< The seward depth boundary of the model layers */
	/*@}*/


	/* Model Space variables - so can reference arrays correctly and easily */
	int current_box;       /* Location tracking - current box */
	int current_layer;     /* Location tracking - current layer in current box */

	FPTYPE cell_vol;	   /* Volume of current cell */

    /* Flags and parameters potentially required by biological and harvesting models */
	int ecotest;
	int do_assessing;      /**< Flags indicating whether assessments and scientific sampling carried out */
	int do_availflag;	   /**< Flag indicating whether want to use Activeflag code */
	int flagrandom;		   /**< Flag indicating whether or not have small non-zero random fluctuation in
							  dates of recruitment and migration */

	int K_num_bed_types;   /**< Total number of seabed types in the model */
	int K_num_cover_types; /**< Total number of benthic habitat (cover) types in the model */
	int K_num_cohorts;     /**< Total number of vertebrate cohorts in the model */
	int K_num_max_cohort;  /**< The maximum number of cohorts in the model */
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
	/*@}*/


	/**@name
	 * Ecosystem model parameters and flags
	 */
	/*@{*/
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
	int flagnut;			/**< Flag indicating what form of nutrient limitation to use */
	int flagmicro;			/**< Flag indicating whether to use micro-nutrient limitation or not */
	int flagtempchange;		/**< Flag indicating whether baseline temperature is changing */
	int flagsaltchange;		/**< Flag indicating whether baseline salinity is changing */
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

	FPTYPE X_CN;			/**< C:N ratio for use in Redfield or conversion AFDW to wet weight (typically 5.7) */

	int p_BFDsplit;			/**< Flag indicating whether to use lumped ontogentic diet connections or large pSPeat
							   array when BFD is the prey */
	int p_BMDsplit;			/**< Flag indicating whether to use lumped ontogentic diet connections or large pSPeat
							   array when BMD is the prey */

	//FPTYPE **SP_prms;		/* Array of species specific parameters */
	int	num_active_funcGroups;

	FPTYPE ***stock_struct_prop;  /**< Array of proportional stock structure (here so fisheries code can
								     access for use in setting regional TACs */
	FPTYPE **pFLEET;		/**< Array of catch (as diet item) availability */

	/**@name
	 *	Prey availability arrays:
	 *	There are quite a few of these but each have a different level of information.
	 *
	 *
	 *
	 */
	/*@{*/

	FPTYPE ***pSPageeat;	/**< Array of age specific diet availability
							   (for finer scale ontogentic shifts in prey availability) */
	FPTYPE ****pSPFCeat;	/**< Array of availability of catch as prey */
	FPTYPE ****pSPVERTeat;	/**< Array of diet availability to vertebrates and invertebrates that eat fish. */
//	FPTYPE *INVERT_PREYeaten; /**< Array of consumed invertebrates in latest time-step */
//	FPTYPE **INVERT_PREYeatenGlobal; /**< Array of consumed invertebrates carried through
//										adaptive time-steps for those groups that only
//										act on it_count == 1 (from variable speed splitting) */

	FPTYPE **VERT_PREYeaten;	 /* Array of consumed vertebrates in latest time-step */
	FPTYPE ****distrib;		 /* Array of vertebrate distributions in each quarter */
//	FPTYPE **NutsProd;			 /* Array of nutrients produced in current time-step */
//	FPTYPE **NutsLost;			 /* Array of nutrients lost in current time-step */
//	FPTYPE ***NutsProdGlobal;	 /* Array of nutrients produced only in it_count == 1
//
//									that need to carry through adaptive time-steps */
//	FPTYPE ***NutsLostGlobal;	 /**< Array of nutrients lost only in it_count == 1
//									that need to carry through adaptive time-steps */
//	FPTYPE **DetritusProd;		 /**< Array of detritus produced in latest time-step */
//	FPTYPE **DetritusLost;		 /**< Array of detritus lost in latest time-step */
//	FPTYPE ***DetritusProdGlobal; /**< Array of detritus produced only in it_count == 1
//								  that need to carry through adaptive time-steps */
//	FPTYPE ***DetritusLostGlobal; /**< Array of detritus lost only in it_count == 1
//								  that need to carry through adaptive time-steps */

	FPTYPE ****tempVERTpopratio; /**< Ratio of age classes within age phases (store it here so
								    can use it in assessment library) */

	FPTYPE ****agingVERT;		/* Storage for newly aged vertebrates */
	FPTYPE **agingMIG;			/* Storage for newly aged vertebrates in migration array */
	//FPTYPE **C_spVERT;			/* Clearance rates for vertebrates */
	FPTYPE **FSPB;				/* Spawning ogives for vertebrates */
	//FPTYPE **mum_spVERT;		/* Growth rates for vertebrates */
	FPTYPE **recruit_hdistrib;	/* Spatial distribution for vertebrate recruits */
	FPTYPE ***mS;				/* Additional seasonal mortality rates for vertebrates */
	FPTYPE ***refuge_status;	/* Refuge status of habitat for vertebrates */

	FPTYPE **coveramt;		    /* Proportional cover by each substrate type per box */
	FPTYPE *totbiom;		    /* Total biomass for each group */

	FPTYPE **reg_prop;		    /* Biomass split between reporting regions for reporting of biomass output */
	FPTYPE **initreg_prop;	    /* Inital split of biomasses between reporting regions for biomass output */
	FPTYPE **lastreg_prop;	    /* Inital split of biomasses between reporting regions for biomass output */

	//int *PREYid;				/* ID for prey groups - used for calculating overall biomasses */
	//int *SPtoGUILD;				/* Mapping from species ID to guild ID */
	//int *GUILDtoSP;				/* Mapping from guild ID to species ID */
	int *regID;				    /* ID for each box indicating which biomass reporting region it is in */
	int ***HABITATlike;			/* Habitat preferences */
	//int *SPnid2guild;			/* ID mapping of vertebrate forage ids to guild ids */
	//int *SPmove2guild;			/* ID mapping of invertebrate movement ids to guild ids */
	int **stock_struct;			/* Array mapping stocks to boxes */
	int **v_stock_struct;		/* Array mapping stocks to layers */

//	char **spNAME;			    /**< Array of species names (as strings so meaningful codes
//								   output in error and log messages) */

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

	FPTYPE temp_influence;	/** Temperature correction for recruitment  */

	/**@name
	 * Eddy influence
	 */
	/*@{*/
	FPTYPE eddy_scale;			/**< Scalar for eddys on phytoplankton growth */
	FPTYPE eddy_mixscale;		/**< Scalar for eddys on vertical mixing */
	int	   eddy_vertmix;		/**< Flag indicating whether to scal vertical mixing by eddy strength */
	/*@}*/

	/**@name
	 * Port information
	 */
	/*@{*/
	int K_num_ports;


	FPTYPE **Port_info;		/* Port information */
	FPTYPE **Port_distance;	/* Distance from each point to each box */
	FPTYPE ***PortContrib;	/* Contribution of each port to effort of each fleet - taking into account distance as measure of cost */
	FPTYPE **totPortContrib; /* Sum of port contributions (totaled per fishery) so proportional allocation can be made) */

	/** Fisheries and management model information **/
	FPTYPE invert_incidmort; /* Proportion of discarded iverts that survive */
	FPTYPE KDEP_fishery;  	/* Depth fishery gear penetrates into sediment */
	FPTYPE Speed_boat;		/* Speed of fishing boats */
	FPTYPE Speed_recboat;	/* Speed of recreational fishing boats */

	int K_num_fisheries;    /* Maximum number of fisheries in the model */
	int K_num_subfleet;		/* Maximum number of subfleets (vessel types) in the model */
	//int K_num_impacted_sp;  /* Maximum number of groups impacted by fishing directly or indirectly */
	//int	K_num_fished_sp;    /* Maximum number of groups directly impacted by fisheries */
	//int	K_num_fishedtac_sp; /* Maximum number of groups under a TAC in the model */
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


	FPTYPE reinit_pop_day;	/**< day to use for date of virgin biomass re-initialisation */

	FPTYPE recruitRange;	 /**< max relative magnitude (strength) of large age classes for vertebrates
								with occasional strong recruitment pulses */
	FPTYPE recruitRangeFlat; /**< max relative magnitude (strength) of large age classes for vertebrates
								without occasional strong recruitment pulses */

	FPTYPE ****vvdistrib;   /**< Vertical distributions of vertebrates (so can condition
							   time series of catch) */

//    int    ntsCatch;        /**< Number of catch time series (should match one per box at most,
//							   but keep this int as check) */
//	int    tsCatchtype;		/**< Whether to use interpolated or last valid entries from time-series */
//	int	   *tscatchid;		/**< Array matching boxmodel species ids to catch time series entry ids */
//    FisheryTimeSeries *tsCatch;    /**< List of catch time series (one per box) */
//
//    int    ntsDiscard;        /**< Number of discard time series (should match one per box at most,
//							   but keep this int as check) */
//	int    tsDiscardtype;	  /**< Whether to use interpolated or last valid entries from time-series */
//	int	   *tsdiscardid;	  /**< Array matching boxmodel species ids to discard time series entry ids */
//    FisheryTimeSeries *tsDiscard; /**< List of discard time series (one per box) */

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

	FPTYPE **FISHERYprms;	  /**< Array of fisheries specific parameters */
	FPTYPE ***SP_FISHERYprms; /**< Array of species specific fisheries parameters */
	char **SP_FISHERYprmsName;	  /**< Array of species specific fisheries parameters names*/
	//int	*SPid;				  /**< ID mapping of species ids to fisheries species ids */

	int **sp_basket;		  /**< ID of species in basket */
	int **FISHERYtarget;      /**< Fishery targeting (flag indicating whether group is targeted by fishery) */
	int ***SUBFISHERYtarget;  /**< Targeting per subfishery - used in the effort model to weight interest in fishing */

	int **pSPcheck;			  /**< Array of flags to indicate whether cohort is depleted and
							     CatchTS_agedistrib squeeze required */

	FPTYPE **FCcocatch;	      /**< Ratio of discards of species x to catch of species y - used to
								determine discarding if use depend_discard */
	FPTYPE **FishingResults;  /**< Immediate (this time-step, this box) catch results for
								 assigning in current time-step */

	FPTYPE ***FCcaughttemp;	  /**< Catch available as prey pool in current time-step */
	FPTYPE **FCcaught;		  /**< Cumulative fisheries catch statistics for storage and model output */
	FPTYPE **FCdiscard;		  /**< Cumulative fisheries discard statistics for storage and model output */
	FPTYPE ***FCtsCarryOver;  /**< Carry over uncaught hisorical timeseries catch per box */

	FPTYPE ****Catch;		  /**< Current time-step fine scale (per box and age group)
							     catch statistics for storage and model output */

	FPTYPE ****CumCatch;	  /**< Cumulative fine scale catch statistics */
	FPTYPE ***LastCatch;	  /**< Running average of the recent catch - for calculating recent
								     CPUE for some effort models */
	FPTYPE ****CatchQueue;    /**< List for recent catches - for use in LastCatch */
	FPTYPE ****MPAlist;		  /**< List of potential zoning (spatial management) */
	FPTYPE **MPA;			  /**< Active zoning (spatial management) */
	FPTYPE ***FFCDR;		  /**< Array of discard rates */
	FPTYPE ***Discards;		  /**< Current time-step fine scale discard statistics */
	FPTYPE ***CumDiscards;	  /**< Cumulative fine scale discard statistics */
	FPTYPE ***CatchTS_agedistrib;       /**< Proportion of time series catch due to each age group */
	FPTYPE ***CatchTS_agedistribOrig;   /**< Proportion of time series catch due to each age group */
	FPTYPE ***DiscardTS_agedistrib;     /**< Proportion of time series discard due to each age group */
	FPTYPE ***DiscardTS_agedistribOrig; /**< Proportion of time series discard due to each age group */
	FPTYPE ***Effort_hdistrib;          /**< Relative spatial distribution of effort - if read in it is
										   by quarter, but if calculated by the economics model it is
										   per month */
//	FPTYPE ***MPAendangeredlist;        /**< List of potential zoning (spatial management) based on
//								           PET species needs */

	FPTYPE **MPAoverfishedlist;         /* List of potential zoning (spatial management) based on
								           overfished species (for US-like system) */
	FPTYPE ***RegionalData;   /* Regional management information */

	FPTYPE explore_thresh_effort;       /* Threshold proportion of effort (e.g 0.1) beyond which will

										   expend exploratory fishing in adjacent cells, if fleet
										   dynamics model uses exploratory fishing */
	FPTYPE **CumEffort;		  /**< Cumulative effort statistics */
	double **GhostEffort;	  /**< Cumulative effort statistics - including effort penalties if using effort cap and spatial incentives */
	double **EffortPenalty;	  /**< Spatial incentives/penalties */

	FPTYPE **OldCumEffort;	  /**< Previous year's cumulative effort statistics */
	FPTYPE *TotOldCumEffort;  /**< Total of pervious year's cumulative effort statistics for each fishery */
	FPTYPE **Effort;		  /**< Current time-step effort statistics */
	FPTYPE **OldEffort;		  /**< Previous effort statistics */
	FPTYPE **RecCatch;		  /**< Recreational catch statistics */
	FPTYPE **targetspbiom;	  /**< Biomass map to condition fisheries effort allocation
								 and targeting of trips */

	FPTYPE ***TACamt;		  /* Array of total allowable catch levels */
	FPTYPE ****BiTACamt;	  /* Array of bimonthly total allowable catch levels */
	FPTYPE ****BiTAC_sp;	  /* Regional bimonthly total allowable catch levels for each species - US-like system */
	FPTYPE **TAC_trigger;	  /* Array of switches showing if TAC-based closures have been triggered */
	FPTYPE **TempCPUE;		  /* CPUE for use in conditioning fisheries effort allocation

							     and targeting of trips */
	FPTYPE *TotCumRecCatch;	  /**< Total cumulative recreational catch over the entire region (or stock) */

	FPTYPE **TotCumBiCatch;	  /**< Total cumulative bimonthly catch over the entire region (or stock) - per fishery */
	FPTYPE **TripCatch;       /**< Total catch taken in this trip - mainly for economically driven effort model */
	FPTYPE *totcatch;		  /**< Total catch per species in local box - for output storage */
	FPTYPE *totCPUE;		  /**< Total previous CPUE (to normalise distribution used for
							     conditioning fisheries effort allocation and targeting of trips */
	FPTYPE *totdiscards;	  /**< Total discards per species in local box - for output storage */
	FPTYPE **TotCumDiscards;	  /**< Total cumulative discards over the entire region (or stock) - per fishery */
	FPTYPE *totinitpop;		  /**< Array of overall (per species) virgin biomasses */
	FPTYPE *totfishpop;		  /**< Current per species biomasses */
	FPTYPE *totOldEffort;	  /**< Array of previous effort levels (for use when
								 buffering effort changes) */
	FPTYPE *totNewEffort;	  /**< Array of near future effort levels (for use
								 when buffering effort changes) */

	double *DAScalc;		 /**<Array for calculation new days-at-sea */

	FPTYPE ***POPchange;	  /**< Array storing human population change information */


	int ***TAC_over;		  /* Record of groups, stocks and fisheries that have had TAC exceeded */
	int **inQuota;			  /* Whether fishery involved in fisheries quota or not */
	int **FC_HABITATlike;	  /* Fisheries habitat preferences (accessibility) */
	int **Port_Fishery;		  /* Array of ports used by each fishery */

	char **fisheryParamNAME;/**< Array of fisheries parameter names */


	FPTYPE **phased_out;	  /* Array indicating whether TAC for the group being phased out */
	FPTYPE	targ_refA;		  /* Target reference point A (e.g. B48) for tiered harvest rules */
	FPTYPE	targ_refB;		  /* Target reference point B (e.g. B40) for tiered harvest rules */
	FPTYPE	targ_refC;		  /* Target reference point C (e.g. B60) for tiered harvest rules */
	FPTYPE	targ_refD;		  /* Target reference point D (e.g. B50) for tiered harvest rules */
	FPTYPE	lim_ref;		  /* Limit reference point for assessments and TAC setting */
	FPTYPE	forage_refA;	  /* Target reference point A (e.g. B48) for forage species in tiered harvest rules */
	FPTYPE	forage_refB;	  /* Target reference point B (e.g. B40) for forage species in tiered harvest rules */
	FPTYPE	forage_refC;	  /* Target reference point C (e.g. B60) for forage species in tiered harvest rules */
	FPTYPE	forage_refD;	  /* Target reference point D (e.g. B50) for forage species in tiered harvest rules */
	FPTYPE	forage_lim_ref;	  /* Limit reference point for forage species in assessments and TAC setting */
	FPTYPE  TAC_multiyr;	  /* Length of CPUE trend before act on TAC resetting */
	FPTYPE  TACbound;		  /* Maxmimum proportional increase in TAC above initial level at start of run */
	FPTYPE  prop_incTAC;	  /* Proportional increase in TAC when its rising */
	FPTYPE  prop_decTAC;	  /* Proportional decrease in TAC when its dropping */
	FPTYPE  critCPUE;		  /* Critical drop in CPUE before drop TAC */
	FPTYPE  RBCalpha;		  /* Controlling coefficient in tier 4 harvest rule */
	FPTYPE  TAC_crit_change;  /* Proportional change before worth making TAC shift */
	int 	do_MSY;			  /* Whether doing MSY related management for any species or not */


	FPTYPE  highgrade_thresh; /**< High grading catch composition threshold (if age class typically
							     makes up less than this proportion of the catch then discard it
								 if high grading) */
	FPTYPE  salethresh;		  /**< If a group has a saleprice less than this proportion of the
							     maximum sale price then it will be discarded under market-driven
	                             discarding */

	/*@}*/

	int			sample_now;		   /* flag indicating whether an sampling in this survey instance */
	int			annual_assess;	   /* flag indicating whether time for annual calculation and output of indicators */
	int			annual_sample;	   /* flag indicating whether an annual sample is being taken */
	int			flagecosysassess;  /* flag indicating whether ecosystem indicators calculated */
	int			flagobsdata;	   /* flag indicating whether observer data calculated */
	int			flagareacorrect;   /* flag indicating whether to area correct biomass indices for sampling output */

	FPTYPE      totarea;           /* Total area sampled */
	FPTYPE      inshorearea;       /* Relative area modelled that is inshore */
	FPTYPE      offshorearea;      /* Relative area modelled that is offshore */

    /* Assessment run parameters */
	int			samplediet;		   /* flag indicating whether sampled diet matrices are output */
	int			ageout;			   /* flag indicating whether sample age info is output */

	FPTYPE		last_snap;		   /* time of last intensive sampling */
	FPTYPE      tassessstart;      /* time assessments should start */
	FPTYPE      tClassicalAssessStart;  /* time formal assessment model kicks in */
	FPTYPE      tassessinc;        /* increment between assessments */
    FPTYPE		teatassessinc;	   /* increment between "years of the stomach" */
	FPTYPE		tassess;		   /* next time the sample colection and assessment code should run */
	FPTYPE      teatassess;        /* next time diet sampling should occur */
	FPTYPE		minfreq;		   /* Minimum frequency of patchy sampling */
	FPTYPE		maxfreq;		   /* Maximum frequency of patchy sampling */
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
//	int			K_num_macrofauna;  /* Total number of macrofauna */
//	int			K_num_microfauna;  /* Total number of microfauna */
//	int			K_num_bacteria;	   /* Total number of bacteria */
	int         K_num_live; 	   /* Total number of living groups in the model */
	int			K_num_detritus;    /* Total number of detritus groups in the model */
	int			K_num_eweinvert;   /* Total number of invertebrate groups in the ecopath submodel */
	int			K_num_charis;      /* Total number of charismatic groups in the model */
	//int			K_num_prod;		   /* Number of invertebrates record production for */
	//int			K_num_eat;		   /* Number of invertebrates record comsumption for */
	int			K_num_invfished;   /* Number of fished invertebrate groups */
	int			K_num_size;		   /* Number of vertebrate size bins */
	int			K_num_sampleage;   /* Number of age classes sampled */
	int			K_num_pelbin;	   /* Number of pelagic bins in biomass size spectra */
	int			K_num_sedbin;	   /* Number of sediment bins in biomass size spectra */
	int         K_num_abcbin;      /* Number of bins in the ABC curve calculation */
	int         K_num_trophbin;    /* Number of bins in trophic spectrum */
	int			maxage;     	   /* Maximum recorded age of any vertebrate in the model */
	int         maxTL;      	   /* Maximum number of trophic levels for Lindeman network analysis */
	FPTYPE      cdz;        	   /* Critical depth defining inshore-offshore break */

	FPTYPE      **calcFnum;		   /* Array for storing pseudo fishing mortality estimates */
	FPTYPE      **calcMnum;		   /* Array for storing pseudo natural mortality estimates */
	FPTYPE      ***calcMnumPerPred;  /* Array for storing pseudo natural mortality estimates per predator */
	FPTYPE      **calcNstart;	   /* Array for storing pseudo recruit estimates */
	FPTYPE      **calcNstartPerPred; /* Array for storing pseudo number estimates - for population level M estimates */


	double 		**calcMLinearMort;	/* Array for storing vertebrate linear mortality values */
	double 		**calcMQuadMort;
	double 		**calcMPredMort;

	int			***rep_box_of_zone;	/* Representative box for the zone for the species */

	FPTYPE		***rand;		   /* Array of random numebrs used in pseudo assessment,
								      either generate internally or load from previous file,
									  so can be sure of consistency between runs */
	FPTYPE      *estBo;            /* Array for virgn biomass estimates for pseudo assessment */
	FPTYPE		**tassPatchy;	   /* String of gaps between samples (for patchy sampling) */
	int		    pseudo_assess;     /* Flag indicating whether using pseudo assessments */


	/**@name
	 * Assessment model parameters
	 */
	/*@{*/
	FPTYPE ****SizeCatch;		   /**< Sampled catch */
	FPTYPE ****SizeDiscard;		   /**< Sampled discards */
	atAssessStructure *atAssessModule;

	/**@name
	 * Globals to do with calculating system wide indicator values
	 */
	/*@{*/
	FPTYPE	  globalHabstep1;      /**< For habitat index */
	FPTYPE	  globalHabstep2;
	FPTYPE    globalstep1;	       /**< For nppb index */
	FPTYPE    globalstep2;
	FPTYPE    globalAscen;         /**< For ascendency index */
	FPTYPE    globalOverhead;
	FPTYPE    globalCapacity;
	FPTYPE    globalTruPut;
	FPTYPE    globalsysom;         /**< For soi index */
	FPTYPE    globalsysdenom;
	FPTYPE    globaldiscards;      /**< For discard rate index */
	FPTYPE    globalcatches;
	FPTYPE    globalNcep;	       /**< For PBR index */
	FPTYPE    globalPBRcatcep;
	/*@}*/

	/**@name
	 * Fisheries assesment parameters and arrays
	 */
	/*@{*/
	FPTYPE ***EffortRecord;		   /**< Effort statistics on annual basis */
	FPTYPE ****CatchRecord;		   /**< Catch statistics on annual basis */
	FPTYPE **NAssess;			   /**< Assessment results */
	FPTYPE *estinitpop;			   /**< Estimated virgin biomass */

	char **NAssessNAME;		       /**< name of estimated assessment parameters and variables */

	FPTYPE    Assess_Tol;          /**< Fractional convergence tolerance of minimisation
									routine (Amoeba) for assessments */
	FPTYPE    Assess_Btol;         /**< Fractional convergence of BrefA calculations */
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
	FPTYPE  hist_only_timeout;	   /**< Day of run when the hist_only flag times out (so can have forced and dynamic periods) */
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
	FPTYPE	interest_rate;		   /* Interest rate to use in economic calculations */
	FPTYPE  high_price;			   /* Arbitary high price for species where quota exceeded - used in Holland ITQ model */
	int		ITQ_think_ahead;	   /* Flag indicating whether Dan Holland ITQ showing forethought */
	int		yr_horizon;			   /* Number years into the future fishers think during economic calculations */


	FPTYPE  shorecost;             /**< Costs of being ashore - if accumulated cash < than this then will not go to see
								      unless tot_marg_rent > 0 */
	FPTYPE  prop_leave;			   /**< Maximum proportion of the fleet that can leave in any non-buyout month */
	FPTYPE  prop_switch;		   /**< Maximum proportion of the fleet that can switch gears in any month */
	FPTYPE  prop_supp;			   /**< Maximum proportion of the fleet that can flexibility supplement gears in any month */
	FPTYPE  prop_boatbound;        /**< Lower bound on proportion of the starting fishery which remains over simulated period */
	FPTYPE ***SUBFLEET_ECONprms;   /**< Paramters per subfleet / vessel type */
	FPTYPE ***ECON_INDprms;		   /**< Paramters for calculation of economic indicators
								      based on ecological and harvest indicators using
									  functional responses defined by Gerry Geen and
									  Tom Kompas */
	FPTYPE ****QuotaAlloc;		   /**< Quota allocation for each subfleet of each fished group
									  (equivalent of Rich's Qallocation and purchasedQuota)
									  with entry 0 = owned, 1 = leased amounts,
									  2 = target classification (whether target/byproduct/unwanted)
									  3 = unit cost to catch (per kg), 4 = marginal profit value
									  5 = current catch, 6 = marginal rent, 7 = utility, */
	FPTYPE ****QuotaTrade;		   /**< Trades between different fisheries per species */
	FPTYPE ****EffortSchedule;	   /**< Monthly effort schedule with entry 0 = historical, 1 = expected
									  (equivalent of Rich's Eschedule) */
	FPTYPE *****BlackBook;		   /**< Monthly historical catch record */
	FPTYPE *****SpatialBlackBook;  /**< Spatial historical effort record */
	FPTYPE ****MargProfit;		   /**< Monthly marginal profit record */
	FPTYPE ****MargRent;		   /**< Monthly marginal rent record */
	FPTYPE ****MonthAlloc;		   /**< Monthly allocations of fishing effort and expected catch */
	FPTYPE ****BoxAlloc;		   /**< Array used in effort allocation calculations */
	FPTYPE ****SpatialCPUE;		   /**< Spatial CPUE map */
	FPTYPE ****SpatialVPUE;		   /**< Spatial VPUE map */
	FPTYPE ****SpatialDisPUE;	   /**< Spatial discards map */
	FPTYPE ***MARKETprms;		   /**< Market specific parameters - usually to do with fish prices */
	FPTYPE ***MARKETmonth;		   /**< Month specific market parameters - to capture seasonality
									  in prices due to demand cycles */
	FPTYPE *FUELprms;		       /**< Fuel specific parameters - usually to do with fish prices */
	FPTYPE *FUELmonth;			   /**< Month specific fuel parameters - to capture seasonality in fuel prices */
	int **Trades;				   /**< Record of number of trades per month */
	int ***EffortTrades;			/**< Record of number of effort trades per month at a fishery level */

	FPTYPE *****ECONexprice;	   /**< Region specific prices */

	int	   GDP_id;				   /**< GDP entry id */
	int	   FuelCost_id;			   /**< Fuel cost entry id */
    FisheryTimeSeries *tsGDP;      /**< GDP time series (one for entire model) */

	FPTYPE recon_buffer;		   /**< Size of minimum reconciliation of quota for ITQ */
	FPTYPE effort_reduction;       /**< Proportion of boats that don't fish each month once debt is crippling */
	FPTYPE cripple_nboat;		   /**< Proportion of boats that leave the fishery once debt is crippling */
	int cripple_period;			   /**< Number of months before debt considered crippling */
								   /**< Coefficients for Newell et al lease price model */
	FPTYPE price_Coefft;
	FPTYPE price_CoefftSq;
	FPTYPE cost_Coefft;
	FPTYPE prev_fill_Coefft;
	FPTYPE prev_fill_CoefftSq;
	FPTYPE part_fill_Coefft;
	FPTYPE part_fill_CoefftSq;
	FPTYPE bind_Coefft;
	FPTYPE tac_trend_Coefft;
	FPTYPE const_Coefft;
	FPTYPE GDP_Coefft;

	FPTYPE minValue;			  /**< Minimum value (cents) of a fish per kg */

	FPTYPE decom_return_coefft;	   /**< Coefficients for vessel exiting model - from Thebaud et al 2006 */
	FPTYPE resale_coeff;
	FPTYPE decom_crew_coefft;

	FPTYPE switch_return_coefft;   /**< Coefficients for vessel fleet switching - from Guyader 2002,
								      with modifications inspired by Thebaud et al 2006 formulations */
	FPTYPE switch_coefft;

	FPTYPE min_size_buffer;		   /**< Minimum bound (on boat size - as a proportion of boat_size_id value)
								      of boats allowed in a subfleet */
	FPTYPE max_size_buffer;		   /**< Maximum bound (on boat size - as a proportion of boat_size_id value)
								      of boats allowed in a subfleet */

	FPTYPE new_return_coefft;	   /**< Coefficients for buying a new vessel - inspired by Guyader 2002,
								      and Thebaud et al 2006 formulations */
	FPTYPE new_coefft;

	FPTYPE perm_coefft;			   /**< Coefficients for cost of permanent leasing quota vs temporary lease */
	FPTYPE buy_coefft;			   /**< Coefficients for cost of buying quota vs temporary lease */

	FPTYPE targetscale;			   /**< Scalar on CPUE distribution so weight for targeting */
	FPTYPE prop_within;			   /**< Proportion of quota filled when start seeking more */
	FPTYPE prop_spareend;		   /**< Proportion of quota filled when no longer willing to trade quota */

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
	FPTYPE smallsize;			   /**< individual size of smallest vertebrate (for size spectra calcs) */
	FPTYPE largesize;			   /**< individual size of largest vertebrate (for size spectra calcs) */

	FPTYPE *ecolindx;			   /**< ecological performance measures (other biomass) */


	FPTYPE **econindx;		       /**< socioeconomic performance measures */
	FPTYPE **portindx;		       /**< port-based socioeconomic performance measures */

	char **ecolindxNAME;		   /**< name of ecological performance measures (other biomass) */


	char **econindxNAME;		   /**< name of socioeconomic performance measures */
	char **SUBFLEETeconindxNAME;   /**< subfleet specific socioeconomic parameters and performance measures */
	char **portindxNAME;		   /**< name of port-based socioeconomic performance measures */

	FPTYPE tepcoefft;			   /**< Coefficient for TEP impacts on social acceptance index */
	FPTYPE sharkcoefft;			   /**< Coefficient for shark impacts on social acceptance index */
	FPTYPE habcoefft;			   /**< Coefficient for habitat impacts on social acceptance index */
	FPTYPE enforce_coefft;		   /**< Coefficient for enforcement costs of spatial vs TAC management */

	/**< Bycatch incentive parameters */
	int UsingEffortIncentive;		/**< Flag indicating whether using effort-based incentives */
	int BycatchCountDiscards;		/**< Flag indicating whether bycatch counts discards */
	int	TemporalBycatchAvoid;		/**< Flag indicating whether using economic penalties to encourage avoidance of bycatch, by
									       directing effort away from months where expecte high bycatch */
	int SpatialBycatchAvoid;		/**< Flag indicating whether using economic penalties to encourage avoidance of bycatch, by
									       directing effort away from locations where expecte high bycatch */

	int renewTrade;					/**< Flag indicating whether to refresh the trade matrix */

	/**< Linking model parameters */
	//FPTYPE *ConvertPRM;			   /**< parameters for linking to models like EwE - loaded from server app */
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
FPTYPE 	**dvol, ***dtr;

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
int		createBMDataFile(char *name, MSEBoxModel *bm, int dtype);
int		createBMSummaryDataFile(char *name, MSEBoxModel *bm);
int	    readkeyprm_darray_checked(FILE *fp, int entry_type, char *key, FPTYPE **p, int *size, int verifsize);
int 	readkeyprm_iarray_checked(FILE *fp, int entry_type, char *key, int **p, int *size, int verifsize);
void    alloc_names(MSEBoxModel *bm);
void    readBMEpiData(int fid, int dump, MSEBoxModel *bm);
void    readBMEpiInfo(int fid, MSEBoxModel *bm);
void	readBMphysData(int fid, int dump, MSEBoxModel *bm, FILE *llogfp);
void	readBMphysInfo(int fid, MSEBoxModel *bm);
void	readBMTracerData(int fid, int dump, MSEBoxModel *bm);
void	readBMTracerInfo(int fid, MSEBoxModel *bm);
//void	readBMDiagInfo(int fid, MSEBoxModel *bm);
void	readBMFisheriesInfo(int fid, MSEBoxModel *bm);
void    read_bm_ts(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, char *varname, char *varunit, int *id, void (*err)(char *format, ...) );
void    read_bm_ts_rewind(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, char *varname,
				char *varunit, int *id, int *rid, void (*err)(char *format, ...));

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
//void	Distance_to_Port(MSEBoxModel *bm);
void    hydro_init(MSEBoxModel *bm);
void    tempsalt_init(MSEBoxModel *bm);
void	initAssess(MSEBoxModel *bm, FILE *llogfp);
void    initEconomic(MSEBoxModel *bm, FILE *llogfp);
void	initManage(MSEBoxModel *bm, FILE *llogfp);
void    initPhysics(MSEBoxModel *bm);
void 	freePhysics(MSEBoxModel *bm);
void    closeHydroFinal(MSEBoxModel *bm);
void    close_tempsalt(MSEBoxModel *bm, int index);
void 	closeTempSaltFinal(MSEBoxModel *bm, int index);

void    setAssessNameID(MSEBoxModel *bm);
void    setEconIndxNameID(MSEBoxModel *bm);
void	setfisheryNameID(MSEBoxModel *bm);
void	setfisheryParamNameID(MSEBoxModel *bm);
void    setPortIndxNameID(MSEBoxModel *bm);
void	setspNameID(MSEBoxModel *bm);
void    sourcesink_init(MSEBoxModel *bm);
void 	freeSourceSink(MSEBoxModel *bm);

/* Run time library call prototypes */
void    physics(MSEBoxModel *bm, FPTYPE ***newwc, FPTYPE ***newsed, FILE *llogfp);

/* Box and layer accounting prototypes */
int     diagIndex(DiagInfo *dinfo, int n, char *name);
int     epiIndex(EpiInfo *einfo, int n, char *name);
int		fstatIndex(FstatInfo *finfo, int n, char *name);
int     ext_trIndex(void *dummy, char *name);
int     ext_xyztoijk(void *dummy, FPTYPE x, FPTYPE y, FPTYPE z, int *i, int *j, int *k);
int     sedzbtok(FPTYPE z, Box *bp);
int     trIndex(TracerInfo *tinfo, int n, char *name);
int     wczbtok(FPTYPE z, Box *bp);
int     xytobox(FPTYPE x, FPTYPE y, MSEBoxModel *bm);
void    boundaries(MSEBoxModel *bm, FPTYPE ***newwc, FPTYPE ***newsed, FILE *llogfp);
void    dz_from_volume(MSEBoxModel *bm);
void    nz_from_nomdz(MSEBoxModel *bm);
void    layer_coords(MSEBoxModel *bm, FILE *llogfp);
void    sed_layer_coords(SedModel *sm);
void    setIndexBM(MSEBoxModel *bm);
void    volume_from_dz(MSEBoxModel *bm);

/* Physical routine prototypes */
FPTYPE  bioprofile(MSEBoxModel *bm, FPTYPE z, FPTYPE scale);
void    deposit(MSEBoxModel *bm, Box *bp, FPTYPE *m, FPTYPE **newwc, FPTYPE **newsed, FILE *llogfp);
void    sedprops(MSEBoxModel *bm);
void    transfer_sed(SedModel *sm, int src_k, int dst_k, FPTYPE a);
void    vertgeom(MSEBoxModel *bm, FILE *llogfp);

/* Warning and testing prototypes */
void    check_vals(MSEBoxModel *bm, FPTYPE ***val, int nz, char *msg);

/* Fisheries related prototypes */
void	Annual_Assess_Schedule(MSEBoxModel *bm, FILE *llogfp);
void	Assess_resources(MSEBoxModel *bm, FILE *llogfp);

void	setSPid(MSEBoxModel *bm);

void	Manage_Visit_Council(MSEBoxModel *bm, FILE *llogfp);
//void    Harvest_Update_Habitat_Overlap(MSEBoxModel *bm, int b);
//void    Harvest_Update_Temp_Catch_Array(MSEBoxModel *bm, FILE *llogfp);

/* Sampling error routines */
FPTYPE  Add_Error(int er_case, FPTYPE true_val, FPTYPE a, FPTYPE v);
double  Get_Physical_Sampled_Value(MSEBoxModel *bm, int sample, int zone);
double 	Get_Physical_Sampled_SD(MSEBoxModel *bm, int sample, int zone);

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
void 	Output_TemporalCatches(MSEBoxModel *bm);
void	Output_EffortSchedule(MSEBoxModel *bm);
void    Output_Port_Meas(MSEBoxModel *bm);
void	Output_RealisedSchedule(MSEBoxModel *bm);
void	Output_Trades(MSEBoxModel *bm);
void	Textfile_Dump(MSEBoxModel *bm, FILE *llogfp);

/* Memory allocation routines */
FPTYPE  *****d_alloc5d(long int n1, long int n2, long int n3, long int n4, long int n5);
void    d_free5d(FPTYPE *****ppppp);

/* Memory freeing routines (for shutdown) */
void    freeAssess(MSEBoxModel *bm);
void    freeBMDiagInfo(MSEBoxModel *bm);
void    freeBMEpiInfo(MSEBoxModel *bm);
void    freeBMFisheriesInfo(MSEBoxModel *bm);
void    freeBMphysInfo(MSEBoxModel *bm);
void    freeBMTracerInfo(MSEBoxModel *bm);

void    freeEconomic(MSEBoxModel *bm);
void    modelshutdown(MSEBoxModel *bm);


