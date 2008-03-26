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

void output1DArrayInt(FILE *fp, int *array, int dim1, char *name);
void output1DArray(FILE *fp, double *array, int dim1, char *name);
void output2DArray(FILE *fp, double **array, int dim1, int dim2, char *name);
void output2DArrayInt(FILE *fp, int **array, int dim1, int dim2, char *name);
void output3DArray(FILE *fp, double ***array, int dim1, int dim2, int dim3, char *name);
void output3DArrayInt(FILE *fp, int ***array, int dim1, int dim2, int dim3, char *name);
void output4DArray(FILE *fp, double ****array, int dim1, int dim2, int dim3, int dim4, char *name);