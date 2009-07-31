
void Annual_Management(MSEBoxModel *bm, FILE *llogfp);
void tsFisheryTSFree(FisheryTimeSeries *fts, int nnts);

extern FPTYPE ***FFCDR, ***p_fishi, **k_cover, ***Effort_vdistrib, ****TACchange,
	****Qchange, ****DISCRDchange, ****p_fish_origi, ****mFCchange, ***SELchange,
	***EFFORTchange, ***Pchange, ***SWEPTchange, /****selectivity, */***Effort_hdistrib,
	**mEff, **FC_hdistrib, **MPAendangered, **SEASONAL, **effort_scale, ***CAPchange,
	**CatchSum, **gear_conflict, *oldFishEndDay, *scale_effort, *prev_mult,**origEffort_vdistrib,
	**FC_case, *DistPeak;


extern int *SP_of_Concerni;
