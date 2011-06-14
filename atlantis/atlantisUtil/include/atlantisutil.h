
/**
 * \defgroup atUtil atUtil
 *
 * The utility module of Atlantis
 *
 */
/**
 *
 */
/**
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
 *	15/01/2009 Bec Gorton
 *	Moved the spawning and aging parameters into the functional group structure. It might be good
 *	to move these into a better place later.
 *
 * 	05/03/2009 Bec Gorton
 * 	Added the remin, brokenDown and solDON variables to the InvertProps structure. These are used by the
 * 	DR, DC and DL groups.
 *  Added the FunctGroupArray[guild].isDetritus flag to simplify code where we want to exclude detritus groups.
 *
 *  22-04-2009 Bec Gorton
 *  Added the following new invert_types:
 *	CARRION,
 * 	MICROPHTYBENTHOS,
 *  DINOFLAG
 *  Changed the isvertical to isMobile. Split the isharvested into isimpacted and isfished.
 *  Added the isSiliconDependant, silicon tracer second tracer and second tracer index to the FunctGroupArray structure.
 *  Added the debugIndex to the PhysioChem structure so that it can be used to reference the tracer value in the debug values array.
 *  This mean i can almost get rid of the nutrient tracer guild values defined in AtlantisBoxModel.h
 *
 *
 *	10-06-2009 Bec Gorton
 *	Added the SEAGRASS invertebrate group.
 *
 *	16-06-2009 Bec Gorton
 *	Added a flag to the FunctGroupArray that is used to indicate if the group eats detritis. This is used in the atecology code
 *	in the reminNet calculations.
 *
 *	30-06-2009 Bec Gorton
 *	Moved the SpeciesParamStruct structure into this header so it can be used to read in the fishery parameters.
 *
 *	28-10-2009 Bec Gorton
 *	Added the isTAC functional group variable.
 *
 *	30-10-2009 Bec Gorton
 *	Added the Util_Close_Output_File function.
 *
 *	05-11-2009 Bec Gorton
 *	Merged with trunk - Added support for the species specific Tcorr value to be stored in the FunctGroupArray structure for
 *	use in reproduction calculation.
 *
 *	29-01-2010 Bec Gorton
 *	Updated the header files that are included. Moved the hash structured used by the old parsing code into a new header called
 *	atHashUtil.h so these are not included in all libraries when not required.
 *	Added the tracer variables to the FunctionalGroupStruct to allow generalisation of the code that calculates the harvest tracers.
 *
 *	07-04-2010 Bec Gorton
 *	Add a couple of new flags to the FunctGroup structure:
 *		isInfauna - true if invert_type is SM_INF or LG_INF
 *		isEpifauna - true if invert_type is one of the filter feeder groups, phytoben, seagrass or MB.
 *		isPrimaryProducer - true if the group is a primary producer.
 *
 *	22/02/2011 Bec Gorton
 *		Updated the vert code to use the preyEaten array in the processProps instead of having a seperate array for the vertebrates.
 *		Removed the isConsumer flag from the functional group structure - can just use the isPredator flag set in the FG input file.
 */

/* Prototypes for routines used in this file */
int 	Check_Value(char *paramString, FPTYPE value, int checkType);

/**************************************************************************
Functional group ********************************************************/


typedef enum
{
	AGE_STRUCTURED,
	AGE_STRUCTURED_BIOMASS,
	BIOMASS
}GROUP_TYPES;

typedef enum {
	UNDEFINED = -1,
	BIRD,
	MAMMAL,
	SHARK,
	FISH,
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
    REF_DET,
    CARRION,
    MICROPHTYBENTHOS,
    DINOFLAG,
    SEAGRASS,
    NUM_INVERT_TYPES
}INVERT_TYPES;

typedef struct {
    INVERT_TYPES invert_type;
    char *str;
}invertTypesStruct;

/**
 * \brief The cohort level data storage.
 *
 *
 *
 */
//TODO Add units for all of these parameters. Need to make sure that the units are the same for all
// uses of the variables. Worried that inverts and vert have different units.
typedef struct {



    FPTYPE dead; 			/* Death due to fishing. Need to list units*/
    FPTYPE deadGlobal;
    FPTYPE grow[2];			/** Growth in RN and SN of the vertebrates - set in Do_Vertebrate_Living */

    FPTYPE mortality;		/* More invert type deaths. */
    FPTYPE growth;			/** Non-vertebrate growth value */
    FPTYPE grazing;			/** Set in Invert_Activities - the sum of the GrazeLive value and the DL and DR grazed */
    FPTYPE lysis;

    FPTYPE prodnDR;
    FPTYPE prodnDL;
    FPTYPE releaseNH;
    FPTYPE uptakeNH;


	/* Size of fish eating invertebrates (needed here as required in ecology
	 * and assessment libraries
	 */
    FPTYPE sn;

    FPTYPE preyEaten[3];			/** Prey eaten in each habitat type */
    FPTYPE preyEatenGlobal[3][3];


    FPTYPE transDR;

}ProcessProps;


/* The structure used to store the box layer data.
 */

