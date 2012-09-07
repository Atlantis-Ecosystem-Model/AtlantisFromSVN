/**
 * \defgroup atUtil atUtil
 *
 * The utility module of Atlantis
 *
 *
 */
/**
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *  Revisions:
 *
 *  06-06-2008 Bec Gorton
 *
 *  Added isProducer, isGrazer, isPrey and isCover to the functional group structure.
 *
 *  11-06-2008 Bec Gorton
 *  Added the functional group full name.
 *
 *  19/08/2008 Bec Gorton
 *  Added preyID to the FunctGroup array. This will eventually be removed.
 *
 *	09/09/2008 Bec Gorton/Beth Fulton
 *	Added the PhysioChemStruct to store information about the Physio/Chemical tracers/
 *	Changed the tracerIndex value to be a pointer to the orginal tracer index. Eventually
 *	we will hopefully be able to get rid of the original tracer index values like NH_i
 *  and just store the tracer in the PhysioChemStruct structure instead of a reference. But this
 *	will work for now.
 *
 *	16-08-2009 Bec Gorton
 *	Added support for the species specific Tcorr value to be stored in the FunctGroupArray structure for
 *	use in reproduction calculation.
 *
 *
 *
 *
 *
 */

#ifdef _WIN32
	#ifdef ATLANTIS_SVN
		//#include "atlantisSVN.h"
		#define ATLANTIS_REVISION "Unknown"
	#else
		#define ATLANTIS_REVISION "Unknown"
	#endif
	#define FOLDER_SEP "\\"
#else
	#ifndef ATLANTIS_REVISION
		#define ATLANTIS_REVISION "Unknown"
	#endif
	#define FOLDER_SEP "/"
#endif

/*Global variables */
extern int verbose;
extern int fishtest;
extern int killed;
extern int do_biology;
extern int do_physics;
extern int do_assess;
extern int do_manage;
extern int do_economics;
extern int do_CLAMLinkage;

extern FILE *logfp;
extern FILE *haltfp;

/* Storage for new values at each time step */
FPTYPE ***newwctr; /* new water column tracer */
FPTYPE ***newsedtr; /* new sediment tracer */

extern FPTYPE X_SiN;

void    Usage(void);
void    setkill(void);

void    setupMSEBoxModel(int argc, char *argv[], MSEBoxModel *bm);


/* Prototypes for routines used in this file */

void    set_up_vvdistrib(MSEBoxModel *bm);
int checkArray(double **p, int sized, int entry_type, char *key);
int valueCheck(char *paramString, double value, int checkType);
int skipToKeyEndNoRewind(FILE *fp, char *key);
char *getFisheryName(MSEBoxModel *bm, int fisheryIndex);
int getFisheryIndex(MSEBoxModel *bm, char *str);
int getTracerID(MSEBoxModel *bm, char *tracerName);
FPTYPE Get_Change_Scale(MSEBoxModel *bm, int num_changes, FPTYPE **changeArray);
FPTYPE Get_Accumulative_Change_Scale(MSEBoxModel *bm, int num_changes, FPTYPE **changeArray);
void Copy_Change_Values(MSEBoxModel *bm, double **originalArray, double **newArray, int size, double start, double period, double mult);

/** Array function2 **/
void Init5DArrayDouble(double ****array, int dim1, int dim2, int dim3, int dim4, int dim5, double value);
void Init4DArrayDouble(double ****array, int dim1, int dim2, int dim3, int dim4, double value);
void Init3DArrayDouble(double ***array, int dim1, int dim2, int dim3,  double value);
void Init2DArrayDouble(double **array, int dim1, int dim2,  double value);
void Init1DArrayDouble(double *array, int dim1, double value);

double *AllocInit1DArrayDouble(int dim1, double value);
double **AllocInit2DArrayDouble(int dim1, int dim2, double value);
double ***AllocInit3DArrayDouble(int dim1, int dim2, int dim3, double value);
double ****AllocInit4DArrayDouble(int dim1, int dim2, int dim3, int dim4, double value);
double *****AllocInit5DArrayDouble(int dim1, int dim2, int dim3, int dim4, int dim5, double value);

