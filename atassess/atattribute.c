/*********************************************************************

    File:           atattribute.c
    
    Created:        8/8/2004
    
    Author:         Beth Fulton
    
    Purpose:        Routines to calculate true value of attributes.
					Modified from general bay version of sampling model

    Arguments:      bm    - Pointer to box model.

    Returns:        void
    
    Revisions:      8/8/2004 Created from southeast attribute.c

					12/9/2004 Adding annual_sample to reduce code for
					calculating attributes

					21/9/2004 Created atecology.c from mseecom.c. And renamed
 					FSL, FSO, FSF, FST and FSG to generic names so apply to
 					other models/generic case.
 					FDC -> FSL  (Ling -> Demersal_DC_Fish)
 					FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 					FSF -> FDB  (Flathead -> Demersal_B_Fish)
 					FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 					FSG -> SHB  (Gummy_Shark -> Shark_B)

					22/9/2004 Replaced numbers in switch statements with id
					guild numbers.

					7/10/2004 Added write out for additional bioloigcal groups
					(PWN, BFF, BML, FBP, FDE, FDF, FVB, SHR, SSK, REP, SP, WDG)

					16/8/2005 Put in default case for all switch statements

*********************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"

void AtrributeValues(MSEBoxModel *bm, FILE *ofp)
/* Calculates true values of the attributes that the indices supposedly proxy */
{
	int b, k, j, sp, charindx, jj, matage, nt;
	double step1, newnums, scalarsum;
	
	nt = (int)(bm->dt/86400);

	if( verbose )
		fprintf(stderr,"Calculating true attribute values\n");

	/* Save old numbers of babies (young of the year) */
	for(b=0; b<bm->nfzones; b++){
		charindx = 0;
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			if(bm->SP_prms[sp][isbird_id] > 1){
				/* Seabirds and penguins */
				oldbaby[charindx][b] = stockinfo[sstocknums_id][sp][b] 
					* individVERTinfo[istocknums_id][0][sp][b];
				charindx++;
			}
			if(bm->SP_prms[sp][ismammal_id] > 0){
				/* Mammals */
				step1 = minpool;
				/* Note: Using year classes so use agemat * age classsize */
				matage = (int)(bm->SP_prms[sp][age_mat_id] * bm->SP_prms[sp][AgeClassSize_id]);
				if(matage > bm->maxage)
					matage = bm->maxage;

				for(jj=0; jj<matage; jj++){
					scalarsum = 0;
					for(k=0; k<bm->K_num_size; k++){
						newnums = stockinfo[sstocknums_id][sp][b] 
							* individVERTinfo[istocknums_id][k][sp][b] 
							* agelengthkey[k][jj][sp][b];
						scalarsum += individVERTinfo[istocknums_id][k][sp][b] 
							* agelengthkey[k][jj][sp][b];
						step1 += newnums;
					}
				}
				oldbaby[charindx][b] = step1;
				charindx++;
			} 
		}
	} 

	/* Now that the the number of babies has been recorded reset the data flag 
	Actually dropped the reset so that got results more typical of real data,
	i.e. data not lagged.
	firstdata = 0;
		
	/* Initialise arrays */
	for(b=0; b<bm->nfzones; b++){
		for(k=0; k<3; k++){
			sampleprocess[k][b] = 0.0;
			samplephys[k][b] = 0.0;
		}
		for(k=3; k<6; k++){
			samplephys[k][b] = 0.0;
		}
		for(k=0; k<bm->K_num_invert+bm->K_num_detritus; k++){
			samplebiom[k][b] = 0.0;
		}
		for(k=0; k<bm->K_num_prod; k++){
			sampleprod[k][b] = 0.0;
		}
		for(k=0; k<bm->K_num_eat; k++){
			sampleeat[k][b] = 0.0;
		}
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			for(k=0; k<bm->K_num_size; k++){
				for(j=0; j<7; j++){
					individVERTinfo[j][k][sp][b] = 0.0;
				}
			}
		}
		for(k=0; k<bm->K_num_vert_sp; k++)
			for(j=0; j<11; j++)
				stockinfo[j][k][b] = 0.0;
		for(k=0; k<bm->K_num_invfished; k++)
			for(j=0; j<3; j++)
				invstockinfo[j][k][b] = 0.0;
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			for(k=0; k<bm->maxage; k++)
				for(j=0; j<bm->K_num_size; j++)
 					agelengthkey[j][k][sp][b] = 0.0;
		}
	}

	/* Invertebrate attributes */
	InvertebrateAttributes(bm);

	/* mammal attributes */
	CharismaticAttributes(bm);

	/* Fisheries attributes */
	FisheriesAttributes(bm, ofp);
	

	/* Fish attributes */
	FishAttributes(bm);

	/* Calculate Indices */
	TrueValues(bm, ofp);

	/* Write output files */
	WriteAttributes(bm, nt);

	return;
}


void InvertebrateAttributes(MSEBoxModel *bm)
/* This reads in the value of the tracer at each timestep
*/
{
	int bb, b, i, z;
	double sample, min;

	/* Scientific sampling */

	if( verbose )
		fprintf(stderr,"Invert attributes\n");

	for(bb=0; bb<bm->nsbox; bb++){
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;

		/* Physical characteristics */
		sample = phys[salinity_id][b];
		samplephys[0][z] += sample * samplearea[bb];
		for(i=light_wc_id; i<don_wc_id; i++){
			sample = phys[i][b];
			samplephys[i-2][z] += sample * samplearea[bb];
		}
		/* Processes */
		for(i=0; i<3; i++){
			sample = physprocess[i][b];
			sampleprocess[i][z] += sample * samplearea[bb];
		}
		/* Biomass */
		for(i=PLinv_id; i<bm->K_num_invert+bm->K_num_detritus; i++){
			sample = biolbiom[i][b];
			samplebiom[i][z] += sample * samplearea[bb];
		}

		/* Production */
		for(i=PLinv_id; i<bm->K_num_prod; i++){
			sample = biolprod[i][b];
			sampleprod[i][z] += sample * samplearea[bb];
		}
		
		/* Consumption */
		for(i=ZSeat_id; i<bm->K_num_eat; i++){
			sample = bioleat[i][b];
			sampleeat[i][z] += sample * samplearea[bb];
		}
		
	}	

	/* Get minimum consumption term for inverts */
	for(z=0; z<bm->nfzones; z++){
		min = MAXDOUBLE;
		for(i=0; i<bm->K_num_eat; i++)
			if((sampleeat[i][z] > 0.0) && (sampleeat[i][z] < min))
				min = sampleeat[i][z];
		mineat[z] = min;
	}

	return;

}


