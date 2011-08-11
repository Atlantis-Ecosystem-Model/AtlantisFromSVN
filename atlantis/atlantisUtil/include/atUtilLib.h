/**
 * \defgroup atUtilLib atUtilLib
 *  \brief The utility library in the Atlantis code.
 *
 * This file contains the headers for the public functions in the atlantis utility library.
 */

#include <atXMLUtil.h>
#include <atTracer.h>
#include <atlantisutil.h>
#include "atFisheryXMLUtil.h"
#include <atlantisMem.h>
#include <regex.h>

#ifdef _WIN32
	#ifdef ATLANTIS_SVN
		#include "atlantisSVN.h"
	#else
		#define ATLANTIS_REVISION "Unknown"
	#endif
	#define FOLDER_SEP "\\"
#else
	#ifndef ATLANTIS_REVISION
		#define ATLANTIS_REVISION "Unknown"
	#endif
	#define FOLDER_SEP "/"
#endif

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
extern int *TLorder3;
extern int *wcOrder;
extern int *sedOrder;
extern int *epiOrder;

/* Storage for new values at each time step */
extern double ***newwctr; /* new water column tracer */
extern double ***newsedtr; /* new sediment tracer */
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
double Util_Get_Change_Scale(MSEBoxModel *bm, int num_changes, double **changeArray);
double Util_Get_Accumulative_Change_Scale(MSEBoxModel *bm, int num_changes, double **changeArray);
void Util_Copy_Change_Values(MSEBoxModel *bm, double **originalArray, double **newArray, int size, double start, double period, double mult);

void Util_Usage(void);
void Util_Free(MSEBoxModel *bm);
FILE *Util_fopen(MSEBoxModel *bm, const char *name, const char *mode);
int Util_ncopen(const char *destFolder, const char* name ,int mode);

/* General useage subroutine prototypes */
double Util_Lognorm_Distrib(double mu, double sigma, double x_b);
double Util_Logx_Result(double mu, double sigma);
double Util_Mich_Ment(double x, double m);

int Util_Read_Functional_Group_XML(MSEBoxModel *bm, char *fileName, FILE *llogfp);

/** Array functions **/
void Util_Init_5D_Double(double ****array, int dim1, int dim2, int dim3, int dim4, int dim5, double value);
void Util_Init_4D_Double(double ****array, int dim1, int dim2, int dim3, int dim4, double value);
void Util_Init_3D_Double(double ***array, int dim1, int dim2, int dim3, double value);
void Util_Init_2D_Double(double **array, int dim1, int dim2, double value);
void Util_Init_1D_Double(double *array, int dim1, double value);

double *Util_Alloc_Init_1D_Double(int dim1, double value);
double **Util_Alloc_Init_2D_Double(int dim1, int dim2, double value);
double ***Util_Alloc_Init_3D_Double(int dim1, int dim2, int dim3, double value);
double ****Util_Alloc_Init_4D_Double(int dim1, int dim2, int dim3, int dim4, double value);
double *****Util_Alloc_Init_5D_Double(int dim1, int dim2, int dim3, int dim4, int dim5, double value);

void Util_Init_5D_Int(int ****array, int dim1, int dim2, int dim3, int dim4, int dim5, int value);
void Util_Init_4D_Int(int ****array, int dim1, int dim2, int dim3, int dim4, int value);
void Util_Init_3D_Int(int ***array, int dim1, int dim2, int dim3, int value);
void Util_Init_2D_Int(int **array, int dim1, int dim2, int value);
void Util_Init_1D_Int(int *array, int dim1, int value);

int *Util_Alloc_Init_1D_Int(int dim1, int value);
int **Util_Alloc_Init_2D_Int(int dim1, int dim2, int value);
int ***Util_Alloc_Init_3D_Int(int dim1, int dim2, int dim3, int value);
int ****Util_Alloc_Init_4D_Int(int dim1, int dim2, int dim3, int dim4, int value);
int *****Util_Alloc_Init_5D_Int(int dim1, int dim2, int dim3, int dim4, int dim5, int value);

