//
// C++ Interface: atecologyInputConvert
//
// Description:
//
//
// Author: Bec Gorton,,,, <gor171@C000445-HF-LIN>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>


#define numEcologyParams 25
#define numEcologyStockParams 4
TagParamStruct *EcologyParamStructArray;

typedef struct
{
    char        tag[50];        // The tag to insert
    int         paramID;
    int			checkType;
    double		divider;
}  SpeciesParamStruct;


extern SpeciesParamStruct speciesParamStructArray[68];
extern int numSpeciesParams;


extern int numCohortSpeciesParams;
extern SpeciesParamStruct cohortSpeciesParamStructArray[7];


void ecol_setUpTagStruct(void);

void ecol_readSpeciesParam ( MSEBoxModel *bm, FILE *fp, int paramID, char *tag );
void ecol_readCohortSpeciesParam ( MSEBoxModel *bm, FILE *inputFP, int paramID, char *tag );
void ecol_readVERTDay ( MSEBoxModel *bm, FILE *inputFP, char *tag );
int *checkFlags;

void VERTFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);

HashArrayStruct *ecolArrayStrings;
extern int ecolArrayHashSize;

/* The functions that are called when a regular expression is matched */
void VERTnightFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void VERTdayFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void readDietAvailabilityFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void distribVERTFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void recruit_hdistribFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void stock_structFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void ageDietAvailFuntion(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void spVERTFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void mum_spVERTFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void FSBSFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void msSBFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void msFDFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void MigIOBoxFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void migrateIOFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void recruit_vdistriFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void KMIGa_Function(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void pSTOCKFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void KDENRFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void recSTOCKFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);
void habitatFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);

/* Read in the stock parameters */
void setStockRegularExpressions(MSEBoxModel *bm);
void readStockParameters(FILE *fp, MSEBoxModel *bm, hash *arrayHash);
void popratioStockFunction(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);


// The checking functions.
hash *addVERTChecks(MSEBoxModel *bm);
hash *addSPVertChecks(MSEBoxModel *bm);
hash *adddistribVERTCheck(MSEBoxModel *bm);
hash *addHDistribCheck(MSEBoxModel *bm);
hash *addStockStructCheck(MSEBoxModel *bm);
hash *addpSPageeatCheck(MSEBoxModel *bm);
hash *addC_spVERTCheck(MSEBoxModel *bm);
hash *addMum_spVERTCheck(MSEBoxModel *bm);
hash *addFSPBCheck(MSEBoxModel *bm);
hash *addMS_SBCheck(MSEBoxModel *bm);
hash *addMS_FDCheck(MSEBoxModel *bm);
hash *addMigIOBoxCheck(MSEBoxModel *bm);
hash *addMigrateIOCheck(MSEBoxModel *bm, char *str);
hash *addVDistribCheck(MSEBoxModel *bm);
hash *addKMIGCheck(MSEBoxModel *bm);
hash *addHabitatCheck(MSEBoxModel *bm);
hash *addPopratioStockCheck(MSEBoxModel *bm);
hash *addPSTOCKCheck(MSEBoxModel *bm);
hash *addKDENRCheck(MSEBoxModel *bm);
hash *addRECSTOCKCheck(MSEBoxModel *bm);

hash *addMigrateReturnCheck(MSEBoxModel *bm);
hash *addMigrateTimeCheck(MSEBoxModel *bm);
hash *addMigratePeriodCheck(MSEBoxModel *bm);
hash *addMigrateFSMCheck(MSEBoxModel *bm);
hash *addMigrateFSMGCheck(MSEBoxModel *bm);
hash *addMigrateReturnStockCheck(MSEBoxModel *bm);


void checkEcolHashTable(MSEBoxModel *bm, hash *hash_pt);



/*
 * The functions to read in the data from the input XML file.
 */
void ReadVERTFunction(MSEBoxModel *bm,  xmlDocPtr doc);
void ReadVertebrateFoodAvail(MSEBoxModel *bm,  xmlDocPtr doc);
void ReadInvertebrateFoodAvail(MSEBoxModel *bm,  xmlDocPtr doc);
void ReadSesonalDistXML(MSEBoxModel *bm, xmlDocPtr doc);
void ReadVertSpeciesXML(MSEBoxModel *bm, xmlDocPtr doc, char *parameterName, FPTYPE **array, int size, int checkType);
void ReadVertSpeciesIntegerXML(MSEBoxModel *bm, xmlDocPtr doc, char *parameterName, int **array, int size, int checkType);
void ReadVertSpeciesFirstXML(MSEBoxModel *bm, xmlDocPtr doc, char *parameterName, FPTYPE **array, int size, int checkType);
void ReadAgeDietAvailXML(MSEBoxModel *bm, xmlDocPtr doc);
void ReadClearanceRatesXML(MSEBoxModel *bm, xmlDocPtr doc);
void ReadVertebrateGrowthRateXML(MSEBoxModel *bm, xmlDocPtr doc);
void ReadMigrateIOBoxXML(MSEBoxModel *bm, xmlDocPtr doc);
void ReadMigrateIOXML(MSEBoxModel *bm, xmlDocPtr doc, char *parameterName, int parameterIndex);
