/* Sampling associated - used in initilisation and annual execution of tiered assessments */

void GenMnomial(double *prop, int ndim, int tc, double *c, int *iseed, int withrep);
void GenMnorm(double *vec, double *means, int *iseed, int np, double **tt, double *sg);

double xnorm(double mean, double sigg, int *iiseed);
