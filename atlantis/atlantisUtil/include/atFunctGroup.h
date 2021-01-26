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
 *
 *  Revisions: 28/7/2017 Added dynamic X_RS from Asta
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
    FISH_INVERT,
	LG_PHY,
    SM_PHY,
    SM_ZOO,
    MED_ZOO,
    LG_ZOO,
    JELLY,
    CEP,
    PRAWN,
    PL_BACT,
    SED_BACT,
    ICE_BACT,
    SM_INF,
    LG_INF,
    SED_EP_FF,
    SED_EP_OTHER,
    MOB_EP_OTHER,
    CORAL,
    SPONGE,
    PHYTOBEN,
    LAB_DET,
    REF_DET,
    CARRION,
    MICROPHTYBENTHOS,
    DINOFLAG,
    ICE_DIATOMS,    // (ice dwelling diatoms)
    ICE_MIXOTROPHS, // (ice dwelling dinoflagellates)
    ICE_ZOOBIOTA, 	// (ice dwelling small zooplankton)
    SEAGRASS,
    TURF,
    MANGROVES,
    MARSHES,        // salt marshes
    BENTHOS,
    REPTILE,
    TRICHO,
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
    int numGeneTypes;					/**< The number of gene types per age class */
    int numCohortsXnumGenes;
    int numStages;						/**< The number of gross life history stages */
    int numSpawns;						/**< The number of spawnings per year */
    int ageClassSize;					/**< The number of annual age classes per age cohort */
    int numStocks;                      /**< The number of biological stocks represented in the model in stock_struct arrays */

    int isVertebrate;					/**< TRUE if the group are vertebrates, FALSE if they are invertebrates */
    int isMobile;						/**< TRUE if the group can move out of current layer (either horizontally or vertically) 
                                              using movement and migration code */
    int isNoiseEffected;                /**< TRUE if the group is effected by noise pollution */
    int isLightEffected;                /**< TRUE if the group is effected by light pollution */
    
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
	int isZooPlankton;
	int isInfauna;
	int isEpiFauna;
    int isBioTurbator;
	int isPrimaryProducer;				/**< True if the group is a primary producer. (SM_PHY, LG_PHY, PHYTOBEN, MICROPHTYBENTHOS, DINOFLAG, SEAGRASS) */
	int isMicroFauna;					/**< True if the group is a micro fauna. This is used in the assessment code when calculating indicies. (SM_PHY, LG_PHY, DINOFLAG, LG_ZOO, MED_ZOO, SM_ZOO, SM_INF) */
	int isMacroFauna;					/**< True if the group is a macro fauna. Also used ine assessment code. (vertebrate, LG_INF, CEP, PWN, SED_EP_FF, SED_EP_OTHER, MOB_EP_OTHER) */
    int isBioEroder;                    /**< True if bio-eroding group */
    
    int isOncePerDt;					/**< True if this functional group is only executed once per time step, This is determined by the groupType. Larger groups are just done once per timestep, small groups more than once. */
	int isWCActiveOnly;					/**< True if a phytoplankton group - so mortality in watercolumn not stored in diagnostics (as typically annoyed) */
	int isDetritus;						/**< true if the group is either DR. DL or DC */
	int detIndex;						/**< The index of the detritux groups */
	int isDetritusEater;				/**< true if the group eats DR or DL */
    int isSiliconDependant;             /**< If True then silicon is traced for this group */
    int isOverWinter;					/**< True if the group overwinters or encysts */
    int isCultured;						/**< True if the group is an aquaculture species */
    int isStocked;						/**< True if the group is stocked species (i.e. intentional plantings or fry release in addition to wild stocks) */
    int isHabDepend;                    /**< True if habitat dependent */
    int isLandActive;					/**< True if the group is allowed on land */
    int isSupplemented;                 /**< True if the group feeds on material outside the model domain */
    int isExternal;                     /**< True if the group uses external population model */
    int isCollisionRisk;                /**< Whether vulnerable to vessel strike */
    int isComplexMigrator;              /**< Indicates whether has multiple complex migrations overlapping */

    int updatedDiet;                    /**< Updated diet being out */

    double secondNutrient;
    int    secondNutrientTracerIndex;
    GROUP_AGE_TYPES groupAgeType;
    HABITAT_TYPES habitatType;	               /**< The functional group habitat type */
    GROUP_TYPES groupType;		        /**< If this is a group if inverts then what type of invert is it.
											This might be changed to allow for vert types if necessary */
    double Tcorr;	/** Temperature correction value for this functional group */
    double Scorr;	/** Salinity correction value for this functional group */
    double pHcorr;	/** pH correction value for this functional group */
    double Ccorr; 	/** General contaminantion correction value for this functional group */
    double PolluteCorr;     /** Noise and light contamination correction value for this functional group */
    double *C_growth_corr; 	/** Growth contaminantion correction value for this functional group */
    double *C_move_corr; 	/** Growth contaminantion correction value for this functional group */
    double C_reprod_corr; 	/** Reproduction contaminantion correction value for this functional group */
    
	int *habitatCoeffs; /* If the group resides in the habitat then this value will be 1.0, else it will be 0.0 */

    int* allgone;  /* Flag to indicate whether no remaining numbers for this cohort for the group - for use in aging steps */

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
    double *age_mat;   	// Activate this to allow for multiple stages not just juv, adult
    int *cohort_stage;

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

    double *noise_effect;   /* Effects of noise pollution - scalar for movement and metabolics */
    double *light_effect;   /* Effects of light pollution - scalar for movement and metabolics  */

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

    /**
     * The contaminant tracers.
     *
     * One per contaminant per cohort.
     */
    int **contaminantTracers;
    double *contaminantSpMort;	/* Mortality of each group/cohort due to all contaminants - calculated for each timestep */
    double **calcCLinearMort;	/* Mortality of each group/cohort due to this contaminant - calculated for each timestep */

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
    double ****boxPopRatio;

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
    double **spawnSpeciesParams;
    int *co_sp;

    long double **preyEaten;			/** Prey eaten in each habitat type */
    long double ***preyEatenGlobal;
    
    double **max_scalar;  /* USed in logistic shaped feeding window curve */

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
    double *scaled_C;
    double *X_RS;                    /** Ratio of RN to SN per cohort */

    double *dead; 			/* Death due to fishing. Need to list units*/
    double *deadGlobal;
    double **indust_dead;   /* As need to store value per species per box */

    /* Vertical distribution */
    double ***distrib_VERTICAL;
    double **distrib_OVERWINTER;

    double *CLEAR;			/** Clearance rate */
    long double *GrazeLive;		/** Biomass of live prey */


    /* Variables associated with seasonal movement. Modellers can specify the number of 'seasons' to have per species in the groups definition file.
     * The older versions of the code had a set 4 seasons for all groups. This allows much greater flexibility.
     */
    int numMoveEntries;
    int moveEntryIndex;
    double ***distrib;

}FunctionalGroupStruct;
FunctionalGroupStruct *FunctGroupArray;

