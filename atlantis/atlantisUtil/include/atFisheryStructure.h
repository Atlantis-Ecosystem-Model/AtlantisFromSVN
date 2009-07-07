


/**
 *	The structure that is used to store information about each functional group
 *	in the model.
 */
typedef struct {
    char fisheryCode[20];					/**< The code used to identify this fishery in the input files */
	char name[200];						/**< The verbose name */
	int index;

}FisheryStruct;
FisheryStruct *FisheryArray;