void Init5DArrayInt(int ****array, int dim1, int dim2, int dim3, int dim4, int dim5, int value);
void Init4DArrayInt(int ****array, int dim1, int dim2, int dim3, int dim4, int value);
void Init3DArrayInt(int ***array, int dim1, int dim2, int dim3,  int value);
void Init2DArrayInt(int **array, int dim1, int dim2,  int value);
void Init1DArrayInt(int *array, int dim1, int value);

int *AllocInit1DArrayInt(int dim1, int value);
int **AllocInit2DArrayInt(int dim1, int dim2, int value);
int ***AllocInit3DArrayInt(int dim1, int dim2, int dim3, int value);
int ****AllocInit4DArrayInt(int dim1, int dim2, int dim3, int dim4, int value);
int *****AllocInit5DArrayInt(int dim1, int dim2, int dim3, int dim4, int dim5, int value);

void output1DArrayInt(FILE *fp, int *array, int dim1, char *name);
void output1DArray(FILE *fp, double *array, int dim1, char *name);
void output2DArray(FILE *fp, double **array, int dim1, int dim2, char *name);
void output2DArrayInt(FILE *fp, int **array, int dim1, int dim2, char *name);
void output3DArray(FILE *fp, double ***array, int dim1, int dim2, int dim3, char *name);
void output3DArrayInt(FILE *fp, int ***array, int dim1, int dim2, int dim3, char *name);
void output4DArray(FILE *fp, double ****array, int dim1, int dim2, int dim3, int dim4, char *name);
void output5DArray(FILE *fp, double *****array, int dim1, int dim2, int dim3, int dim4, int dim5, char *name);


/*********************************************************************\\**
\struct

\brief This structure is used to parse the input bgm files.

The input files are converted to contain start and end tags around each parameter group.

When the input files are parsed each of the tags in the given array of TagParamStruct structures is
searched for. The function pointed to by checkSetupFP is called before any of the data within the
tag is parsed. This function will insert each of the required parameter token into the hash table.
The fp function is called for each parameter token between the start and end tag. The flag is set
in the hash table for this paramter token to indicate that this token was sucessfully found.
Once all the parameter tokens are parsed the hash table is check to make sure that
each required parameter token was found for this parameter group.

 *	The structure used to parse input gilrd.
 *	These structures have two purposes:
 *
 *		1. File coversion.
 *
 *		The file conversion process parses the specified input file and searches
 *		for lines that match any of the
 *
 *
 */
typedef struct {
    char        tag[50];        // The tag to insert
    void		(*fp)(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);		// Function pointer
    hash *		(*checkSetupFP)(MSEBoxModel *bm);		// Function pointer
} TagParamStruct;

void at_addTag(TagParamStruct *paramStructArray, int *index, char *tag, void (*fp)(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp),hash *(*checkSetupFP)(MSEBoxModel *bm)) ;

hash *at_initHashTable(int *index, int size, HashArrayStruct **arrayStrings);
void at_addToHash(HashArrayStruct *arrayStrings, int size, int index, hash *hash_fp, char *str);
void at_addToHash_new(HashArrayStruct *arrayStrings, int size, hash *hash_fp, char *str);
void at_buildArrayStruct(HashArrayStruct *arrayStrings, int *index, char *paramString);
void at_checkHashTable(HashArrayStruct *arrayStrings, int size, char *str);

void at_readParams
(
	MSEBoxModel *bm,
	FILE *inputFP,
	int startIndex,
	int endIndex,
	TagParamStruct *paramStructArray,
	HashArrayStruct **hashStringsArray,
	int *hashArraySize,
	char *errorStr
);

/**************************************************************************
Functional group ********************************************************/

typedef enum
{
	WC,
	SED,
	EPIFAUNA
}HABITAT_TYPES;


typedef enum
{
	AGE_STRUCTURED,
	AGE_STRUCTURED_BIOMASS,
	BIOMASS
}GROUP_TYPES;

typedef enum {
	UNDEFINED_TYPE = -1,
    LG_PHY,
    SM_PHY,
    SM_ZOO,
    LG_ZOO,
    CEP,
    PWN,
    PL_BACT,
    SED_BACT,
    SM_INF,
    LG_INF,
    SED_EP_FF,
    SED_EP_OTHER,
    MOB_EP_OTHER,
    PHYTOBEN,
    LAB_DET,
    REF_DET
}INVERT_TYPES;

