/**
 *	\file The C header file containing the atEconomicStructure definition.
 *
 *
 *
 *
 */
typedef struct {
	/**
	 * @name Economic indicators per subfleet output file
	 */
	//@{
	FILE *anneconindfp;

	/* Quota and market prices */
	FILE *pricesfp;

	/* Effort schedule reporting output file*/
	FILE *efftschedfp;

	/* Realised annual effort schedule output file */
	FILE *realefftschedfp;

	/* Quota trade reporting output file */
	FILE *tradefp;

	/* Economic performance measures output file */
	FILE *anneconfp;

	/* Port Indicies output file*/
	FILE *annportfp;

	/* Quota Allocations output file - quota_per_fishery */
	FILE *quotaallocfp;

	/* Trade matrix output file */
	FILE *tradematrixfp;

	/* Monthly catch reporting output file*/
	FILE *tempcatchfp;

	/* Expected catch per month output file */
	FILE *expectedcatchpermonthfp;

	/* */
	FILE *deemedValuefp;


}atEconomicStructure;


