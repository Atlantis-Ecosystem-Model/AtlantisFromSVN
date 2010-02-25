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


void Set_VERTinfo(MSEBoxModel *bm, FPTYPE *localWCTracers, FILE *llogfp);
void Tracer_Array_Free(MSEBoxModel *bm);
void Epi_Tracer_Array_Free(MSEBoxModel *bm);
void Build_TrName_NameList(MSEBoxModel *bm);
void Build_Diagnostic_NameList(MSEBoxModel *bm);
void Build_EPI_NameList(MSEBoxModel *bm);
void Init_Invert_Properties(MSEBoxModel *bm);



/* The biological process and change of equation function declarations */
int ZooPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, FPTYPE *localWCTracer, FPTYPE *localSEDTracers, FPTYPE *localEPITracers);
int PhytoPlanktonProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, FPTYPE *localWCTracer, FPTYPE *localSEDTracers, FPTYPE *localEPITracers);
int DinoFlagProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, FPTYPE *localWCTracer, FPTYPE *localSEDTracers, FPTYPE *localEPITracers);

int PelagicBactProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, FPTYPE *localWCTracer, FPTYPE *localSEDTracers, FPTYPE *localEPITracers);

int SedBactProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, FPTYPE *localWCTracer, FPTYPE *localSEDTracers, FPTYPE *localEPITracers);
int EpibenthicInvertProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, FPTYPE *localWCTracer, FPTYPE *localSEDTracers, FPTYPE *localEPITracers);
int SedEpOtherProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, FPTYPE *localWCTracer, FPTYPE *localSEDTracers, FPTYPE *localEPITracers);

int LabileDetritusProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, FPTYPE *localWCTracer, FPTYPE *localSEDTracers, FPTYPE *localEPITracers);
int RefractoryDetritusProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, FPTYPE *localWCTracer, FPTYPE *localSEDTracers, FPTYPE *localEPITracers);
int CarrionProcess(MSEBoxModel *bm, FILE *llogfp, int processType, int guild, int cohort, FPTYPE *localWCTracer, FPTYPE *localSEDTracers, FPTYPE *localEPITracers);

void preProcessFunction(MSEBoxModel *bm, int processType, int guild, int cohort);