typedef struct {
	FPTYPE ***DebugInfo; /**< Array to store debug variable term values */
	FPTYPE ***DebugFluxInfo; /**< Array to store debug flux values */

	FPTYPE **NutsProd; /* Array of nutrients produced in current time-step */
	FPTYPE **NutsLost; /* Array of nutrients lost in current time-step */
	FPTYPE ***NutsProdGlobal; /* Array of nutrients produced only in it_count == 1

	 that need to carry through adaptive time-steps */
	FPTYPE ***NutsLostGlobal; /**< Array of nutrients lost only in it_count == 1
	 that need to carry through adaptive time-steps */
	FPTYPE **DetritusProd; /**< Array of detritus produced in latest time-step */
	FPTYPE **DetritusLost; /**< Array of detritus lost in latest time-step */
	FPTYPE ***DetritusProdGlobal; /**< Array of detritus produced only in it_count == 1
	 that need to carry through adaptive time-steps */
	FPTYPE ***DetritusLostGlobal; /**< Array of detritus lost only in it_count == 1
	 that need to carry through adaptive time-steps */

	FPTYPE *localWCTracers;
	FPTYPE *localSEDTracers;
	FPTYPE *localEPITracers;
	FPTYPE *localWCFlux;
	FPTYPE *localSEDFlux;
	FPTYPE *localEPIFlux;
	FPTYPE *localDiagTracers;
	FPTYPE *localDiagFlux;
	FPTYPE *localFishTracers;
	FPTYPE *localFishFlux;

    FPTYPE PB_DL;
    FPTYPE PB_DR;

	FPTYPE BB_DL;
	FPTYPE BB_DR;

    FPTYPE sDLscale, sDRscale, sDCscale;
    FPTYPE DLscale, DRscale, DCscale;

	FPTYPE DIN;
	FPTYPE DINs;

	FPTYPE Remin;
	FPTYPE Nitrification;
	FPTYPE DONremin;
	FPTYPE Denitrification;


} BoxLayerValues;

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
    int migrationID;					/**< */
    int isImpacted;						/**< True if the functional group is impacted by fishing.*/
    int isFished;						/**< True if the functional group is fished.*/
    int isTAC;							/**< True if the functional groups is under a TAC */
    int isProducer;                     /**< True if this functional group produces */
    int isCover;                        /**< True if this functional group is a cover species */
    int isGrazer;                       /**< True if this functional group is a grazer */
	int isPredator;
	int isAssessed;
	int isBacteria;
	int isInfauna;
	int isEpiFauna;
	int isPrimaryProducer;
	int isMicroFauna;
	int isMacroFauna;		/**< True if the group thieves catch */
	int isOncePerDt;					/**< True if this functional group is only executed once per time step */
	int isWCActiveOnly;					/**< True if a phytoplankton group - so mortality in watercolumn not stored in diagnostics (as typically annoyed) */
	int isDetritus;						/**< true if the group is either DR. DL or DC*/
	int isDetritusEater;				/**< true if the group eats DR or DL*/
    int isSiliconDependant;            /**< If True then silicon is traced for this group */
	FPTYPE secondNutrient;
    int    secondNutrientTracerIndex;
    int preyID;                         /**< This will be removed when the prey code is rewritten to standardise the group index values */
    GROUP_TYPES groupType;

    HABITAT_TYPES habitat_type;	               /**< The functional group habitat type */
    INVERT_TYPES invert_type;		        /**< If this is a group if inverts then what type of invert is it.
											This might be changed to allow for vert types if necessary */
    FPTYPE Tcorr;	/** Temperature correction value for this functional group */
    int habitatCoeffs[3]; /* If the group resides in the habitat then this value will be 1.0, else it will be 0.0 */


	/************************************************************************************************/
    /* Invertebrate values */
    int *totNTracers;		// Only used for inverts.
    int *prodnTracers;		// Only used for inverts.
    int *GrazingTracers;	// Only used for inverts.
    int CoverTracer;
    int coverID; 			/* The index of the group in the coveramt array */

    FPTYPE *C_T15;
    FPTYPE *C_T15_per_day;
    FPTYPE *mum_T15;
    FPTYPE *mum_T15_per_day;

    /* Additional properties */
    FPTYPE uptakeDL;
    FPTYPE uptakeDR;
    FPTYPE prodnDON;	/* used by bacteria */

	FPTYPE maxPhagotrophy;	/* Used for DF */
	FPTYPE chl;		/* Used by primary producers - then used to update the Chl_a tracer */
    FPTYPE nitrif;	/* used by pelagic bacteria */

    FPTYPE brokenDown;	/* value required for detritus and sed bacteria and DC*/
    FPTYPE remin;		/* Used by detritus */
    FPTYPE solDON;		/* Used by detritus */

    /**@name
     *          Used for primary producers.
     */
    /*@{*/
	int Light_Adaptn_TracerID;
	FPTYPE SP_IRR;

	/************************************************************************************************/
	/* Age structured biomass group values */
	/* Migration parameters. These are stored per cohort for each of the groups that migrate. */
	int *SpawnNow;
	int *AgeNow;
	FPTYPE **INVpopratio;
	FPTYPE **tempINVpopratio; /* This might be better as a structure instead of an array */

	/************************************************************************************************/
    /* Values for fished groups */
    int *CaughtByFisheryTracers;
    int *DiscardedByFisheryTracers;
    int totCatchTracer;
    int totRecCatchTracer;
    int totDiscardsTracer;

	/************************************************************************************************/
    /** Vertebrate values */
    int *structNTracers;				/**< The array of structural nitrogen tracer indices.*/
    int *resNTracers;					/**< The array of residual nitrogen tracer indices.*/
    int *NumsTracers;
    int *GrowthTracers;
    int *EatTracers;
    int *CatchTracers;
    int *DiscardTracers;
    int SpawnSizeTracer;

    /** Used in the assessment module - moved here to save memory so we don't allocate huge arrays for groups where
     * there is no fishing.
     */
    FPTYPE ***SizeDiscard; /**< Sampled discards */
    FPTYPE ***SizeCaught;

    FPTYPE *FSPB; /* Spawning ogives for vertebrates */
    FPTYPE *scaled_FSPB; /* Spawning ogives for vertebrates */

    /* For the vertebrate eaters, set bounds on juvenile and adult size (upper and lower
	bounds on structural weight) so can determine which grey groups can fit through
	their gapes. */
	int spMinMax[4];


    FPTYPE ***AGEnewden;
    FPTYPE ***agingVERT;
    FPTYPE ****boxVERTpopratio;


	/************************************************************************************************/

    /* Cohort level properties */
    ProcessProps *processProps;

    int (*biologicalProcessFunction)(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort,
    		BoxLayerValues *boxLayerInfo);

    /* Parameters associated with linking to other models */
    int isExported;
    int isImported;
    DATA_TYPES exportType;

    /**
     *  The species parameters
     *  There are two separate arrays here. The majority of parameters are cohort independent. These are stored in speciesParams.
     *  The params that are defendant are stored in cohortSpeciesParams.  If the group is a age structured biomass group then there are values for adult and juv.
     *  Otherwise (age structured and biomass groups) only one value is stored per group and it is stored in the cohort = 0 position.
     *
     * */
    FPTYPE *speciesParams;
    FPTYPE **cohortSpeciesParams;

    /**
     * The array that is used to store information about which groups eat what and where.
     * The dimensions of this array are [cohort][prey][habitat]
     * Unlike the bm->spSPVERTeat array no information about the prey age is stored.
     *
     *
     */
    FPTYPE ***pSPEat;


    /* Clearance and max growth rates. */
    FPTYPE *SP_C;
    FPTYPE *SP_C_per_day;
    FPTYPE *mum;			 /**<Max growth rate */
    FPTYPE *mum_per_day;			 /**<Primary producer growth */
    FPTYPE *scaled_mum;



    /* Vertical distribution */
    FPTYPE ***distrib_VERTICAL;


    FPTYPE *CLEAR;			/** Clearance rate */
    FPTYPE *GrazeLive;		/** Biomass of live prey */


}FunctionalGroupStruct;
FunctionalGroupStruct *FunctGroupArray;


