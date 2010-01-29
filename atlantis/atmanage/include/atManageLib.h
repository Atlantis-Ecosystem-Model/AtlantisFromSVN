/**
  \defgroup atmanage atmanage

  The file that defines the management functions that are used outside the library.

	Bec Gorton
	CSIRO Marine and Atmospheric Research 2009

	Revisions

		28-10-2009 Bec Gorton
		Added the getMaxFISHERYParmValue and getMaxSP_FISHERYParmValue - these functions find the max value for a given parameter in the appropriate array.

 **/

/**
 * Annual Management Functions.
 *
 */
void Manage_Annual_Calculations(MSEBoxModel *bm, FILE *llogfp);
int getMaxFISHERYParmValue ( MSEBoxModel *bm, int paramIndex );
int getMaxSP_FISHERYParmValue ( MSEBoxModel *bm, int paramIndex );

void Manage_Init(MSEBoxModel *bm, FILE *llogfp);


/* Effort calculations */
void	Manage_Calculate_Total_Effort(MSEBoxModel *bm, FILE *llogfp);

extern FPTYPE ***p_fishi, **k_cover, ***Effort_vdistrib, ****p_fish_origi,
	**FC_hdistrib, **MPAendangered, **SEASONAL, **effort_scale,
	*oldFishEndDay, *scale_effort, *prev_mult, **FC_case, *DistPeak, *FrefAi, *LeverUsei;
