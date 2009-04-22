#ifndef ATTEST_H_
#define ATTEST_H_


void testCatchOutput(MSEBoxModel *bm);

void testTracerOutput
(
    MSEBoxModel *bm, 
    char *totalFileName, 
    char *cohortFileName,
    char (*getTotalString)(MSEBoxModel *bm, int fgIndex),
    char (*getCohortString)(MSEBoxModel *bm, int fgIndex, int cohort)
    
);

void testCatchTracers(MSEBoxModel *bm);


#endif /*ATTEST_H_*/
