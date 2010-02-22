/**
 * \defgroup atEcology atEcology
 * \brief The ecology library of the Atlantis ecosystem model.
 *
 *
 *
 */
#ifndef ATECOLOGYLIB_H_
#define ATECOLOGYLIB_H_

#include <atecologyModule.h>
#include "atNutrient.h"

/* Setup functions */
void Ecology_Init(MSEBoxModel *bm, FILE *llogfp);
void Ecology_Free(MSEBoxModel *bm);
void Ecology_Allocate_Diag_Arrays(MSEBoxModel *bm);
void Ecology_Add_FStat_Tracer(MSEBoxModel *bm, int index, char *name, char *longName, char *units, int sumType, int dtype, int *tracerIndex, int flux, int tol,
		int bio);

/* IO Functions */

void Ecology_Output_Mort_Estimates(MSEBoxModel *bm, FILE *llogfp);
void Ecology_Output_Mort_Per_Pred_Estimates(MSEBoxModel *bm, FILE *llogfp);

void Ecology_Box_Biology(MSEBoxModel *bm, Box *bx, FPTYPE dt, FILE *llogfp);
void Ecology_Annual(MSEBoxModel *bm, FILE *llogfp);
void Ecology_Calculate_Total_Abundance(MSEBoxModel *bm, FPTYPE dt, int call_type, FILE *llogfp);

void Update_Aged_Cohorts(MSEBoxModel *bm, FILE *llogfp);
void Update_Invert_Cohorts(MSEBoxModel *bm, FILE *llogfp);

/* Migration prototypes */
void Total_Verts_And_Migration(MSEBoxModel *bm, FPTYPE dt, FILE *llogfp);
void InvadingSpecies(MSEBoxModel *bm, FPTYPE dt, FILE *llogfp);
void Invert_Migration(MSEBoxModel *bm, FPTYPE dt, FILE *llogfp);

/* Warning and testing prototypes */
void TestFishTotal(MSEBoxModel *bm, FPTYPE ***valtr, int calltype, char *spotcall, FILE *llogfp);
void Ecology_Starve_Notice(MSEBoxModel *bm, FILE *llogfp);

FPTYPE Spawn(int species, FPTYPE KSPA_SP, FPTYPE FSP_SP, FPTYPE SN, FPTYPE RN, FPTYPE FSPB_SP, FILE *llogfp);
int getCurrentStockID(MSEBoxModel *bm, int sp, int boxNumber, int relk);


void Ecology_Set_Index_Name_ID(MSEBoxModel *bm);

void    Ecology_Init_Populations(MSEBoxModel *bm, FILE *llogfp);


/* Warning and testing prototypes */
void	Ecology_Boundary_Check(MSEBoxModel *bm, FILE *llogfp);

#endif /*ATECOLOGYLIB_H_*/