void CharismaticAttributes(MSEBoxModel *bm)
/* Fisheries independent sampling and also estimates of biomass etc based on catch for the
mammal groups (mammals and birds) */
{

	int chrt, b, z, i, j, k, indx, bb, nraw, sp, naa, nsubages, 
		ninsubage, ltc, cage, fishery_id;
	double wgt, lngth, raw, rawN, rawW, sum, vol;

	int cmaxage = bm->maxage - 1;
	int cmaxsize = bm->K_num_size - 1;

	if( verbose )
		fprintf(stderr,"mammal attributes\n");

	/* Initialise the local arrays */
					
	for(z=0; z<bm->nfzones; z++){
		for(k=0; k<4; k++){
			for(sp=0; sp<bm->K_num_vert_sp; sp++){ 
				totnums[k][sp][z] = 0.0;
			}
		}
		for(k=0; k<3; k++){
			for(chrt=0; chrt<bm->K_num_sampleage; chrt++){
				samplenums[chrt][k] = 0.0;
			}
		}
	}

	/* Initialise the bins */
	for(i=0; i<bm->K_num_size; i++)
		for(b=0; b<bm->nfzones; b++)
			for(k=0; k<bm->K_num_vert_sp; k++)
				if((bm->SP_prms[k][isbird_id] > 0) || (bm->SP_prms[k][ismammal_id] > 0)){
					for(j=0; j<5; j++)
						sizebins[j][k][b][i][0] = 0.0;
				}

	for(k=0; k<bm->K_num_vert_sp; k++)
		if((bm->SP_prms[k][isbird_id] > 0) || (bm->SP_prms[k][ismammal_id] > 0)){
			for(b=0; b<bm->nfzones; b++)
				for(j=0; j<bm->maxage; j++)
					for(i=0; i<bm->K_num_size; i++)
						agebins[k][b][j][i] = 0.0;
		}

	for(b=0; b<bm->nfzones; b++)
		for(j=0; j<bm->K_num_charis; j++)
			oldbaby[j][b] = 0;

	for(b=0; b<bm->nbox; b++){
		if( bm->boxes[b].type != BOUNDARY ) {
			z = bm->boxes[b].zone - 1;

			for(sp=0; sp<bm->K_num_vert_sp; sp++){
				if(bm->SP_prms[sp][isbird_id] > 0){
					for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
						if(chrt < 2){
							/* Get juvenile and newly fledged bird information */
							/* Weights */
							raw = biolVERTinfo[bstruct_id][SP_id][chrt][b] + biolVERTinfo[bres_id][SP_id][chrt][b];
							rawW = raw;
							individVERTinfo[iweight_id][chrt][SP_id][z] += raw;

							/* Numbers in stock */
							raw = biolVERTinfo[bstocknums_id][SP_id][chrt][b];
							rawN = raw;
							individVERTinfo[istocknums_id][chrt][SP_id][z] += raw;
							if(chrt)
								oldbaby[SPchar_id][z] += raw; 

							/* Numbers in catch*/
							raw = biolVERTinfo[bcatchnums_id][SP_id][chrt][b];
							individVERTinfo[icatchnums_id][0][SP_id][z] += raw;

							/* Biomass */
							individVERTinfo[ibiomass_id][chrt][SP_id][z] += rawW * rawN / (bm->boxes[b].area + TINY);

							/* Discards */
							raw = biolVERTinfo[bdiscards_id][SP_id][chrt][b];
							individVERTinfo[idiscards_id][chrt][SP_id][z] += raw;
							
						} else {
							/* Get Adult bird information */
							/* Weights */
							raw = biolVERTinfo[bstruct_id][SP_id][chrt][b] + biolVERTinfo[bres_id][SP_id][chrt][b];
							rawW = raw;
							individVERTinfo[iweight_id][2][SP_id][z] += raw;

							/* Numbers in stock */
							raw = biolVERTinfo[bstocknums_id][SP_id][chrt][b];
							rawN = raw;
							individVERTinfo[istocknums_id][2][SP_id][z] += raw;

							/* Numbers in catch*/
							raw = biolVERTinfo[bcatchnums_id][SP_id][chrt][b];
							individVERTinfo[idiscards_id][2][SP_id][z] += raw;

							/* Biomass */
							individVERTinfo[ibiomass_id][2][SP_id][z] += rawW * rawN / (bm->boxes[b].area + TINY);

							/* Discards */
							raw = biolVERTinfo[bdiscards_id][SP_id][chrt][b];
							individVERTinfo[idiscards_id][2][SP_id][z] += raw;
						}	
					}
				}
			}
			/* Total mammal stock numbers */
			for(sp=0; sp<bm->K_num_vert_sp; sp++){
				if(bm->SP_prms[sp][ismammal_id] > 0){
					for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
						raw = biolVERTinfo[bstocknums_id][sp][chrt][b];
						stockinfo[sstocknums_id][sp][z] += raw;
					}
				}
			}
		}
	}
	for(z=0; z<bm->nfzones; z++){	
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			if(bm->SP_prms[sp][isbird_id] > 0){
				for(chrt=0; chrt<3; chrt++){
					/* Bird stock biomasses */
					stockinfo[sbiomass_id][sp][z] += individVERTinfo[ibiomass_id][chrt][sp][z];
					
					/* Bird stock numbers */
					stockinfo[sstocknums_id][sp][z] += individVERTinfo[istocknums_id][chrt][sp][z];

					/* Bird catch numbers */
					stockinfo[scatchnums_id][sp][z] += individVERTinfo[icatchnums_id][chrt][sp][z];
				}
				for(chrt=0; chrt<3; chrt++){
					/* Normalise individual bird numbers */
					individVERTinfo[istocknums_id][chrt][sp][z] /= (stockinfo[sstocknums_id][sp][z] + TINY);
					individVERTinfo[icatchnums_id][chrt][sp][z] /= (stockinfo[scatchnums_id][sp][z] + TINY);
				}
			}
		}
	}

	for(bb=0; bb<bm->nsbox; bb++){
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;
		vol = phys[vol_id][b];

		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			if(bm->SP_prms[sp][ismammal_id] > 0){
				indx = sp;
				fishery_id = bm->Fisheries_Indices[sp][primary_fishery_id];
				/* Sampling mammal size structure per zone */
				for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
					/* Size and weight */			
					wgt = biolVERTinfo[bstruct_id][sp][chrt][b] + biolVERTinfo[bres_id][sp][chrt][b];
					lngth = GetLength(wgt,indx);
					
					/* Stock */
					raw = biolVERTinfo[bstocknums_id][sp][chrt][b];
					nraw = (int)(ceil(raw));
					SortLengthWeight(0,1,sizestocknums_id,z,indx,fishery_id,lngth,nraw,wgt,cmaxsize,&ltc);
					nsubages = (int)(ceil(bm->SP_prms[sp][AgeClassSize_id] + 0.5));
					for(naa=0; naa<nsubages; naa++){
						/* Assume animal uniformly distributed in age class - may not be right! */
						cage = (int)(floor((chrt + drandom(0, 1)) * bm->SP_prms[sp][AgeClassSize_id] + 0.5));
						ninsubage = nraw/nsubages;
						LengthAgeKey(z,indx,cmaxsize,lngth,cage,cmaxage,ninsubage);
					}

					/* Catch */
					raw = biolVERTinfo[bcatchnums_id][sp][chrt][b];
					nraw = (int)(ceil(raw));
					SortLengthWeight(0,1,sizecatchnums_id,z,indx,fishery_id,lngth,nraw,wgt,cmaxsize,&ltc);

					/* Discards */
					raw = biolVERTinfo[bdiscards_id][sp][chrt][b];
					nraw = (int)(ceil(raw));
					SortLengthWeight(0,1,sizediscardnums_id,z,indx,fishery_id,lngth,nraw,wgt,cmaxsize,&ltc);
				
					if(bm->annual_sample){
						/* Mammal Production */
						raw = biolVERTinfo[bprod_id][sp][chrt][b];
						stockinfo[sprod_id][sp][z] += raw * samplearea[bb] 
							* ceil(biolVERTinfo[bstocknums_id][sp][chrt][b]) / (vol + TINY);

						/* Mammal Consumption */
						raw = biolVERTinfo[beat_id][sp][chrt][b];
						stockinfo[seat_id][sp][z] += raw * samplearea[bb];
					}
				}
			}
		}
		
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			if(bm->SP_prms[sp][isbird_id] > 0){
				for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
					/* Bird production */
					raw = biolVERTinfo[bprod_id][sp][chrt][b];
					stockinfo[sprod_id][sp][z] += raw * samplearea[bb]
						* ceil(biolVERTinfo[bstocknums_id][sp][chrt][b]) / (vol + TINY);
						
					/* Bird consumption */
					raw = biolVERTinfo[beat_id][sp][chrt][b];
					stockinfo[seat_id][sp][z] += raw * samplearea[bb];
				}
			}
		}
	}

	/* Scaling size structure per zone so it sums to one */
	for(z=0; z<bm->nfzones; z++){
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			if(bm->SP_prms[sp][ismammal_id] > 0){
				indx = sp;
				for(i=0; i<bm->K_num_size; i++){
					for(j=1; j<4; j++){
						totnums[j][indx][z] += sizebins[j][indx][z][i][0];
					}
				}
			}
		}
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			if(bm->SP_prms[sp][ismammal_id] > 0){
				indx = sp;
				for(i=0; i<bm->K_num_size; i++){
					/* Size distribution */
					individVERTinfo[istocknums_id][i][sp][z] = sizebins[sizestocknums_id][indx][z][i][0] 
						/ (totnums[totstocknums_id][indx][z] + TINY);
					
					/* Average weight of individual in that size bin */
					individVERTinfo[iweight_id][i][sp][z] = sizebins[sizeweight_id][indx][z][i][0] 
						/ (totnums[totstocknums_id][indx][z] + totnums[totcatchnums_id][indx][z]
						+ totnums[totdiscardnums_id][indx][z] + TINY);

					/* Biomass */
					individVERTinfo[ibiomass_id][i][sp][z] = stockinfo[sstocknums_id][indx][z]
						* individVERTinfo[istocknums_id][i][sp][z] * individVERTinfo[iweight_id][i][sp][z];
					
					/* Stock biomass */
					stockinfo[sbiomass_id][sp][z] += individVERTinfo[ibiomass_id][i][sp][z];
					
					/* Size distribution of catch */
					individVERTinfo[icatchnums_id][i][sp][z] = sizebins[sizecatchnums_id][indx][z][i][0] 
						/ (totnums[totcatchnums_id][indx][z] + TINY);
					
					/* Size distribution of discards */
					individVERTinfo[idiscards_id][i][sp][z] = sizebins[sizediscardnums_id][indx][z][i][0]
						/ (totnums[totdiscardnums_id][indx][z] + TINY);
					
					/* Age-length keys */
					sum = 0.0;
					for(j=0; j<bm->maxage; j++){
						agelengthkey[i][j][sp][z] = agebins[sp][z][j][i];
					/* Normalise so each length bin adds up to one across the ages */
						sum += agelengthkey[i][j][sp][z];
					}
					for(j=0; j<bm->maxage; j++)
						agelengthkey[i][j][sp][z] /= (sum + TINY);
				}
			}
		}
	}

	return;

}

