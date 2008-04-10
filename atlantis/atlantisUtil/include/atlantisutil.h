/* Global variables */
extern int verbose;
extern int fishtest;
extern int killed;
extern int do_biology;
extern int do_physics;
extern int do_assess;
extern int do_manage;
extern int do_economics;

extern FILE *logfp;
extern FILE *haltfp;

/* Storage for new values at each time step */
FPTYPE ***newwctr; /* new water column tracer */
FPTYPE ***newsedtr; /* new sediment tracer */

void    Usage(void);
void    setkill(void);

void    setupMSEBoxModel(int argc, char *argv[], MSEBoxModel *bm);

/* Prototypes for routines used in this file */

void    set_up_vvdistrib(MSEBoxModel *bm);
int checkArray(double **p, int sized, int entry_type, char *key);
int valueCheck(char *paramString, double value, int checkType);
int skipToKeyEndNoRewind(FILE *fp, char *key);

/** Array function2 **/
void Init5DArrayDouble(double ****array, int dim1, int dim2, int dim3, int dim4, int dim5, double value);
void Init4DArrayDouble(double ****array, int dim1, int dim2, int dim3, int dim4, double value);
void Init3DArrayDouble(double ***array, int dim1, int dim2, int dim3,  double value);
void Init2DArrayDouble(double **array, int dim1, int dim2,  double value);
void Init1DArrayDouble(double *array, int dim1, double value);

double *AllocInit1DArrayDouble(int dim1, double value);
double **AllocInit2DArrayDouble(int dim1, int dim2, double value);
double ***AllocInit3DArrayDouble(int dim1, int dim2, int dim3, double value);
double ****AllocInit4DArrayDouble(int dim1, int dim2, int dim3, int dim4, double value);
double *****AllocInit5DArrayDouble(int dim1, int dim2, int dim3, int dim4, int dim5, double value);

void Init5DArrayInt(int ****array, int dim1, int dim2, int dim3, int dim4, int dim5, int value);
void Init4DArrayInt(int ****array, int dim1, int dim2, int dim3, int dim4, int value);
void Init3DArrayInt(int ***array, int dim1, int dim2, int dim3,  int value);
void Init2DArrayInt(int **array, int dim1, int dim2,  int value);
void Init1DArrayInt(int *array, int dim1, int value);

int *AllocInit1DArrayInt(int dim1, int value);
int **AllocInit2DArrayInt(int dim1, int dim2, int value);
int ***AllocInit3DArrayInt(int dim1, int dim2, int dim3, int value);
int ****AllocInit4DArrayInt(int dim1, int dim2, int dim3, int dim4, int value);
int *****AllocInit5DArrayInt(int dim1, int dim2, int dim3, int dim4, int dim5, int value);

void output1DArrayInt(FILE *fp, int *array, int dim1, char *name);
void output1DArray(FILE *fp, double *array, int dim1, char *name);
void output2DArray(FILE *fp, double **array, int dim1, int dim2, char *name);
void output2DArrayInt(FILE *fp, int **array, int dim1, int dim2, char *name);
void output3DArray(FILE *fp, double ***array, int dim1, int dim2, int dim3, char *name);
void output3DArrayInt(FILE *fp, int ***array, int dim1, int dim2, int dim3, char *name);
void output4DArray(FILE *fp, double ****array, int dim1, int dim2, int dim3, int dim4, char *name);
void output5DArray(FILE *fp, double ****array, int dim1, int dim2, int dim3, int dim4, int dim5, char *name);

/**
 *	The structure used to parse input gilrd.
 *	These structures have two purposes:
 *
 *		1. File coversion.
 *
 *		The file conversion process parses the specified input file and searches
 *		for lines that match any of the 
 *
 *
 */
typedef struct
{
    char        tag[50];        // The tag to insert
	void		(*fp)(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);		// Function pointer
	hash *		(*checkSetupFP)(MSEBoxModel *bm);		// Function pointer
} TagParamStruct;

void at_addTag(TagParamStruct *paramStructArray, int *index, char *tag, void (*fp)(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp),hash *(*checkSetupFP)(MSEBoxModel *bm)) ;

hash *at_initHashTable(int *index, int size, HashArrayStruct **arrayStrings);
void at_addToHash(HashArrayStruct *arrayStrings, int size, int index, hash *hash_fp, char *str);
void at_addToHash_new(HashArrayStruct *arrayStrings, int size, hash *hash_fp, char *str);
void at_buildArrayStruct(HashArrayStruct *arrayStrings, int *index, char *paramString);
void at_checkHashTable(HashArrayStruct *arrayStrings, int size, char *str);

void at_readParams
(
	MSEBoxModel *bm, 
	FILE *inputFP, 
	int startIndex, 
	int endIndex,
	TagParamStruct *paramStructArray,
	HashArrayStruct **hashStringsArray,
	int *hashArraySize,
	char *errorStr
);

/**************************************************************************
Functional group ********************************************************/
/*********************************************************************\\**
\struct

\brief The structure that is used to store information about each functional group
in the model.
 */
typedef struct
{
	char *groupCode;
	int  index;
	int isVertebrate;

}FunctionalGroupStruct;
FunctionalGroupStruct *FunctGroupArray;
