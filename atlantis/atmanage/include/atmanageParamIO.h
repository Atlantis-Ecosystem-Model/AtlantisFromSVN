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


/*
	This structure holds information about the parameters to read into the bm->SP_FISHERYprms array.
	These structures are used to build a single large regular expression.
	When any tags are found that match this regular expression in the input file are found they
	are enclosed in a specified start and end tag.
	The manage_readParams function then looks for instances of the start tag and calls the groupSpecificFunction
	to handle the data that should be read.
*/
struct GroupSpecificTags{
	char tag[50];
	char str[50];
	char regEx[50];
	int paramID;
	int	check;
	int endFlag;
	int includeVERT;
};

/*
	This is a key function that parses the input file.
*/
void manage_readGroupParams ( MSEBoxModel *bm, FILE *inputFP, int index);

extern int numManageParams;
extern int numFirstPassParams;
extern int numSecondPassParams;
//TagParamStruct *ManageParamStructArray;
extern int manageArrayHashSize;

//void manage_readParams ( MSEBoxModel *bm, FILE *inputFP, int startIndex, int endIndex);
void manage_setUpTagStruct(void);

HashArrayStruct *manageArrayStrings;


void checkManageHashTable(MSEBoxModel *bm, hash *hash_pt);
#define NUM_TAGS  34
extern struct GroupSpecificTags manageTags[NUM_TAGS];



enum endFlag {END, START};

//
//
///* Check functions */
//hash *addGroupSpecificChecks(MSEBoxModel *bm, int index);
//hash *addmEffChecks ( MSEBoxModel *bm );
//hash *addk_coverChecks ( MSEBoxModel *bm );
//hash *addEffort_hdistribChecks ( MSEBoxModel *bm );
//hash *addEffort_vdistribChecks( MSEBoxModel *bm );
//hash *addFC_HABITATlikeChecks ( MSEBoxModel *bm );
//hash *addFgear_conflictChecks ( MSEBoxModel *bm );
//hash *addco_spChecks ( MSEBoxModel *bm );
//hash *addTargetChecks ( MSEBoxModel *bm );
//hash *addTS_agedistribChecks ( MSEBoxModel *bm );
//hash *addRegTACChecks ( MSEBoxModel *bm );
//hash *addBiTAC_RegChecks ( MSEBoxModel *bm );
//hash *addFC_caseChecks ( MSEBoxModel *bm );
//hash *addPortsChecks ( MSEBoxModel *bm );
//
///* Tag functions */
//void groupSpecificFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void mEffFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void k_coverFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void Effort_hdistribFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void origEffort_vdistribFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void FC_HABITATlikeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void gear_conflictFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void co_spFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void targetFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void TS_agedistribFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void RegTACFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void BiTAC_spFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void FC_caseFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void PortsFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//
//
///* Second pass  */
//
//hash *addQchangeChecks ( MSEBoxModel *bm );
//hash *addTACchangeChecks ( MSEBoxModel *bm );
//
//hash *addEFFORTchangeChecks ( MSEBoxModel *bm );
//hash *addmFCchangeChecks ( MSEBoxModel *bm );
//hash *addFFCDRChecks ( MSEBoxModel *bm );
//hash *addselectivityChecks ( MSEBoxModel *bm );
//hash *addbasketTACChecks ( MSEBoxModel *bm );
//hash *addPChangeChecks ( MSEBoxModel *bm );
//hash *addCAPChangeChecks ( MSEBoxModel *bm );
//hash *addSELChangeChecks ( MSEBoxModel *bm );
//hash *addSWEPTChangeChecks ( MSEBoxModel *bm );
//hash *addDISCRDchangeChecks ( MSEBoxModel *bm );
//hash *addPortPopChecks ( MSEBoxModel *bm );
//hash *addFCcocatchChecks ( MSEBoxModel *bm );
//
//void QchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void DISCRDchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void EFFORTchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void mFCchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void FFCDRFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void selectivityFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void sp_basketFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void SELchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void PchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void CAPchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void SWEPTchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void TACchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void POPchangeFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );
//void FCcocatchFunction ( MSEBoxModel *bm, char *str, char *valueStr, FILE *fp );