void FisheriesAttributes(MSEBoxModel *bm, FILE *ofp)
/* Sums over the sample timestep so you have total fisheries catch (etc) for the period
as the collected records */
{
	int b, i, k, z, chrt, j, bb, nraw, indx, nf, ij,
		sp_id, fishery_id, done_already, sp, ltc;
	double raw, wgt, lngth;

	int cmaxage = bm->maxage - 1;
	int cmaxsize = bm->K_num_size - 1;

	if( verbose )
		fprintf(stderr,"Fisheries attributes\n");

	/* Reset the totals to zero */
	if(bm->annual_sample == numsteps){
		for(b=0; b<bm->nbox; b++){
			for(i=0; i<bm->K_num_impacted_sp; i++){
				for(nf=0; nf<bm->K_num_fishedpsp; nf++){
					for(k=0; k<3; k++)
						fishery[k][nf][i][b] = 0.0;
				}
			}
		}
	
	/* Get totals since last raw period (e.g. sum over the year)
	*/
		for(b=0; b<bm->nbox; b++){
			if( bm->boxes[b].type != BOUNDARY ) {
				for(k=0; k<bm->K_num_fished_sp; k++){
					sp_id = bm->SPid[k];
					for(nf=0; nf<bm->K_num_fishedpsp; nf++){
						/* Determine id */
						fishery_id = bm->Fisheries_Indices[sp_id][nf];
						if(fishery_id == No_such_fishery_id){
							/* Nothing to do here as no more fisheries on this
							group so skip to the next group */
							break;
						} else {
							/* Assign values */
							for(ij=0; ij<bm->boxes[b].nz; ij++)
								fishery[fcatch_id][nf][sp_id][b] += bm->CumCatch[k][nf][b][ij];
							fishery[feffort_id][nf][sp_id][b] += bm->CumEffort[fishery_id][b];
							fishery[fdiscards_id][nf][sp_id][b] += bm->CumDiscards[sp_id][nf][b];
						}
					}
				}

				for(k=0; k<bm->K_num_impacted_sp; k++){

					/* Check whether already done in loop above, if they have skip to next k */
					done_already = 0;
					switch(k){
					case FPL_id:
					case FPO_id:
					case FPS_id:
					case FVD_id:
					case FVV_id:
					case FVS_id:
					case FVB_id:
					case FVT_id:
					case FVO_id:
					case FMM_id:
					case FMN_id:
					case FBP_id:
					case FDD_id:
					case FDE_id:
					case FDS_id:
					case FDB_id:
					case FDC_id:
					case FDO_id:
					case FDF_id:
					case FDM_id:
					case FDP_id:
					case SHB_id:
					case SHD_id:
					case SHC_id:
					case SHP_id:
					case SHR_id:
					case SSK_id:
					case PIN_id:
					case WHB_id:
					case WHT_id:
						done_already = 1;
						break;
					case SB_id:
					case SP_id:
					case REP_id:
					case WDG_id:
					case WHS_id:
						done_already = 0;
						break;
					case CEPguild_id:
					case BFSguild_id:
					case BFFguild_id:
					case BFDguild_id:
					case BGguild_id:
					case PWNguild_id:
					case BMDguild_id:
					case BMLguild_id:
					case BMSguild_id:
					case ZLguild_id:
						done_already = 1;
						break;
					case BCguild_id:
					case MAguild_id:
					case ZGguild_id:
					case BDguild_id: 
					case SGguild_id:
					case MBguild_id:
						done_already = 0;
						break;
					default:
						quit("No such species_id (%d) defined - how did it get here in the attribute calculation?\n", k);
						break;
					}

					if(done_already)
						continue;

					/* Collect data for discard groups */
					for(nf=0; nf<bm->K_num_fishedpsp; nf++){
						/* Determine correct id */
						fishery_id = bm->Fisheries_Indices[k][nf];
						if(fishery_id == No_such_fishery_id){
							/* Run out of valid fisheries for this group so skip
							to the next group */
							break;
						} else {		
							/* Asign values */
							fishery[feffort_id][nf][k][b] += bm->CumEffort[fishery_id][b];
							fishery[fdiscards_id][nf][k][b] += bm->CumDiscards[k][nf][b];
						}
					}
				}
			}
		}

		/* Aggregate by zone */
		for(b=0; b<bm->nbox; b++){
			if( bm->boxes[b].type != BOUNDARY ) {
				z = bm->boxes[b].zone - 1;
				/* Aggregate by zone */
				/* Invertebrates - replace with invstockinfo */
				for(k=0; k<bm->K_num_invfished; k++){
					sp_id = CEPguild_id + k;
					for(nf=0; nf<bm->K_num_fishedpsp; nf++){
						fishery_id = bm->Fisheries_Indices[sp_id][nf];
						if(fishery_id == No_such_fishery_id){
							/* No more valid fisheries for this group so skip to the next group */
							break;
						} else {
							invstockinfo[fcatch_id][k][z] += fishery[fcatch_id][nf][sp_id][b];
							invstockinfo[feffort_id][k][z] += fishery[feffort_id][nf][sp_id][b];
							invstockinfo[fdiscards_id][k][z] += fishery[fdiscards_id][nf][sp_id][b];
						}
					}
				}
				/* Vertebrates */
				for(k=0; k<bm->K_num_vert_sp; k++){
					for(nf=0; nf<bm->K_num_fishedpsp; nf++){
						fishery_id = bm->Fisheries_Indices[k][nf];
						if(fishery_id == No_such_fishery_id){
							/* No more valid fisheries for this group so skip to the next group */
							break;
						} else {
							stockinfo[stotcatch_id][k][z] += fishery[fcatch_id][nf][k][b];
							stockinfo[stoteffort_id][k][z] += fishery[feffort_id][nf][k][b];
							stockinfo[sdiscards_id][k][z] += fishery[fdiscards_id][nf][k][b];
						}
					}
				}
			}
		}
	}
	
	/* Size based data */
	if( verbose )
		fprintf(stderr,"Fisheries sizes\n");

	/* Initialise the bins */
	if(bm->annual_sample == numsteps){
		for(i=0; i<bm->K_num_size; i++){
			for(b=0; b<bm->nfzones; b++){
				for(k=0; k<bm->K_num_vert_sp; k++){
					for(j=0; j<5; j++){
						sizebins[j][k][b][i][1] = 0.0;
					}
				}
			}
		}
	}

	for(bb=0; bb<bm->nsbox; bb++){
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;
		
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			if((bm->SP_prms[sp][isbird_id] < 1) && (bm->SP_prms[sp][ismammal_id] < 1)){
				indx = sp;
				fishery_id = bm->Fisheries_Indices[sp][primary_fishery_id];
				for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
					wgt = biolVERTinfo[bstruct_id][sp][chrt][b] + biolVERTinfo[bres_id][sp][chrt][b];
					lngth = GetLength(wgt,indx);
 					raw = biolVERTinfo[bcatchnums_id][sp][chrt][b];
					nraw = (int)(ceil(raw));
					SortLengthWeight(1,1,sizecatchnums_id,z,indx,fishery_id,lngth,nraw,wgt,cmaxsize,&ltc);

					raw = biolVERTinfo[bdiscards_id][sp][chrt][b] / (wgt + TINY);
					nraw = (int)(ceil(raw));
					SortLengthWeight(1,1,sizediscardnums_id,z,indx,fishery_id,lngth,nraw,wgt,cmaxsize,&ltc);
				}
			}
		}
	}

	/* Scaling size structure per zone so it sums to one */
	if(bm->annual_sample == numsteps){
		for(z=0; z<bm->nfzones; z++){
			for(i=0; i<bm->K_num_size; i++){
				for(b=0; b<bm->K_num_vert_sp; b++){
					if((bm->SP_prms[b][isbird_id] < 1) && (bm->SP_prms[b][ismammal_id] < 1)){
						for(j=2; j<4; j++){
							totnums[j][b][z] += sizebins[j][b][z][i][1];
						}
					}
				}
			}
			for(sp=0; sp<bm->K_num_vert_sp; sp++){
				if(bm->SP_prms[sp][isbird_id] < 1){
					for(i=0; i<bm->K_num_size; i++){
						if(bm->SP_prms[sp][ismammal_id] < 1){
							/* Store fish info */
							/* In case never get a fisheries independent estimate for this use caught and
							discarded fish to give an average weight of individual in that size bin,
							this value will be replaced by a fisheries independent one if it is collected */
							individVERTinfo[iweight_id][i][sp][z] = sizebins[sizeweight_id][sp][z][i][1]
								/ (sizebins[sizecatchnums_id][sp][z][i][1] + sizebins[sizediscardnums_id][sp][z][i][1] + TINY);
							
							/* Size distribution of catch */
							individVERTinfo[icatchnums_id][i][sp][z] = sizebins[sizecatchnums_id][sp][z][i][1]
								/ (totnums[totcatchnums_id][sp][z] + TINY);
							
							/* Size distribution of discards */
							individVERTinfo[idiscards_id][i][sp][z] = sizebins[sizediscardnums_id][sp][z][i][1]
								/ (totnums[totdiscardnums_id][sp][z] + TINY);
						} else {
							/* Store mammal mammal info */
							/* Total number of mammals caught */
							stockinfo[scatchnums_id][sp][z] += stockinfo[stotcatch_id][sp][z]
								* individVERTinfo[icatchnums_id][i][sp][z] / (individVERTinfo[iweight_id][i][sp][z] + TINY);

							/* Total number of mammals in discards */
							stockinfo[sdiscardnums_id][sp][z] += stockinfo[sdiscards_id][sp][z]
								* individVERTinfo[idiscards_id][i][sp][z] / (individVERTinfo[iweight_id][i][sp][z] + TINY);
						}
					}				
				} else {			
					for(i=0; i<3; i++){
						/* Total number of seabirds caught */
						stockinfo[scatchnums_id][sp][z] += stockinfo[stotcatch_id][sp][z]
							* individVERTinfo[icatchnums_id][i][sp][z] / (individVERTinfo[iweight_id][i][sp][z] + TINY);
					
						/* Total number of seabirds in discards */
						stockinfo[sdiscardnums_id][sp][z] += stockinfo[sdiscards_id][sp][z]
							* individVERTinfo[idiscards_id][i][sp][z] / (individVERTinfo[iweight_id][i][sp][z] + TINY);
					}
				}
			}
		}
	}

	return;

}

