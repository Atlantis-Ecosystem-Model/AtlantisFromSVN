


/**
 *	\file The C header file containing the atManageStructure definition.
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
	FILE *anndpffp;
	FILE *anndiscardfp;
	FILE *anneffortfp;
	FILE *annBrokenStickfp;


	/* The file to report annual TAC set */
	FILE *anntacfp;

	/* File containing management and fisheries performance measures */
	FILE *annhmindxfp;

}atManageStructure;




