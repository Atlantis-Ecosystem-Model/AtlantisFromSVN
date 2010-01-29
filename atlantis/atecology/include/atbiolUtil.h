/**
 *	\file Biology utility function definitions
 *
 *
 *
 *	Revisions:
 *
 *	06-05-2009 Bec Gorton
 *
 *	Changed the FilterFeeder function to be called the EpibenthicInvertProcess function.
 *
 */
void convertBiolToXML(MSEBoxModel *bm, char *fileName, char *outputFileName);


void setInitalVertVectors(MSEBoxModel *bm, FILE *llogfp);
void freeTracerArray(MSEBoxModel *bm);
void freeEpiTracerArray(MSEBoxModel *bm);
void buildTracerArray(MSEBoxModel *bm);
void buildDdiagnamelist(MSEBoxModel *bm);
void buildEPInameList(MSEBoxModel *bm);
void InitInvertProperties(MSEBoxModel *bm, int guild);
void setEcologyFunctionPointers(MSEBoxModel *bm);
void initialiseSpeciesParams(MSEBoxModel *bm, FILE *llogfp);


/* The biological process and change of equation function declarations */
int ZooPlanktonChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);
int ZooPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);

int PhytoPlanktonChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);
int PhytoPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);

int DinoFlagProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);
int DinoFlagChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);

int PelagicBactProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);
int PelagicBactChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);

int SedBactProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);
int SedBactChangeEqn(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);

int EpibenthicInvertProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);
int SedEpOtherProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);

int LabileDetritusProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);
int RefractoryDetritusProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);
int CarrionProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort);

FPTYPE *getTracerArray(MSEBoxModel *bm, int processType);
FPTYPE getAreaHab(MSEBoxModel *bm, int guild, int cohort);

//void updateCatch(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort, FPTYPE Biom, FPTYPE divideValue, FPTYPE multValue);
void updateCatch(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort, FPTYPE SN, FPTYPE RN, FPTYPE NUMS, FPTYPE propSediment, FPTYPE propWater);
//void updateCatch(MSEBoxModel *bm, FILE *llogfp, int guild, int cohort, int maxdeep, int totaldeep,
//        int nz, FPTYPE Biom, FPTYPE divideValue, FPTYPE multValue);

void preProcessFunction(MSEBoxModel *bm, int processType, int guild, int cohort);

