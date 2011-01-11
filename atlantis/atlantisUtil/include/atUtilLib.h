/**
 * \defgroup atUtilLib atUtilLib
 *  \brief The utility library in the Atlantis code.
 *
 * This file contains the headers for the public functions in the atlantis utility library.
 */

/*Global variables */
extern int verbose;
extern int fishtest;
extern int do_biology;
extern int do_physics;
extern int do_assess;
extern int do_manage;
extern int do_economics;
extern int do_CLAMLinkage;
extern int not_tracking_flux;

extern FILE *logfp;
extern FILE *haltfp;


extern int *groupEatOrder;
extern int *groupMovementOrder;
extern int *TLorder;
extern int *TLorder2;
extern int *wcOrder;
extern int *sedOrder;
extern int *epiOrder;

/* Storage for new values at each time step */
extern FPTYPE ***newwctr; /* new water column tracer */
extern FPTYPE ***newsedtr; /* new sediment tracer */
extern char **paramStrings;
extern char **cohortParamStrings;

/** Function declarations */
void Util_Close_Output_File(FILE *fp);

void Util_Setup_Species_Param_Strings(MSEBoxModel *bm);
char *Util_Get_Fishery_Name(MSEBoxModel *bm, int fisheryIndex);
int Util_Get_Fishery_Index(MSEBoxModel *bm, char *str);
int Util_Get_FG_Index(MSEBoxModel *bm, char *speciesName);
int Util_Get_Current_Stock_Index(MSEBoxModel *bm, int sp, int boxNumber, int relk);

/* Tracer lookup functions */
int Util_Get_Tracer_ID(MSEBoxModel *bm, char *tracerName);

/* Parameter change functions - these are used in functionality like the temperature and salinity change */
FPTYPE Util_Get_Change_Scale(MSEBoxModel *bm, int num_changes, FPTYPE **changeArray);
FPTYPE Util_Get_Accumulative_Change_Scale(MSEBoxModel *bm, int num_changes, FPTYPE **changeArray);
void Util_Copy_Change_Values(MSEBoxModel *bm, double **originalArray, double **newArray, int size, double start, double period, double mult);

void Util_Usage(void);

/* General useage subroutine prototypes */
FPTYPE Util_Lognorm_Distrib(FPTYPE mu, FPTYPE sigma, FPTYPE x_b);
FPTYPE Util_Logx_Result(FPTYPE mu, FPTYPE sigma);
FPTYPE Util_Mich_Ment(FPTYPE x, FPTYPE m);


int Util_Read_Functional_Group_XML(MSEBoxModel *bm, char *fileName, FILE *llogfp);

/** Array functions **/
void Util_Init_5D_Double(FPTYPE ****array, int dim1, int dim2, int dim3, int dim4, int dim5, FPTYPE value);
void Util_Init_4D_Double(FPTYPE ****array, int dim1, int dim2, int dim3, int dim4, FPTYPE value);
void Util_Init_3D_Double(FPTYPE ***array, int dim1, int dim2, int dim3,  FPTYPE value);
void Util_Init_2D_Double(FPTYPE **array, int dim1, int dim2,  FPTYPE value);
void Util_Init_1D_Double(FPTYPE *array, int dim1, FPTYPE value);

FPTYPE *Util_Alloc_Init_1D_Double(int dim1, FPTYPE value);
FPTYPE **Util_Alloc_Init_2D_Double(int dim1, int dim2, FPTYPE value);
FPTYPE ***Util_Alloc_Init_3D_Double(int dim1, int dim2, int dim3, FPTYPE value);
FPTYPE ****Util_Alloc_Init_4D_Double(int dim1, int dim2, int dim3, int dim4, FPTYPE value);
FPTYPE *****Util_Alloc_Init_5D_Double(int dim1, int dim2, int dim3, int dim4, int dim5, FPTYPE value);

void Util_Init_5D_Int(int ****array, int dim1, int dim2, int dim3, int dim4, int dim5, int value);
void Util_Init_4D_Int(int ****array, int dim1, int dim2, int dim3, int dim4, int value);
void Util_Init_3D_Int(int ***array, int dim1, int dim2, int dim3,  int value);
void Util_Init_2D_Int(int **array, int dim1, int dim2,  int value);
void Util_Init_1D_Int(int *array, int dim1, int value);

int *Util_Alloc_Init_1D_Int(int dim1, int value);
int **Util_Alloc_Init_2D_Int(int dim1, int dim2, int value);
int ***Util_Alloc_Init_3D_Int(int dim1, int dim2, int dim3, int value);
int ****Util_Alloc_Init_4D_Int(int dim1, int dim2, int dim3, int dim4, int value);
int *****Util_Alloc_Init_5D_Int(int dim1, int dim2, int dim3, int dim4, int dim5, int value);