void FishAttributes(MSEBoxModel *bm)
/* Fisheries independent sampling and also estimates of biomass etc based on catch */
{
	int chrt, z, b, bb, i ,j, k, indx, nraw, naa, sp, ltc, 
		nsubages, cage, ninsubage, matage, fishery_id;
	double lngth, bioms, raw, wgt, sum, step1, eaten, min,
		raw1, raw2, contrib1, contrib2, vol;

	int cmaxage = bm->maxage - 1;
	int cmaxsize = bm->K_num_size - 1;

	if( verbose )
		fprintf(stderr,"Fish attributes\n");

	/* Initialise the bins */
	if(bm->annual_sample == numsteps){
		for(i=0; i<bm->K_num_size; i++)
			for(b=0; b<bm->nfzones; b++)
				for(k=0; k<bm->K_num_vert_sp; k++)
					if((bm->SP_prms[k][isbird_id] < 1) && (bm->SP_prms[k][ismammal_id] < 1)){
						for(j=0; j<5; j++)
							sizebins[j][k][b][i][0] = 0.0;
					}

		for(k=0; k<bm->K_num_vert_sp; k++)
			if((bm->SP_prms[k][isbird_id] < 1) && (bm->SP_prms[k][ismammal_id] < 1)){
				for(b=0; b<bm->nfzones; b++)
					for(j=0; j<bm->maxage; j++)
						for(i=0; i<bm->K_num_size; i++)
							agebins[k][b][j][i] = 0.0;
			}

		for(j=0; j<bm->nfzones; j++)
			for(b=0; b<bm->K_num_vert_sp; b++)
				if((bm->SP_prms[b][isbird_id] < 1) && (bm->SP_prms[b][ismammal_id] < 1)){
					biom[b][j] = 0.0;
				}

		for(i=0; i<bm->K_num_vert_sp; i++)
			if((bm->SP_prms[i][isbird_id] < 1) && (bm->SP_prms[i][ismammal_id] < 1)){
				for(z=0; z<bm->nfzones; z++)
					for(j=0; j<bm->K_num_size; j++)
						nsq[i][z][j] = 0;
			}
	}

	for(bb=0; bb<bm->nsbox; bb++){
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;
		vol = phys[vol_id][b];
		
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			if((bm->SP_prms[sp][isbird_id] < 1) && (bm->SP_prms[sp][ismammal_id] < 1)){
				indx = sp;
				fishery_id = bm->Fisheries_Indices[sp][primary_fishery_id];
				for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
					wgt = biolVERTinfo[bstruct_id][sp][chrt][b] + biolVERTinfo[bres_id][sp][chrt][b];
					lngth = GetLength(wgt,indx);
					raw = biolVERTinfo[bstocknums_id][sp][chrt][b];
					bioms = raw * wgt;
					biom[indx][z] += bioms;
					nraw = (int)(floor(raw));
					SortLengthWeight(0,1,sizestocknums_id,z,indx,fishery_id,lngth,nraw,wgt,cmaxsize,&ltc);
					nsubages = (int)(ceil(bm->SP_prms[sp][AgeClassSize_id] + 0.5));
					for(naa=0; naa<nsubages; naa++){
						/* Assume animal uniformly distributed in age class - may not be right! */
						cage = (int)(floor((chrt + drandom(0, 1)) * bm->SP_prms[sp][AgeClassSize_id] + 0.5));
						ninsubage = nraw/nsubages;
						LengthAgeKey(z,indx,cmaxsize,lngth,cage,cmaxage,ninsubage);
					}
					/* Get estimate of catchability */
					SortLengthWeight(0,2,sizeselectnums_id,z,indx,fishery_id,lngth,nraw,wgt,cmaxsize,&ltc);

					if(bm->annual_sample == numsteps){
						/* Production */
						raw = biolVERTinfo[bprod_id][sp][chrt][b];
						stockinfo[sprod_id][indx][z] += raw * samplearea[bb] 
							* ceil(biolVERTinfo[bstocknums_id][sp][chrt][b]) / (vol + TINY);

						/* Consumption */
						raw = biolVERTinfo[beat_id][sp][chrt][b];
						stockinfo[seat_id][indx][z] += raw * samplearea[bb];
					}
				}
			}
		}
	}

	/* Scaling size structure per zone so it sums to one */
	if(bm->annual_sample == numsteps){
		for(z=0; z<bm->nfzones; z++){
			for(i=0; i<bm->K_num_size; i++){
				for(b=0; b<bm->K_num_vert_sp; b++){
					if((bm->SP_prms[b][isbird_id] < 1) && (bm->SP_prms[b][ismammal_id] < 1)){
						totnums[totstocknums_id][b][z] += sizebins[sizestocknums_id][b][z][i][0];
					}					
				}
			}

			for(sp=0; sp<bm->K_num_vert_sp; sp++){
				if((bm->SP_prms[sp][isbird_id] < 1) && (bm->SP_prms[sp][ismammal_id] < 1)){
					totnums[totstocknums_id][sp][z] = 0.0;

					/* Stock biomass */
					stockinfo[sbiomass_id][sp][z] = biom[sp][z] / 2;
						
					for(i=0; i<bm->K_num_size; i++){
						/* Catchability */
						individVERTinfo[iq_id][i][sp][z] = sizebins[sizeselectnums_id][sp][z][i][0]
							/ (nsq[sp][z][i] + TINY);
						
						/* Size distribution of stock */
						individVERTinfo[istocknums_id][i][sp][z] = sizebins[sizestocknums_id][sp][z][i][0]
							/ (totnums[totstocknums_id][sp][z] + TINY);
						
						/* Average weight of individual in that size bin */
						step1 = sizebins[sizeweight_id][sp][z][i][0] / (sizebins[sizestocknums_id][sp][z][i][0] + TINY);
						if( step1 > 0 )
							individVERTinfo[iweight_id][i][sp][z] = step1;
						
						/* Numbers in the catch */
						stockinfo[scatchnums_id][sp][z] += stockinfo[stotcatch_id][sp][z]
							* individVERTinfo[icatchnums_id][sp][i][z] / (individVERTinfo[iweight_id][i][sp][z] + TINY);

						/* Numbers in the discards */
						stockinfo[sdiscardnums_id][sp][z] += stockinfo[sdiscards_id][sp][z]
							* individVERTinfo[idiscards_id][i][sp][z] / (individVERTinfo[iweight_id][i][sp][z] + TINY);
						
						/* Age-length keys */
						sum = 0.0;
						for(j=0; j<bm->maxage; j++){
							agelengthkey[i][j][sp][z] = agebins[sp][z][j][i];
							/* Normalise so each length bin adds up to one across the ages */
							sum += agelengthkey[i][j][sp][z];
						}
						for(j=0; j<bm->maxage; j++)
							agelengthkey[i][j][sp][z] /= (sum + TINY);

						/* Total numbers */
						totnums[totstocknums_id][sp][z] += individVERTinfo[istocknums_id][i][sp][z];
					}

					/* Rescale size distribution so it sums to one */
					for(i=0; i<bm->K_num_size; i++){
						individVERTinfo[istocknums_id][i][sp][z] = individVERTinfo[istocknums_id][i][sp][z] 
							/ (totnums[totstocknums_id][sp][z] + TINY);

						/* Do stuff that was dependent on rescaled size distribution */
						/* Biomass per size bin - corrected for selectivity */
						individVERTinfo[ibiomass_id][i][sp][z] = stockinfo[sbiomass_id][sp][z]
							* individVERTinfo[iweight_id][i][sp][z];

						/* Numbers in the stock */
						stockinfo[sstocknums_id][sp][z] += stockinfo[sbiomass_id][sp][z]
							* individVERTinfo[istocknums_id][i][sp][z] / (individVERTinfo[iweight_id][i][sp][z] + TINY);
					}
				}
			}
		}

		/* Calculate minimum consumption and population make-up for vertebbrates */
		for(z=0; z<bm->nfzones; z++){
			min = MAXDOUBLE;

			for(sp=0; sp<bm->K_num_vert_sp; sp++){
				if(bm->SP_prms[sp][isbird_id] < 1 ){

					/* Initialise */
					raw1 = 0.0;
					raw2 = 0.0;

					/* Get data */
					/* Note: Using year classes so use agemat * age classsize */
					matage = (int)(bm->SP_prms[sp][age_mat_id] * bm->SP_prms[sp][AgeClassSize_id]); 
					if(matage > bm->maxage)
						matage = bm->maxage;
					for(chrt=0; chrt<matage; chrt++)
						for(i=0; i<bm->K_num_size; i++){
							contrib1 = individVERTinfo[istocknums_id][i][sp][z]
								* agelengthkey[i][chrt][sp][z];
							raw1 += contrib1;
							contrib2 = individVERTinfo[icatchnums_id][i][sp][z]
								* agelengthkey[i][chrt][sp][z];
							raw2 += contrib2;
						}
					/* Percentage of the stock that are juveniles */
					pop_fraction[0][sp][z] = max(0, raw1);
					/* Percentage of the catch that are juveniles */
					pop_fraction[1][sp][z] = max(0, raw2);
					/* Minimum consumption - test juveniles then adult population components */
					eaten = stockinfo[seat_id][sp][z] * raw1;
					if((eaten > 0.0) && (eaten < min))
						min = eaten;
					raw = 1 - pop_fraction[0][sp][z];
					eaten = stockinfo[seat_id][sp][z] * raw;
					if((eaten > 0.0) && (eaten < min))
						min = eaten;
				} else {
					/* Birds */
					if((stockinfo[seat_id][sp][z] > 0.0) && (stockinfo[seat_id][sp][z] < min))
						min = stockinfo[seat_id][sp][z];
				}
			}
			/* Store result for the zone */
			if(min < mineat[z])
				mineat[z] = min;
		}
	}
	return;
}

