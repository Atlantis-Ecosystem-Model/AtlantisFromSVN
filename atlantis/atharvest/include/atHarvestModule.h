


/**
 *	\file The C header file containing the atHarvestModule definition.
 *
 *
 *
 *
 */
typedef struct {
	/**
	 * @name Annual catch output files. These are opened in Report_Annual_Fisheries_Stats
	 * and closed in freeManageStruct
	 */
	//@{
	FILE *anncatchfp;
	FILE *annreccatchfp;
	FILE *anncpffp;
	FILE *anndiscardfp;
	FILE *anneffortfp;

}atHarvestStructure;




