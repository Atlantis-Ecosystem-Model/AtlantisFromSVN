/**
 * \defgroup atUtil atUtil
 *
 * The utility module of Atlantis
 *
 */

/*
 * atIndustryStruct.h
 *
 *
 * The structure that holds the info about the land based industries
 *
 *
 *  Created on: 27/04/2015
 *      Author: Beth
 */

#ifndef ATINDUSTRYSTRUCT_H_
#define ATINDUSTRYSTRUCT_H_

/**
 *	The structure that is used to store city information in the model.
 */
typedef struct {
	char name[200];						/**< The verbose name */
	int index;
    
    
}SettlementStruct;
Settlements *SettlementStruct;


/**
 *	The structure that is used to store information about land uses
 *	in the model.
 */
typedef struct {
    char useCode[20];					/**< The code used to identify this fishery in the input files */
	char name[200];						/**< The verbose name */
	int index;
    
    // Suitability matrices
    double **suitability_atlas;
    double **suitability_actual;
    double **suitability_tenure;
    double **suitability_cap;
    double **suitability_biozone;
    double **suitability_rainfall;
    double **suitability_slope;
    double **suitability_elev;
    double **suitability_factor;
    double **tot_suitability;
    double **suitability_curve;
    
    // Other matrices
    double *external-demand;
    double *rel-employed;
    
    
}LandUseStruct;
LandUse *LandUseStruct;

#endif /* ATINDUSTRYSTRUCT_H_ */