void RealStomachs(MSEBoxModel *bm, FILE *ofp)
/* This routine calculates the diet matrices */
{
	int bb, b, pred, j, z;
	double d, sumin, sumoff, sumtot;
	
	if( verbose )
		fprintf(stderr,"Calculating true diet matrix\n");

	/* Intialise diets */
	for(pred=0; pred<bm->K_num_tot_assess; pred++)
		for(j=0; j<bm->K_num_tot_assess; j++){
			intruediet[pred][j] = 0.0;
			offtruediet[pred][j] = 0.0;
			tottruediet[pred][j] = 0.0;
		}

	for(bb=0; bb<bm->nsbox; bb++){
		b = bm->nsboxes[bb];
		d = phys[wc_depth_id][b];
		z = bm->boxes[b].zone - 1; 

		SetupAvailfood(bm,b,ofp);
		
		if(d < bm->cdz){
			/* Inshore diets */
			for(pred=0; pred<bm->K_num_tot_assess; pred++){
				/* Enter data into diet matrix */
				for(j=0; j<bm->K_num_tot_assess; j++)
					intruediet[pred][j] += availfood[pred][j];
			}
		} else {
			/* Offshore diets */
			for(pred=0; pred<bm->K_num_tot_assess; pred++){
				/* Enter data into diet matrix */
				for(j=0; j<bm->K_num_tot_assess; j++)
					offtruediet[pred][j] += availfood[pred][j];
			}
		}
	}

	/* Overall diet composition */
	for(pred=0; pred<bm->K_num_tot_assess; pred++){
		for(j=0; j<bm->K_num_tot_assess; j++)
			tottruediet[pred][j] += offtruediet[pred][j] * bm->offshorearea + intruediet[pred][j] * bm->inshorearea;
	}

	/* Normalise diet composition */
	for(pred=0; pred<bm->K_num_tot_assess; pred++){
		sumin = 0.0;
		sumoff = 0.0;
		sumtot = 0.0;
		for(j=0; j<bm->K_num_tot_assess; j++){
			sumin += intruediet[pred][j];
			sumoff += offtruediet[pred][j];
			sumtot += tottruediet[pred][j];
		}
		for(j=0; j<bm->K_num_tot_assess; j++){
			intruediet[pred][j] /= (sumin + TINY);
			offtruediet[pred][j] /= (sumoff + TINY);
			tottruediet[pred][j] /= (sumtot + TINY);
			intruediet[pred][j] *= CON[pred];
			offtruediet[pred][j] *= CON[pred];
			tottruediet[pred][j] *= CON[pred];
		}
	}
	
	CalculateTrophicLevels(bm, trueTL, intruediet, offtruediet, tottruediet);

	return;

}

