/**
 * \defgroup atEcology atEcology
 * \brief The ecology library of the Atlantis ecosystem model.
 *
 *
 *
 */
#ifndef ATECOLOGYLIB_H_
#define ATECOLOGYLIB_H_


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

/* Setup functions */
void Ecology_Init(MSEBoxModel *bm, FILE *llogfp);
void Ecology_Free(MSEBoxModel *bm);
void Ecology_Allocate_Diag_Arrays(MSEBoxModel *bm);
void Ecology_Add_FStat_Tracer(MSEBoxModel *bm, int index, char *name, char *longName, char *units, int sumType, int dtype, int *tracerIndex, int flux, int tol,
		int bio);

/* IO Functions */

void Ecology_Output_Mort_Estimates(MSEBoxModel *bm, FILE *llogfp);
void Ecology_Output_Mort_Per_Pred_Estimates(MSEBoxModel *bm, FILE *llogfp);

void Ecology_Box_Biology(MSEBoxModel *bm, Box *bx, double dt, FILE *llogfp);
void Ecology_Annual(MSEBoxModel *bm, FILE *llogfp);
void Ecology_Calculate_Total_Abundance(MSEBoxModel *bm, double dt, int call_type, FILE *llogfp);

void Ecology_Update_Vertebrate_Cohorts(MSEBoxModel *bm, FILE *llogfp);
void Ecology_Update_Invert_Cohorts(MSEBoxModel *bm, FILE *llogfp);

/* Migration prototypes */
void Ecology_Total_Verts_And_Migration(MSEBoxModel *bm, double dt, FILE *llogfp);
void Ecology_Invading_Species(MSEBoxModel *bm, double dt, FILE *llogfp);
void Ecology_Invert_Migration(MSEBoxModel *bm, double dt, FILE *llogfp);

void Ecology_Finalise_Migration(MSEBoxModel *bm, int sp, int spupdatemig, int do_debug, FILE *llogfp);
int Ecology_Migration_Step(MSEBoxModel *bm, int sp, int n, int ij, int k, int sn, int rn, int den, int *spupdatemig, int do_debug, FILE *llogfp);
int Ecology_Migrate_Away(MSEBoxModel *bm, int sp, int do_debug, FILE *llogfp);

/* Warning and testing prototypes */
void Ecology_Test_Fish_Total(MSEBoxModel *bm, double ***valtr, int calltype, char *spotcall, FILE *llogfp);
void Ecology_Starve_Notice(MSEBoxModel *bm, FILE *llogfp);

double Ecology_Age_Structured_Spawn(int species, double KSPA_SP, double FSP_SP, double SN, double RN, double FSPB_SP, FILE *llogfp);
double Ecology_Get_Size(MSEBoxModel *bm, int species, double Wgt);

void Ecology_Set_Index_Name_ID(MSEBoxModel *bm);

void    Ecology_Init_Populations(MSEBoxModel *bm, FILE *llogfp);

/* Routines for stepping through calendar events if starting run after January 1 */
void	Ecology_Migration_Update(MSEBoxModel *bm, FILE *llogfp);
void	Ecology_Skip_Thru(MSEBoxModel *bm, FILE *llogfp);

/* Warning and testing prototypes */
void	Ecology_Boundary_Check(MSEBoxModel *bm, FILE *llogfp);

/* Reading in forcing files */
void	Ecology_Read_Recruit_TS(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void (*err)(char *format, ...));
void	Ecology_Read_Enviro_Forcing(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void (*err)(char *format, ...));
void 	Ecology_Read_LinearMortality_TS(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void(*err)(char *format, ...)) ;
void 	Ecology_Read_Size_Change_TS(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void(*err)(char *format, ...)) ;
void 	Ecology_Read_Growth_Rate_TS(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void(*err)(char *format, ...));
void 	Ecology_Read_FSPB_TS(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void(*err)(char *format, ...));

/* PhysioChem tracers */
void Ecology_Assign_Physio_Chem(MSEBoxModel *bm, FILE *llogfp);
void Ecology_PhysioChem_Free(MSEBoxModel *bm);

void Scale_Habitat(MSEBoxModel *bm, char *name, int box, double start, double period, double mult, FILE *llogfp);
void Scale_Group_Linear_Mortality(MSEBoxModel *bm, int speciesIndex, int cohort, int box, double start, double period, double mult, FILE *llogfp);
void Ecology_Update_Scaled_Values(MSEBoxModel *bm);

/* Time related prototypes */
void Ecology_Time_Check(MSEBoxModel *bm, double t, double dt, FILE *llogfp);

/**
 * Indices of specific functional groups - these just make things faster - it means we don't need to go searching for
 * particular groups.
 */
extern int pelagicBactIndex;
extern int SedBactIndex;
extern int LabDetIndex;
extern int RefDetIndex;
extern int CarrionIndex;

#endif /*ATECOLOGYLIB_H_*/
