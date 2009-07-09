/**
 * This header file contains the definitions of functions that are used outside the
 * ecology lib.
 *
 *
 */
#ifndef ATECOLOGYLIB_H_
#define ATECOLOGYLIB_H_

#include <atecologyModule.h>
#include "atNutrient.h"

/* Setup functions */
void  	initBiology(MSEBoxModel *bm, FILE *llogfp);
void 	allocateDiagArrays(MSEBoxModel *bm);

/* IO Functions */
void 	readSpeciesParamValues(MSEBoxModel *bm, xmlNodePtr parent, int paramID);
void	OutputMortEst(MSEBoxModel *bm, FILE *llogfp);
void	OutputMortPerPredEst(MSEBoxModel *bm, FILE *llogfp);

void  	biology(MSEBoxModel *bm, Box *bx, FPTYPE t, FPTYPE dt, FILE *llogfp);
void    Annual_biology(MSEBoxModel *bm, FPTYPE t, FPTYPE dt, FILE *llogfp);
void	TotalAbundance(MSEBoxModel *bm, FPTYPE dt, int call_type, FILE *llogfp);


void	Update_Aged_Cohorts(MSEBoxModel *bm, FILE *llogfp);
void	Update_Invert_Cohorts(MSEBoxModel *bm, FILE *llogfp);

/* Migration prototypes */
void	Total_Verts_And_Migration(MSEBoxModel *bm, FPTYPE dt, FILE *llogfp);
void    InvadingSpecies(MSEBoxModel *bm, FPTYPE dt, FILE *llogfp);
void    Invert_Migration(MSEBoxModel *bm, FPTYPE dt, FILE *llogfp);

/* Warning and testing prototypes */
void    TestFishTotal(MSEBoxModel *bm, FPTYPE ***valtr, int calltype, char *spotcall, FILE *llogfp);
void    Starve_Notice(MSEBoxModel *bm, FILE *llogfp);


FPTYPE Spawn(int species, FPTYPE KSPA_SP, FPTYPE FSP_SP, FPTYPE SN, FPTYPE RN, FPTYPE FSPB_SP, FILE *llogfp);
int getCurrentStockID(MSEBoxModel *bm, int sp, int boxNumber, int relk);
//TODO: will remove.
//extern char **paramStrings;
#endif /*ATECOLOGYLIB_H_*/