void TrueValues(MSEBoxModel *bm, FILE *ofp)
/* This calculates true values of some indices based
on real values not samples*/
{

	int z;

	if( verbose )
		fprintf(stderr,"Calculating true indices\n");

	/* Initialise globals and bm->nfzones entries for index arrays */
	InitGlobalsAndArrays(bm);

	/* Calculate Indices */	
	for(z=0; z<bm->nfzones+1; z++){
		CalcNetworkInfo(bm,z);
		CalcSOI(bm,z,ofp);

		/* If this is the overall model area case then finish here */
		if(z == bm->nfzones)
			break;

		CalcSizeSpectra(bm,z);
		CalcCV(bm,z);
	}

	CalcDiv(bm,ofp);

	/* Calculate Diet based Indices */	
	CalcAvgtl(bm,trueTL);
	CalcTrophicSpectra(bm,trueTL);

	return;
}

void TrueDietIndices(MSEBoxModel *bm)
/* This calculates the diet based indices being trialled
*/
{
	if( verbose )
		fprintf(stderr,"Calculating true omnivory\n");

	/* Calculate Indices */	
	CalcOI(bm,trueTL,intruediet,offtruediet,tottruediet);

	return;

}

void WriteAttributes(MSEBoxModel *bm, int ij)
/* This writes out all the attribute output
*/
{
	static FILE *stnumsfp = NULL;
	static FILE *stepfp = NULL;
	static FILE *stszfp = NULL;
	static FILE *stffp = NULL;
	static FILE *ifp = NULL;
	//static FILE *afp = NULL;
	static FILE *bfp = NULL;
	static FILE *cfp = NULL;
	static FILE *pfp = NULL;
	static FILE *efp = NULL;
	static FILE *bbfp = NULL;
	static FILE *bafp = NULL;
	static FILE *dfp = NULL;
	static FILE *atlfp = NULL;
	static FILE *tlsfp = NULL;
	static FILE *rtfp = NULL;
	static FILE *TL2fp = NULL;
	static FILE *sofp = NULL;
	static FILE *phfp = NULL;
	static FILE *popfp = NULL;
	static FILE *tppfp = NULL;
	static FILE *netfp = NULL;
	
	if( verbose )
		fprintf(stderr,"Writing attribute output\n");    
	
	/* Initialise files if necessary */
    if( !stnumsfp )
		stnumsfp = initStNumsFile(bm);
	if( !stepfp )
		stepfp = initStEPFile(bm);
	if( !stszfp )
		stszfp = initStSzFile(bm);
	if( !stffp )
		stffp = initStFFile(bm);
	if( !ifp )
		ifp = initIFile(bm);
	//if( !afp )
	//	afp = initAFile(bm);
	if( !phfp )
		phfp = initPhFile(bm);
	if( !bfp )
		bfp = initBFile(bm);
	if( !cfp )
		cfp = initCFile(bm);
	if( !pfp )
		pfp = initPFile(bm);
	if( !efp )
		efp = initEFile(bm);
	if( !bbfp )
		bbfp = initBbFile(bm);
	if( !bafp )
		bafp = initBaFile(bm);
	if( !dfp )
		dfp = initDFile(bm);
	if( !atlfp )
		atlfp = initAtlFile(bm);
	if( !tlsfp )
		tlsfp = initTLSFile(bm);
	if( !rtfp )
		rtfp = initRtFile(bm);
	if( !TL2fp )
		TL2fp = initTFile(bm);
	if( !sofp )
		sofp = initSoFile(bm);
	if( !popfp )
		popfp = initPopFile(bm);
	if( !netfp )
		netfp = initNetFile(bm);

	/* Write files */
	writeStockNums(stnumsfp,bm,ij);
	writeStockEP(stepfp,bm,ij);
	writeStockSize(stszfp,bm,ij);
	writeStockF(stffp,bm,ij);
	writeIndivids(ifp,bm,ij);
	writePhyss(phfp,bm,ij);
	writeBioms(bfp,bm,ij);
	writeCatchs(cfp,bm,ij);
	writeProds(pfp,bm,ij);
	writeEats(efp,bm,ij);
	writeBinbioms(bbfp,bm,ij);
	writeBinabunds(bafp,bm,ij);
	writeDivs(dfp,bm,ij);
	writeAvgtls(atlfp,bm,ij);
	writeTrophSpec(tlsfp,bm,ij);
	writeTLs(TL2fp,bm,ij,trueTL);
	writeSois(sofp,bm,ij);
	writePopFracts(popfp,bm,ij);
	writeNetwkInfos(netfp,bm,ij);

	return;
}