typedef struct {
    INVERT_TYPES invert_type;
    char *str;
}invertTypesStruct;



/*********************************************************************\\**
 * \struct
 *
 * \brief Structure to store the properties associated with invertebrate functional
 *	groups.
 *
 *	Most of these are read in from the biology input file or calculated during
 *	the bio process functions.
 *
 *	Any temporary properties should also be stored here instead of using global
 *	variables. This will mean we can reduce the number of parameters passed to
 *	and from functions and allow easy debugging as we can just dump states of
 *	functional groups before and after process functions to check that things are
 *	calculated correctly.
 *
 */
typedef struct {

    /* These are temporary variables that are calculated during the process functions */
	double uptakeNH;
	double uptakeNO;
	double uptakeSi;
	double uptakeFe;
    double uptakeDL;
    double uptakeDR;

    double releaseNH;
    double prodnDR;
    double prodnDL;
    double prodnDON;

	double maxPhagotrophy;
	double hN;
	double chl;
	double grazeTot;
   // double grazing;
    double nitrif;

	double transDR;
	double BGgrazeSed;
    double availBB;

    /**@name
     *          These parameters are read in from the biology input file
     */
    /*@{*/
	double mum;                /**<Primary producer growth */
	double mum_T15;
	double SP_C;
	double C_T15;
	double vl;
	double ht;
	double KN;		             /**< Primary producer nutrient requirements */
	double KS;
    double KF;
    double KI_T15;	         /**< Primary producer light requirements */
    double KI;
    double KLYS;				/* Lysis rate of microalgaes */
	int Light_Adaptn_TracerID;
	double SP_IRR;
    double mD;                  /* Oxygen mortality (based on depth and the oxygen horizon) */
    double mO;                  /* Oxygen mortality based on ambient oxygen */
	double mS;
	//double KDEP;
	double KO2;
	double KO2LIM;
	int flagLim;

	// Extra params to do with epiphytes on seagrass - Savina model
	double KNepi;
	double KI_L_T15;	/* KI for the leaves at 15 degress C */
	double KI_L;		/* KI for the leaves at after correction for temperature at current location */
	double Kext;
	double Ksub;
	double KsubEpi;
	double Ktrans;
	double mumEpi;
	double mumEpi_T15;


	/* Space restrictions for sedentary (epibenthic) groups and deposit feeders */
	double max;
	double low;
	double thresh;
	double sat;

	/* Size of fish eating invertebrates (needed here as required in ecology
	 * and assessment libraries
	 */
	double sn;

    /* Primary Producer values */
    double secondNutrient;
    int         secondNutrientTracerIndex;

    /* Co-efficents */
    double PelagicBactCoeff[3]; // There will be a value per habitat for each group.
    double SedBactCoeff[3]; // There will be a value per habitat for each group.

    double DetCoeff[3]; // There will be a value per habitat for each group.
  //  double LabDetCoeff[3]; // There will be a value per habitat for each group.
    double sedDetCoeff[3]; // There will be a value per habitat for each group.


}InvertProps;


typedef struct {

    double CLEAR;
    double GrazeLive;
    double dead;
    double grow[2];

    double mortality;
    double growth;
    double grazing;
    double lysis;
	//double nat_mort_est;
	//double mort_iterations;
	//double init_biomass;





}ProcessProps;
/**
 *	The structure that is used to store information about each functional group
 *	in the model.
 */
