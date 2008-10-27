#define elementsof(x)	(sizeof(x)/sizeof(x[0]))

//static regmatch_t pmatch[32];

//typedef struct
//{
//	void		(*fp)(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);		// Function pointer
//    regex_t		regBuffer;    // regular expression
//} RegularExpressionStruct;

//void freeExpressions(RegularExpressionStruct *regularExpressionsArray,int numExpressions);
int compileRegExpression(regex_t *regBuffer, char *str);
int readArray(FPTYPE **values, int size, char *valueStr, FILE *fp, int entry_type, char *key);
int getSpeciesIndex(MSEBoxModel *bm, char *speciesName);
int getFunctionalGroupIndex(MSEBoxModel *bm, char *speciesName);
int getGuildSpeciesIndex(MSEBoxModel *bm, char *speciesName);
int getArrayIndex(char **Array, int arrayLength, char *str);

//int checkRegularExpressions
//(
//	MSEBoxModel *bm,
//	char *str,
//	char *valueStr,
//	FILE *fp,
//	RegularExpressionStruct *regularExpressionsArray,
//	int numExpressions
//);
typedef struct
{
	int			isLoaded;				/**< Location x coordinate */
    char		paramString[30];    /**< Location y coordinate */
} HashArrayStruct;