void WriteTrueDietOut(MSEBoxModel *bm, int ij)
/* This writes out all the attribute output
*/
{
	static FILE *indfp = NULL;
	static FILE *offdfp = NULL;
	static FILE *oofp = NULL;

	if( verbose )
		fprintf(stderr,"Writing attribute diet output\n");    
	
	/* Initialise files if necessary */
	if( !indfp )
		indfp = initinDFile(bm);
	if( !offdfp )
		offdfp = initoffDFile(bm);
	if( !oofp )
		oofp = initOFile(bm);

	/* Write files */
	writeinDiets(indfp,bm,ij,intruediet);
	writeoffDiets(offdfp,bm,ij,offtruediet);
	writeOis(oofp,bm,ij);

	return;
}

/******************* Files ***********************/
FILE * initStNumsFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
    FILE *fid;
    char *fname = "stocknumattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initStNumsFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone ");
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Biom ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_NumStock ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_NumCatch ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Discards ",bm->spNAME[i]);
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

FILE * initStEPFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
    FILE *fid;
    char *fname = "stockprodattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initStEPFile: Can't open %s\n",fname);
    
    /* Column definitions */
	fprintf(fid,"#Run Time Zone ");
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Prod ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Eat ",bm->spNAME[i]);
	}
	fprintf(fid,"#\n");
	
    /* Return file pointer */
    return(fid);
}

FILE * initStSzFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
    FILE *fid;
    char *fname = "stocksizeattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initStSzFile: Can't open %s\n",fname);
    
    /* Column definitions */
	fprintf(fid,"#Run Time Zone ");
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Sizemat ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Condn ",bm->spNAME[i]);
	}
	fprintf(fid,"#\n");
    
    /* Return file pointer */
    return(fid);
}

FILE * initStFFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
    FILE *fid;
    char *fname = "stockcatchattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initStFFile: Can't open %s\n",fname);
    
    /* Column definitions */
	fprintf(fid,"#Run Time Zone ");
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Catch ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Discards ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Effort ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_CPUE ",bm->spNAME[i]);
	}
	fprintf(fid,"#\n");
    
	/* Return file pointer */
    return(fid);
}