typedef struct {
    char groupCode[20];					/**< The code used to identify this functional group in the input files */
	char name[200];						/**< The verbose name */
    char diagName[200];                 /**< The verbose name */
    char fullName[200];                 /**< The functional groups full name */
    int diagTol;                      	/**< The tolerance of the diagnostic tracer */
    int index;							/**< The index of the functional group in arrays - might be able to get rid of this */
    int numCohorts;						/**< The number of age classes */
    int isVertebrate;					/**< TRUE if the group are vertebrates, FALSE if they are invertebrates */
    int isMobile;						/**< TRUE if the group can move out of current layer (either horizontally or vertically) using movement and migration code */
    int sp_geo_move;					/**< TODO: Find out what this is about */
    int moveID;							/**< This will be gone soon.*/
    int migrationID;					/**< */
    int isHarvested;					/**< True if the functional group is harvested.*/
    int isProducer;                     /**< True if this functional group produces */
    int isPrey;                         /**< True if this functional group is prey */
    int isCover;                        /**< True if this functional group is a cover species */
    int isGrazer;                       /**< True if this functional group is a grazer */
	//int isConsumer;
	int isOncePerDt;					/**< True if this functional group is only executed once per time step */
	int isWCActiveOnly;					/**< True if a phytoplankton group - so mortality in watercolumn not stored in diagnostics (as typically annoyed) */
    int isNitrogenDependant;    		/**< If True then nitrogen is traced for this group */
	int *ageGroupGuilds;				/**< This will be removed eventually. Will store the adult and juv guilds for the age structured biomass groups */
    int preyID;                         /**< This will be removed when the prey code is rewritten to standardise the group index values */
    int spawnID;
    GROUP_TYPES groupType;

    HABITAT_TYPES habitat_type;	               /**< The functional group habitat type */
    INVERT_TYPES invert_type;		        /**< If this is a group if inverts then what type of invert is it.
											This might be changed to allow for vert types if necessary */
    int *structNTracers;				/**< The array of structural nitrogen tracer indices.*/
    int *resNTracers;					/**< The array of residual nitrogen tracer indices.*/
    int *NumsTracers;
    int *GrowthTracers;
    int *EatTracers;
    int *CatchTracers;
    int *DiscardTracers;
    int SpawnSizeTracer;
    int *totNTracers;		// The _N tracer in the output file.
    int *prodnTracers;		// Only used for inverts.
    int *GrazingTracers;	// Only used for inverts.
    int CoverTracer;

	InvertProps *invertProps;
    ProcessProps *processProps;

    /* Parameters associated with linking to other models */
    int isExported;
    int isImported;
    DATA_TYPES exportType;

    /* Not sure if this will work but hopefully i will be able to cast the group type structures to this pointer */
    void *groupTypeProperties;

    int habitatCoeffs[3]; /* If the group resides in the habitat then this value will be 1.0, else it will be 0.0 */

    FPTYPE Tcorr;
    FPTYPE pHCorr;

}FunctionalGroupStruct;
FunctionalGroupStruct *FunctGroupArray;

/**
 *	The structure that is used to store information about each functional group
 *	in the model.
 */
typedef struct {
	char name[200];					/**< The verbose name */
	int isExported;					/**< If TRUE then the tracer can be exported to another model */
    DATA_TYPES exportType;			/**< The tracer export type. Only valid if isExported is TRUE */

    int *totTracers;				    /**< The array of tracer indices.*/
	int diagTol;					/**< flag of tolerance checking variable, 1=yes, 0=no,
										2=do only once a timestep, 3=do once a timestep
										and don't reset to minpool */
	int diagFlux;					/**< flag of diagonostic variable, 1=yes, 0=no */
	int diagBiol;					/**< flag indicating whether flag_id sensitive, 1=yes, 0=no */

    HABITAT_TYPES habitat_type;

}PhysioChemStruct;
PhysioChemStruct *PhysioChemArray;

void assignPhysioChem(MSEBoxModel *bm, FILE *llogfp);
void freePhysioChemMemory(MSEBoxModel *bm);

int readFunctionalGroupInput(MSEBoxModel *bm, char *fileName, FILE *llogfp);
void freeFunctionalGroupMemory(MSEBoxModel *bm);
void assignTracerArrays(MSEBoxModel *bm);


void outputEconomicData(MSEBoxModel *bm, FILE *fp);
void outputEcologyData(MSEBoxModel *bm, FILE *fp);
void outputAssessData(MSEBoxModel *bm, FILE *fp);
void outputManageData(MSEBoxModel *bm, FILE *fp);

void outputFVD(MSEBoxModel *bm, FILE *llogfp);
void outputTracer(MSEBoxModel *bm, FILE *llogfp);

void outputTracerArrays(MSEBoxModel *bm, FILE *llogfp);
void assignTracerArrays(MSEBoxModel *bm);
void outputTracerData(MSEBoxModel *bm, FILE *logfp);

FILE	*Util_fopen(MSEBoxModel *bm, const char *name, const char *mode);
int		Util_ncopen(const char *destFolder, const char* name ,int mode);