/* Data structure holding demographic information for functional groups */
typedef struct{
	/* Queue for storing when events will occur */
	int **Age_Now;
	int **Spawn_Now;

	/* Flags to trigger immediate action */
	int *readytospawn;
	int recruiting_now;
	int next_spawn;
	int next_age;
    int next_spawn_any_age;
    int next_age_any_age;
    int next_recruit;
    int next_larvae;
    int SpawnRecruitOverlap;
    int CounterNotDone;
	int *wraps;

	/* Timing */
	int **EndDay;
	int **StartDay;
	double *RecruitPeriod;

	/* Information on queues */
    int num_in_yr;
	int num_in_larval_queue;
	int num_in_spawn_queue;
	int num_in_aging_queue;

	/* Stored reproduction values */
	double *BulkRecruits;
	double *TotSpawn;
	double *IndSpawn;
	double *recruitSPden;
	double ***Larvae;
	double ****num_recruits;

}DemographicStruct;
DemographicStruct *EMBRYO;

/* Data structure holding migration information for functional groups */
typedef struct{
	/* Queue for storing when events will occur - need adult and juvenile entries */
    int *ActualMigrator;
    
	int **Leave_Now;
	int **Return_Now;

	/* Timing parameters */
	int **EndDay;
	int **StartDay;
    int **Period;
	int **Return_Period;
    int **Leave_Period;
    int **YearsAway;
    int **time_away;
    int **return_stage_prm;
    int **leave_stage_prm;
    int **use_stage_prm_done;
    int **AgeMigrationCheckDone;

	/* Information on queues */
	int num_in_yr;
	int num_in_queue;
    int num_in_queue_done;
    int need_mature_return;
    
    int **migrationID;

	/* Properties while migrating - with entries in DEN/SN/RN = cohort * ngene */
	int **returnstock;
	int **all_go;
	double **mortality;
	double **growth;
	double **prop_mig;
	double *totprop_mig;
	double **recruit;

	double **InitDEN;
	double **InitSN;
	double **InitRN;
	double **DEN;
	double **SN;
	double **RN;
    double **aging;
    double ***Box;
    
    double **MigYOY;
    double **MigYOY_SN;
    double **MigYOY_RN;

    /* Needed for aging */
    int **start_return_chrt;
    int **end_return_chrt;
    double **num_aging_event;

}MigrationStruct;
MigrationStruct *MIGRATION;

