


/**
 *	\file The C header file containing the atManageStructure definition.
 *
 *
 *	Revisions:
 *
 *	28-10-2009 Bec Gorton
 *	Removed reference to files that are not in the management lib. Also moved some arrays into this module.
 *
 */
typedef struct {
	/**
	 * @name Annual catch output files. These are opened in Report_Annual_Fisheries_Stats
	 * and closed in freeManageStruct
	 */
	//@{

	/* The file to report annual TAC set */
	FILE *anntacfp;

	/* File containing management and fisheries performance measures */
	FILE *annhmindxfp;

	FPTYPE **mEff;
	FPTYPE **origEffort_vdistrib;

	FPTYPE *whichrefi;

	FPTYPE ***CAPchange;
	FPTYPE ***EFFORTchange;
	FPTYPE **gear_conflict;

	FPTYPE ***MPAendangeredlist;        /**< List of potential zoning (spatial management) based on
									           PET species needs */

	FPTYPE **MPAoverfishedlist;         /* List of potential zoning (spatial management) based on
									           overfished species (for US-like system) */

	FPTYPE ***LeverQueue;				/* MSY-based management queue */
}atManageStructure;




