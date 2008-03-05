/* Global variables */
extern int verbose;
extern int fishtest;
extern int killed;
extern int do_biology;
extern int do_physics;
extern int do_assess;
extern int do_manage;
extern int do_economics;




static FILE *logfp = NULL;
static FILE *haltfp = NULL;

/* Storage for new values at each time step */
FPTYPE ***newwctr; /* new water column tracer */
FPTYPE ***newsedtr; /* new sediment tracer */

void    Usage(void);
void    setkill(void);

void    setupMSEBoxModel(int argc, char *argv[], MSEBoxModel *bm);

/* Prototypes for routines used in this file */

void    set_up_vvdistrib(MSEBoxModel *bm);
