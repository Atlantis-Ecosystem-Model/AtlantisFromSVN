
int init_suite1(void);
int clean_suite1(void);
void testSetupBoxModel(void);
/* Pointer to the file used by the tests. */

void checkEcologyData(MSEBoxModel *bm);
void checkEconomicData(MSEBoxModel *bm);
void checkManageData(MSEBoxModel *bm);
int fileCompare(char *file1, char*file2);
void checkAssessData(MSEBoxModel *bm);
void checkBMData(MSEBoxModel *bm);
int fileCompare(char *file1, char*file2);

void outputEcologyData(MSEBoxModel *bm, FILE *fp);

/* The ecology tests */
int init_EcologySuite(void);
int clean_EcologySuite(void);
void testDoPrimaryProduction(void);
void testBiologyProcess(void);


void setupBoxModel(MSEBoxModel *bm);