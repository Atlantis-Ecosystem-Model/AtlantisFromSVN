#ifndef ATRLINK_H_
#define ATRLINK_H_

// More general routinea
void R_Linkage_Start(MSEBoxModel *bm);

//Redus related
void intRedus();
void create_r_redus_object(int numSP, const char** names, int endYear);
void redus_do_assessment(int minyearC, int maxyearC, char* groupCodeC);
void redus_update_biomass(int year, char* groupCode, double biomass);

double redus_do_hcr(int curyearC, char* groupCodeC);

int initRedus();
int redus_getRintObject(char *name);
int exec_r(const char* str);
int freeRedus();

const char** redus_getRvecObject(char *name, int *length);

#endif /* ATRLINK_H_ */
