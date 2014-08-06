/*
 * atFunctGroup.h
 *
 *
 *	Changes:
 *
 *	05-07-2012 Bec Gorton
 *	Added the detIndex to the FunctGroupArray structure.
 *
 *
 *  Created on: 03/08/2011
 *      Author: bec
 */

#ifndef ATFUNCTGROUP_H_
#define ATFUNCTGROUP_H_


/*
 * The different types of groups.
 */
typedef enum
{
	AGE_STRUCTURED,
	AGE_STRUCTURED_BIOMASS,
	BIOMASS
}GROUP_AGE_TYPES;


/**
 * The different group types that are supported.
 *
 */
typedef enum {
	BIRD,
	MAMMAL,
	SHARK,
	FISH,
	LG_PHY,
    SM_PHY,
    SM_ZOO,
    MED_ZOO,
    LG_ZOO,
    CEP,
    PWN,
    PL_BACT,
    SED_BACT,
    ICE_BACT,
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
    ICE_DIATOMS, //(diatoms)
    ICE_MIXOTROPHS, //(dinoflagellates)
    ICE_ZOOBIOTA, 	//(small zooplankton)
    SEAGRASS,
    NUM_GROUP_TYPES
}GROUP_TYPES;


/**
 *	The structure that is used to store information about each functional group
 *	in the model.
 */