FILE *
initIFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
    FILE *fid;
    char *fname = "individattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initIFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone Species Bin Weight NumStock NumCatch Biom Discards q #\n");

    /* Return file pointer */
    return(fid);
}

FILE * initAFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
    FILE *fid;
    char *fname = "ageattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initAFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone Species Age Bin0 Bin1 Bin2 Bin3 Bin4 Bin5 Bin6 Bin7 Bin8 Bin9 Bin10 #\n");

    /* Return file pointer */
    return(fid);
}

FILE * initBFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
    FILE *fid;
    char *fname = "biomattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initBFile: Can't open %s\n",fname);
    
	/* Column definitions */
	fprintf(fid,"#Run Time Zone ");
	for(i=PLinv_id; i>DRsedinv_id; i++){
		fprintf(fid,"%s ",spInvName[i]);
	}
	fprintf(fid,"#\n");
    
	/* Return file pointer */
    return(fid);
}

FILE * initCFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i, sp;
    FILE *fid;
    char *fname = "catchattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initCFile: Can't open %s\n",fname);
    
    /* Column definitions */
	fprintf(fid,"#Run Time Zone ");
	for(i=CEPguild_id; i<MAguild_id; i++){
		sp = i-CEPguild_id;
		fprintf(fid,"Catch%s ",spNetName[sp]);
	}
	for(i=CEPguild_id; i<MAguild_id; i++){
		sp = i-CEPguild_id;
		fprintf(fid,"Eff%s ",spNetName[sp]);
	}
	for(i=CEPguild_id; i<MAguild_id; i++){
		sp = i-CEPguild_id;
		fprintf(fid,"Dis%s ",spNetName[sp]);
	}
	for(i=CEPguild_id; i<MAguild_id; i++){
		sp = i-CEPguild_id;
		fprintf(fid,"CPUE%s ",spNetName[sp]);
	}
	fprintf(fid,"#\n");
    
    /* Return file pointer */
    return(fid);
}

FILE * initPFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
    FILE *fid;
    char *fname = "prodattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initPFile: Can't open %s\n",fname);
    
    /* Column definitions */
	fprintf(fid,"#Run Time Zone ");
	for(i=PLinv_id; i<DLinv_id; i++){
		fprintf(fid,"%sp ",spInvName[i]);
	}
	fprintf(fid,"#\n");
    
    /* Return file pointer */
    return(fid);
}

FILE * initEFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
    FILE *fid;
    char *fname = "eatattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initEFile: Can't open %s\n",fname);
    
    /* Column definitions */
	fprintf(fid,"#Run Time Zone ");
	for(i=ZSinv_id; i<MAinv_id; i++){
		fprintf(fid,"%se ",spInvName[i]);
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

FILE * initinDFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
    FILE *fid;
    char *fname = "indietattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initinDFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Location ");
	for(i=PLinv_id; i>DRsedpred_id; i++){
		fprintf(fid,"%s ",spNetName[i]);
	}
    fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

FILE * initoffDFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
    FILE *fid;
    char *fname = "offdietattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initoffDFile: Can't open %s\n",fname);
    
   /* Column definitions */
    fprintf(fid,"#Run Time Location ");
	for(i=PLinv_id; i>DRsedpred_id; i++){
		fprintf(fid,"%s ",spNetName[i]);
	}
    fprintf(fid,"#\n");

     /* Return file pointer */
    return(fid);
}

FILE * initTFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
    FILE *fid;
    char *fname = "TLattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initTFile: Can't open %s\n",fname);
    
	/* Column definitions */
    fprintf(fid,"#Run Time Location ");
	for(i=PLinv_id; i>DRsedpred_id; i++){
		fprintf(fid,"%s ",spNetName[i]);
	}
    fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

FILE * initBbFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
    FILE *fid;
    char *fname = "biombinattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initBbFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone p0 p1 p2 p3 p4 p5 p6 p7 p8 p9 p10 p11 p12 p13 p14 p15 p16 p17 p18 p19 p20 p21 p22 p23 p24 p25 p26 p27 p28 p29 p30 p31 p32 p33 p34 s0 s1 s2 s3 #\n");

    /* Return file pointer */
    return(fid);
}

FILE * initBaFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
    FILE *fid;
    char *fname = "abundbinattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initBaFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone p0 p1 p2 p3 p4 p5 p6 p7 p8 p9 p10 p11 p12 p13 p14 p15 p16 p17 p18 p19 p20 p21 p22 p23 p24 p25 p26 p27 p28 p29 p30 p31 p32 p33 p34 #\n");

    /* Return file pointer */
    return(fid);
}

FILE * initDFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
    FILE *fid;
    char *fname = "divattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initDFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone GroupDiv FnDiv #\n");

    /* Return file pointer */
    return(fid);
}


FILE * initAtlFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
    FILE *fid;
    char *fname = "avgtlattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initAtlFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone avgtlcat avgtl avgtlcatstat avgtlstat avgtlcatvert avgtlcatvertstat avgtlvert avgtlvertstat #\n");

    /* Return file pointer */
    return(fid);
}

FILE * initTLSFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
    FILE *fid;
    char *fname = "trophspecattrib.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initTLSFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone StaticTL bin1 bin15 bin2 bin25 bin3 bin35 bin4 bin45 bin5 bin55 bin6 bin65 bin7 bin75 bin8 bin85 bin9 bin95 bin10 #\n");

    /* Return file pointer */
    return(fid);
}

FILE * initSoFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
    FILE *fid;
    char *fname = "soiattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initSoFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone soi #\n");

    /* Return file pointer */
    return(fid);
}

FILE * initOFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
    FILE *fid;
    char *fname = "oiattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initTLFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Location ");
	for(i=PLinv_id; i<DLpred_id; i++){
		fprintf(fid,"%s ",spNetName[i]);
	}
    fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

FILE * initRtFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
    FILE *fid;
    char *fname = "restimeattribs.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initRtFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone Resid_Time #\n");

    /* Return file pointer */
    return(fid);
}

FILE * initPhFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
    FILE *fid;
    char *fname = "physattrib.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initPhFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone Salt LightWc LightSed O2 DON DIN Chla nitrif denitrif #\n");

    /* Return file pointer */
    return(fid);
}

FILE * initPopFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
    FILE *fid;
    char *fname = "popfractattrib.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initPopFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone ");
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_stock ",bm->spNAME[i]);
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

FILE * initNetFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
    FILE *fid;
    char *fname = "netwkattrib.txt";

    /* Create file */
    if( (fid=fopen(fname,"w")) == NULL )
	quit("initNetFile: Can't open %s\n",fname);
    
    /* Column definitions */
    fprintf(fid,"#Run Time Zone totcons totprod totbiom totex totresp totpp totim #\n");

    /* Return file pointer */
    return(fid);
}