/* Read in the fisheries definition input file */
//int Util_Read_Fishery_Defs(MSEBoxModel *bm, char *fileName, FILE *llogfp);
int Util_Read_Fisheries_XML(MSEBoxModel *bm, char *fileName, FILE *llogfp);

///**
// * XML util functions
// */
//double Util_XML_Read_Value(char *fileName, int type, int localecotest, int isRequired, xmlNodePtr doc, int entry_type, char *valueName);
//int Util_XML_Get_Value_Time(char *fileName, int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName, double *val);
//
///* General purpose functions */
//xmlNodePtr Util_XML_Parse_Create_Node(FILE *infile, char *fileName, xmlNodePtr cur, char *valueName, char *comment, char *units, int type,
//		char *recommendedValue);
//xmlNodePtr Util_XML_Create_Node_Next_Line(FILE *infile, char *fileName, xmlNodePtr cur, char *valueName, char *comment, char *units, int type);
//
//int Util_XML_Read_Array_Integer(int type, char *fileName, xmlNodePtr parent, int entry_type, char *key, int **p, int size);
//int Util_XML_Read_Array_Double(int type, char *fileName, char *errorPath, xmlNodePtr parent, int entry_type, char *key, double **p, int size);
//
//void Util_XML_Set_Node_Property(xmlNodePtr attributeNode, char *attributeName, char *attributeValue);
//void Util_XML_Add_Node_Property(xmlNodePtr attributeNode, char *attributeName, char *attributeValue);
//
//xmlNodePtr Util_XML_Create_Lookup_Node(xmlNodePtr parent);
//xmlNodePtr Util_XML_Create_Lookup_Value_Node(xmlNodePtr parent, char *value, char *description);
//
//xmlNodePtr Util_XML_Create_Node(int type, xmlNodePtr parent, char *attributeName, char *commentString, char *units, char *value);
//xmlNodePtr Util_XML_Get_Node(int type, xmlNodePtr parent, char *attributeName);
//xmlXPathObjectPtr Util_XML_Get_Node_List(int type, xmlNodePtr parent, char *attributeName);
//xmlNodePtr Util_XML_Get_Or_Create_Node(int type, xmlNodePtr parent, char *attributeName);
//void Util_XML_Set_Node_Value(int type, xmlNodePtr parent, char *attributeName, char *value);
//void Util_XML_Replace_Node_Value(int type, xmlNodePtr parent, char *attributeName, char *value, int size, int replaceIndex);
//
//double Util_XML_Get_Node_Value_Double(int type, xmlNodePtr node);
//int Util_XML_Get_Node_Value_Int(char *fileName, int type, xmlNodePtr node);
//char *Util_XML_Get_Node_Value_String(int type, xmlNodePtr node);
//
//int Util_XML_Get_Value_String(char *fileName, int type, int isRequired, xmlNodePtr parent, char *valueName, char *returnValue);
//int Util_XML_Get_Value_Double(char *fileName, int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName,
//		double *returnValue);
//int
//		Util_XML_Get_Value_Integer(char *fileName, int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName,
//				int *returnValue);
//
//void Util_XML_Read_Species_Param(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
//int Util_XML_Get_Param_Index(SpeciesParamStruct array[], int size, int paramID);
//char *Util_Get_Node_Name(xmlNodePtr node);
//double Util_XML_Get_Species_Node_Value(xmlNodePtr parent, int paramID, int guild, SpeciesParamStruct *paramStruct);

/* Regular Expressions */
#define elementsof(x)	(sizeof(x)/sizeof(x[0]))
int at_compileRegExpression(regex_t *regBuffer, char *str);

void Util_XML_Read_Species_Param(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
int Util_XML_Get_Param_Index(SpeciesParamStruct array[], int size, int paramID);

double Util_XML_Get_Species_Node_Value(xmlNodePtr parent, int paramID, int guild, SpeciesParamStruct *paramStruct);
extern SpeciesParamStruct speciesParamStructArray[tot_prms];
extern SpeciesParamStruct cohortSpeciesParamStructArray[cohortDepParams];