typedef struct {
    char groupCode[20];					/**< The code used to identify this functional group in the input files */
	char name[200];						/**< The verbose name */
    char fullName[200];                 /**< The functional groups full name */
    int diagTol;                      	/**< The tolerance of the diagnostic tracer */
    int index;							/**< The index of the functional group in arrays - might be able to get rid of this */
    int numCohorts;						/**< The number of age classes */
    int isVertebrate;					/**< TRUE if the group are vertebrates, FALSE if they are invertebrates */
    int isMobile;						/**< TRUE if the group can move out of current layer (either horizontally or vertically) using movement and migration code */
    int sp_geo_move;					/**< True if the group can move horizontially */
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
	int isPrimaryProducer;				/**< True if the group is a primary producer. (SM_PHY, LG_PHY, PHYTOBEN, MICROPHTYBENTHOS, DINOFLAG, SEAGRASS) */
	int isMicroFauna;					/**< True if the group is a micro fauna. This is used in the assessment code when calculating indicies. (SM_PHY, LG_PHY, DINOFLAG, LG_ZOO, MED_ZOO, SM_ZOO, SM_INF) */
	int isMacroFauna;					/**< True if the group is a macro fauna. Also used ine assessment code. (vertebrate, LG_INF, CEP, PWN, SED_EP_FF, SED_EP_OTHER, MOB_EP_OTHER) */
	int isOncePerDt;					/**< True if this functional group is only executed once per time step, This is determined by the groupType. Larger groups are just done once per timestep, small groups more than once. */
	int isWCActiveOnly;					/**< True if a phytoplankton group - so mortality in watercolumn not stored in diagnostics (as typically annoyed) */
	int isDetritus;						/**< true if the group is either DR. DL or DC */
	int detIndex;						/**< The index of the detritux groups */
	int isDetritusEater;				/**< true if the group eats DR or DL */
    int isSiliconDependant;             /**< If True then silicon is traced for this group */
    int isOverWinter;					/**< True if the group overwinters or encysts */

    double secondNutrient;
    int    secondNutrientTracerIndex;
    GROUP_AGE_TYPES groupAgeType;
    HABITAT_TYPES habitatType;	               /**< The functional group habitat type */
    GROUP_TYPES groupType;		        /**< If this is a group if inverts then what type of invert is it.
											This might be changed to allow for vert types if necessary */
	double Tcorr;	/** Temperature correction value for this functional group */
	double Scorr;	/** Salinity correction value for this functional group */
	double pHcorr;	/** pH correction value for this functional group */
	int *habitatCoeffs; /* If the group resides in the habitat then this value will be 1.0, else it will be 0.0 */

	/************************************************************************************************/
    /* Invertebrate values */
    int *totNTracers;		// Only used for inverts.
    int *prodnTracers;		// Only used for inverts.
    int *GrazingTracers;	// Only used for inverts.
    int CoverTracer;
    int coverID; 			/* The index of the group in the coveramt array */

    double *C_T15;
    double *C_T15_per_day;
    double *mum_T15;
    double *mum_T15_per_day;

    /* Additional properties */
    double uptakeDL;
    double uptakeDR;
    double prodnDON;		/* used by bacteria */
    double *releaseNH;
    double *uptakeNH;
    double *prodnDR;
    double *prodnDL;
    double *growth;			/** Non-vertebrate growth value */
    double *mortality;		/* More invert type deaths. */
    double *grazing;			/** Set in Invert_Activities - the sum of the GrazeLive value and the DL and DR grazed */
    double *lysis;
    double *sn;				/* Size of fish eating invertebrates (needed here as required in ecology and assessment libraries */
    double *transDR;
	double maxPhagotrophy;	/* Used for DF */
	double chl;				/* Used by primary producers - then used to update the Chl_a tracer */
    double nitrif;			/* used by pelagic bacteria */

    double brokenDown;		/* value required for detritus and sed bacteria and DC*/
    double remin;			/* Used by detritus */
    double solDON;			/* Used by detritus */



    /* Phosphorus and Carbon values */
    double uptakeP;
    double uptakeC;

    /**@name
     *          Used for primary producers.
     */
    /*@{*/
	int Light_Adaptn_TracerID;
	double SP_IRR;

	/************************************************************************************************/
	/* Age structured biomass group values */
	/* Migration parameters. These are stored per cohort for each of the groups that migrate. */
	int *SpawnNow;
	int *AgeNow;
	double **INVpopratio;		/*  Keep track of the proportion of biomass in each biomass pool (adult and juv) that
									is a result of this cohort spawning and aging.

									Need to remember that each cohort can spawn and age independently at different dates
									so need to keep track of which proportion in each pool is from each cohort spawning/aging event
									so we spawn/age the correct proportion.
									*/

	double **tempINVpopratio; /* This might be better as a structure instead of an array */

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

    /* Additional tracers - only allocated if bm->track_atomic_ratio is TRUE.*/
    int **addRatioTracers;		/** The index of the additinal ratio tracers. One tracer per cohort per additional element we are tracking */
    double **addRatioFluxes;	/** The tracer flux. Allocated one tracer per cohort per additional element we are tracking */
    long double ***ratioLost;			/** The amount of each element lost due to predation and other losses su. One value per cohort, element and habitat.*/
    long double **ratioGainedPred;			/** The amount of each element gained due to predation. One value per cohort, element and habitat.*/

    long double ****ratioLostGlobal;
   // long double ****ratioGainedPredGlobal;


    long double ***ratioLostPred;		/* Amount lost due to being eaten - stored separately to help debugging */
    long double ****ratioLostPredGlobal; /* Amount lost due to being eaten - stored separately to help debugging */

    long double ***ratioGained;		/* Amount gained not due to predation */
    long double ****ratioGainedGlobal; /* Amount gained not due to predation */


    double **addRatioLost;			/** The amount of each element lost. Only used for primary producers. */

    /** Used in the assessment module - moved here to save memory so we don't allocate huge arrays for groups where
     * there is no fishing.
     */
    double ***SizeDiscard; /**< Sampled discards */
    double ***SizeCaught;

    double *FSPB; /* Spawning ogives for vertebrates. This is the original value read in. This is then scaled and then the scaled array is the one that is used. */
    double *scaled_FSPB; /* Scaled spawning ogives for vertebrates */
    double **grow;			/** Growth in RN and SN of the vertebrates - set in Do_Vertebrate_Living */

    /* For the vertebrate eaters, set bounds on juvenile and adult size (upper and lower
	bounds on structural weight) so can determine which grey groups can fit through
	their gapes. */
	int spMinMax[4];

    double ***AGEnewden;
    double ***agingVERT;
    double ****boxVERTpopratio;

    double iceBact_Scale;


#ifdef LINK_ENABLED
	/************************************************************************************************/
    /* Parameters associated with linking to other models */
    int isExported;
    int isImported;
    DATA_TYPES exportType;
#endif

    /**
     *  The species parameters
     *  There are two separate arrays here. The majority of parameters are NOT cohort independent. These are stored in speciesParams.
     *  The params that are cohort dependant are stored in cohortSpeciesParams.  If the group is a age structured biomass group then there are values for adult and juv.
     *  Otherwise (age structured and biomass groups) only one value is stored per group and it is stored in the cohort = 0 position.
     *
     * */
    double *speciesParams;
    double **cohortSpeciesParams;

    long double **preyEaten;			/** Prey eaten in each habitat type */
    long double ***preyEatenGlobal;

    /**
     * The array that is used to store information about which groups eat what and where.
     * The dimensions of this array are [cohort][prey][habitat]
     * Unlike the bm->spSPVERTeat array no information about the prey age is stored.
     *
     *
     */
    double ***pSPEat;

    /* Array of diet available for each cohort of seagrass for each predator
     * - this is only allocated and used if the flag_macro_model value is set to true.*/
    double *pSP_SG_eat;

    /* Clearance and max growth rates. */
    double *SP_C;
    double *SP_C_per_day;
    double *mum;			 		 /** Max growth rate */
    double *mum_per_day;			 /** Primary producer growth */
    double *scaled_mum;

    double *dead; 			/* Death due to fishing. Need to list units*/
    double *deadGlobal;

    /* Vertical distribution */
    double ***distrib_VERTICAL;
    double **distrib_OVERWINTER;

    double *CLEAR;			/** Clearance rate */
    long double *GrazeLive;		/** Biomass of live prey */

}FunctionalGroupStruct;
FunctionalGroupStruct *FunctGroupArray;

#endif /* ATFUNCTGROUP_H_ */
