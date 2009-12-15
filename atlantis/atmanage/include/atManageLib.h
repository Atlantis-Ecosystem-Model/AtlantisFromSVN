/**
  \defgroup atmanage atmanage

  The file that defines the management functions that are used outside the library.

	Bec Gorton
	CSIRO Marine and Atmospheric Research 2009

	Revisions

		28-10-2009 Bec Gorton
		Added the getMaxFISHERYParmValue and getMaxSP_FISHERYParmValue - these functions find the max value for a given parameter in the appropriate array.

 **/

void Annual_Management(MSEBoxModel *bm, FILE *llogfp);
void tsFisheryTSFree(FisheryTimeSeries *fts, int nnts);
int getMaxFISHERYParmValue ( MSEBoxModel *bm, int paramIndex );
int getMaxSP_FISHERYParmValue ( MSEBoxModel *bm, int paramIndex );

extern FPTYPE ***p_fishi, **k_cover, ***Effort_vdistrib, /*****TACchange, */****p_fish_origi,
	/****Effort_hdistrib,	*/**FC_hdistrib, **MPAendangered, **SEASONAL, **effort_scale,
	*oldFishEndDay, *scale_effort, *prev_mult, **FC_case, *DistPeak, *FrefAi, *LeverUsei;
