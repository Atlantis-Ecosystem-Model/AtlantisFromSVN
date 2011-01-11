/**
 * \ingroup atUtil
 * \file atFisheryStructure.h
 *
 * <b>Revisions</b>
 *
 * 	29-01-2010 Bec Gorton
 * 	Added the totalEffortTracer and averageCatchSizeTracer arrays to the FisheryStruct to store the indices
 * 	of the harvest tracers.
 * 	This allows us to remove the old variables used to store the tracers and re-write the code that sets these tracers.
 *
 *	03-02-2010 Bec Gorton
 *	Added this isRec flag so we know if the fishery is a recreational fishery. In the future we might want more than one slot for
 *	rec fisheries.
 *
 */


/**
 *	The structure that is used to store information about each functional group
 *	in the model.
 */
typedef struct {
    char fisheryCode[20];					/**< The code used to identify this fishery in the input files */
	char name[200];						/**< The verbose name */
	int index;

	int totalEffortTracer;
	int averageCatchSizeTracer;
	int isRec;

}FisheryStruct;
FisheryStruct *FisheryArray;