/**
 *	The structure that is used to store information about each physioChem tracer
 *	in the model.
 */
typedef struct {
	char name[200];					/**< The verbose name */
	int isExported;					/**< If TRUE then the tracer can be exported to another model */
    DATA_TYPES exportType;			/**< The tracer export type. Only valid if isExported is TRUE */

    int *tracerIndex;				/**< The tracer index.*/
	int diagTol;					/**< flag of tolerance checking variable, 1=yes, 0=no,
										2=do only once a timestep, 3=do once a timestep
										and don't reset to minpool */
	int diagFlux;					/**< flag of diagonostic variable, 1=yes, 0=no */
	int diagBiol;					/**< flag indicating whether flag_id sensitive, 1=yes, 0=no */
	int debugIndex;					/**< The index of this tracer in the debugFluxInfo array
									 * This is set in Add_Phyio_Chem_Tracer.
									 */


    HABITAT_TYPES habitat_type;

    /** The rate of change function - this is used to calculate the flux of the tracer */
    void (*ROCFunction)(MSEBoxModel *bm, FILE *llogfp, int processType, int index, BoxLayerValues *boxLayerInfo);

}PhysioChemStruct;
PhysioChemStruct *PhysioChemArray;


/**
 *	The structure that is used to store information about each functional group
 *	in the model.
 */
typedef struct {
    char fisheryCode[20];					/**< The code used to identify this fishery in the input files */
	char name[200];						/**< The verbose name */
	int index;

	int totalEffortTracer;
	int averageCatchSizeTracer;
	int isRec;

}FisheryStruct;
FisheryStruct *FisheryArray;

extern char *cohortStrings[];

void Free_Functional_Group_Memory(MSEBoxModel *bm);
void Free_Fishery_Def_Memory(MSEBoxModel *bm);
void Output_Tracer_Arrays(MSEBoxModel *bm, FILE *llogfp);
