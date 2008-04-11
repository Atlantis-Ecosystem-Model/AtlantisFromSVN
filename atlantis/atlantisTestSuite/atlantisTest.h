
int init_suite1(void);
int clean_suite1(void);
int testSetupBoxModel(void);
/* Pointer to the file used by the tests. */

static MSEBoxModel *bm;

void checkEcologyData(MSEBoxModel *bm);
void checkEconomicData(MSEBoxModel *bm);
void checkManageData(MSEBoxModel *bm);
int fileCompare(char *file1, char*file2);
void checkAssessData(MSEBoxModel *bm);
void checkBMData(MSEBoxModel *bm);
int fileCompare(char *file1, char*file2);
