int getCurrentStockID(MSEBoxModel *bm, int sp, int boxNumber, int relk);

void setInitalVertVectors(MSEBoxModel *bm);

void buildTracerArray(MSEBoxModel *bm);
void buildDdiagnamelist(MSEBoxModel *bm);
void allocateDiagArrays(MSEBoxModel *bm);
void InitInvertProperties(MSEBoxModel *bm, int guild);
void setEcologyFunctionPointers(MSEBoxModel *bm);
void initialiseSpeciesParams(MSEBoxModel *bm, FILE *llogfp);

void invertGraze(MSEBoxModel *bm, int guild, FILE *llogfp, int callFish, int eatenGlobal, 
                int addGrazeInfo, int cohort, double biomass, double c_sp, double mum,
                double KL, double KU, double vl, double ht, 
                double E1_SP, double E2_SP, 
                double EDL_SP, double EDR_SP, 
                double sedbact_DL, double sedbact_DR, double PB_scale, double BB_scale,
                double mL_other,  double FDL_SP, 
                double DL, double DR, double DLsed, double DRsed, 
                double *spGRAZEinfo, double KDEP_sp,
                 double sp_sn, double ***spVERTinfo, double mat_pcnt, int spawn_now, int feed_while_spawn, int predcase_sp);

                 
/* The biological process and change of equation function declarations */
int ZooPlanktonChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);         
int ZooPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);

int PhytoPlanktonChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);   
int PhytoPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);     

int DinoFlagProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);
int DinoFlagChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);

int PelagicBactProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);