/* Data structure holding the evolution relevant information */
typedef struct {

	/* Properties */
	double *stdev_gene_map;
	double *tot_num;
	double *num;
    double *sn;
    double *rn;
    long double *scaled_change;

	double *phenotype_aging_up;
	double **phenotype_transition;
	long double ***trait;
	long double ****trait_shift;

	/* Flag of whether trait evolving or not */
	int *trait_active;

} EvolutionStruct;
EvolutionStruct *DNA;

/* Data structure for coral bleaching */
typedef struct {
	double *DHWsum;		/* Sum of degree heat weeks - to compare against thermal tolerance to see if bleaching occurs */
	double **DHWqueue;  /* list of daily temperature vs tolerance record for last XX period (typically 3 months) so can summ to get DHWsum */
	double *TempShift;  /* Shift in thermal tolerance due to taking on more robust zooxanthellae clade */
	double *GrowShift;  /* Shift in growth tolerance due to taking on more robust zooxanthellae clade */

	double **PropUnBleached;  /* Proportion of cohort of the species unbleached in the box */

	double **RugosityEaten; /* Erosion of rugosity due to consumption of coral by macrofauna */

} CoralStruct;
CoralStruct *CORALREEF;

/* Data strcuture for mangroves */
typedef struct {    
    // Cohort parameters
    double *forest_prop_age;
    double *tree_diameter;
    double *tree_height;
    double *persist_rate;
    double *age_up;
    double *mort_rate;
    double *harvest_rate;
    double *forest_cover;
    double *leaf_cover;
    double *fecund_coefft;

    // Box level values
    double *Mangrove_Recruitment;
    double *FloorLight;
    double *flood_effect;
    double *restore_num;
    
}MangroveStruct;
MangroveStruct *MangrovePrm;

/* Data structure for InVitro style benthos */
typedef struct {
    // General properties - parameters to load
    double reltotbencover;      // Calaculted in the model
    double kirr_base;
    double clearing_damage_rate;
    double competitor_crowding_scalar;
    double faciltator_crowding_scalar;
    double RD_b;
    double RD_a;
    int flag_enable_irradiance;
    int flag_explicit_feeding;
    
    // Box specific properties
    double *crit_recruit_depth;   // Parameter that needs to be loaded
    double *cat_scalar;
    double *frag;
    double *damage_total;
    double *trawl_damage;
    double *cell_height;
    double *reltotbencover_prop; // Set initial values based on iniital conditions for cover per box
    double **prop_cover;          // Needs to be initiliased from original initial conditions
    double ***A;
    
    // stage and age based properties - all parameters that need to be loaded (unless otherwise stated)
    double *nsgrow;                // Calculated from cover
    double *prob_grow_big;
    double *spread_grow;
    double *middle_grow;
    double *spread_die;
    double *middle_die;
    double *spread_big;
    double *middle_big;
    double *biomass;                // Calculated from cover
    double *depth_coefft;
    double *sediment_coefft;
    double *area_clearance_rate;
    double *assim_efficiency;
    double *max_spread_rate;
    double *recruitconstK;
    double *recruitconstB;
    double *recruitscale1;
    double *recruitscale2;
    double *qchange;                // Calculated in model
    double *mass_per_area;
    double *height_per_area;
    int *graduation_target;
    int *mortflag;
    int *n_graduation_targets;
    int *sed_model;
    int *numages;
    
}BenthosStruct;
BenthosStruct *BenthosPrm;

/* Data structure for acid sulphate soils */
typedef struct {
    double local_pop;
    double expiry_time;
    double time_to_expire;
    int enabled;
} AcidSoilStruct;
AcidSoilStruct *Acid_sulphates;


/* Prototype for geting age of maturity */
//int Get_Cohort_Stage(MSEBoxModel *bm, int guildcase, int cohort);

#endif /* ATFUNCTGROUP_H_ */
