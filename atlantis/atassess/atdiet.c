/**************************************************************************//**
\file
\brief Routines to calculate diet matrices

    File:           atdiet.c
    
    Created:        8/8/2004
    
    Author:         Beth Fulton
    
    Purpose:        Routines to calculate diet matrices

    Arguments:      bm    - Pointer to box model.

    Returns:        void
    
    Revisions:      8/8/2004 Created from southeast diet.c

					21/9/2004 Renamed FSL, FSO, FSF, FST and FSG to 
					generic names so apply to other models/generic case.
 					FSL -> FDC  (Ling -> Demersal_DC_Fish)
 					FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 					FSF -> FDB  (Flathead -> Demersal_B_Fish)
 					FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 					FSG -> SHB  (Gummy_Shark -> Shark_B)

					22/9/2004 Replaced numbers in switch statements with id
					guild numbers.

				    1/10/2004 Removed switch case for KLP_XX, KUP_XX (replaced with read
					from bm->SP_prms array and moved YY_sc parameters to core boxmodel
					(this shift was done so	assessment and ecology libraries can both
					access this parameters with duplication)

					7/10/2004 Added diet preference read-in for bioloigcal groups
					(PWN, BFF, BML, FBP, FDE, FDF, FVB, SHR, SSK, REP, SP, WDG)

					22/10/2004 Replaced K_num_tot with K_num_tot_assess

					17/11/2004 Replaced use of read in preferences with call to
					operating model feeding parameter arrays
                    
                    12/09/2008 Bec Gorton
                    Moved the species eat array data SPeat into the functional group array for 
                    each group.

*********************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"


void YearOfStomach(MSEBoxModel *bm, FILE *ofp)
/* This routine calculates the diet matrices */
{
	int bb = 0, b = 0, pred = 0, j = 0;
	double d = 0, sumin = 0, sumoff = 0, sumtot = 0;
	int K_num_stomaches_small = (int)(ceil(K_num_stomaches/100.0));
	
	if( verbose )
		fprintf(stderr,"Calculating diet matrix\n");

	/* Intialise diets */
	for(pred=0; pred<bm->K_num_tot_assess; pred++)
		for(j=0; j<bm->K_num_tot_assess; j++){
			inshorediet[pred][j] = 0.0;
			offshorediet[pred][j] = 0.0;
			totareadiet[pred][j] = 0.0;
		}

	for(bb=0; bb<bm->nsbox; bb++){
		b = bm->nsboxes[bb];
		d = phys[wc_depth_id][b];

		/* Intialise stomachs */
		for(pred=0; pred<bm->K_num_tot_assess; pred++)
			for(j=0; j<bm->K_num_tot_assess; j++)
				stomachs[pred][j] = 0;

		SetupAvailfood(bm,b,ofp);

		if(d < bm->cdz){
			/* Inshore diets */
			for(pred=0; pred<bm->K_num_tot_assess; pred++){
				if(CON[pred]) {
					for(j=0; j<bm->K_num_tot_assess; j++)
						fooditems[j] = availfood[pred][j];
					Multinomial(K_num_stomaches,fooditems,stomachs,bm->K_num_tot_assess,pred);
					for(j=0; j<bm->K_num_tot_assess; j++)
						fooditems[j] = altavailfood[pred][j];
					Multinomial(K_num_stomaches_small,fooditems,stomachs,bm->K_num_tot_assess,pred);
					/* Enter data into diet matrix */
					for(j=0; j<bm->K_num_tot_assess; j++)
						inshorediet[pred][j] += stomachs[pred][j];
				}
			}
		} else {
			/* Offshore diets */
			for(pred=0; pred<bm->K_num_tot_assess; pred++){
				if(CON[pred]) {
					for(j=0; j<bm->K_num_tot_assess; j++)
						fooditems[j] = availfood[pred][j];
					Multinomial(K_num_stomaches,fooditems,stomachs,bm->K_num_tot_assess,pred);
					for(j=0; j<bm->K_num_tot_assess; j++)
						fooditems[j] = altavailfood[pred][j];
					Multinomial(K_num_stomaches_small,fooditems,stomachs,bm->K_num_tot_assess,pred);

					/* Enter data into diet matrix */
					for(j=0; j<bm->K_num_tot_assess; j++)
						offshorediet[pred][j] += stomachs[pred][j];
				}
			}
		}


		/* Overall diet composition */
		for(pred=0; pred<bm->K_num_tot_assess; pred++){
			for(j=0; j<bm->K_num_tot_assess; j++)
				totareadiet[pred][j] += offshorediet[pred][j] * bm->offshorearea + inshorediet[pred][j] * bm->inshorearea;
		}
	}

	/* Normalise diet composition */
	for(pred=0; pred<bm->K_num_tot_assess; pred++){
		sumin = 0.0;
		sumoff = 0.0;
		sumtot = 0.0;
		for(j=0; j<bm->K_num_tot_assess; j++){
			sumin += inshorediet[pred][j];
			sumoff += offshorediet[pred][j];
			sumtot += totareadiet[pred][j];
		}
		for(j=0; j<bm->K_num_tot_assess; j++){
			inshorediet[pred][j] *= CON[pred] / (sumin + TINY);
			offshorediet[pred][j] *= CON[pred] / (sumoff + TINY);
			totareadiet[pred][j] *= CON[pred] / (sumtot + TINY);
		}
	}

	CalculateTrophicLevels(bm, TL, inshorediet, offshorediet, totareadiet, ofp);

	return;

}

void SetupAvailfood(MSEBoxModel *bm, int b, FILE *ofp)
/* This sets up matrices of available food 
availfood = probabiltity of encounter based on prey biomass in the ecosystem
altavailfood = probability of encountering rare prey is increased
*/
{
	int pred = 0, j = 0, chrt = 0, i = 0, k = 0, kk = 0, prey = 0, ix = 0, sp = 0;
	double sum = 0, contrib = 0, KLP_sp = 0, KUP_sp;

	double thisarea = bm->boxes[b].area;
	
	/* Initialise the food arrays */
	for(pred=0; pred<bm->K_num_tot_assess; pred++)
		for(j=0; j<bm->K_num_tot_assess; j++){
			availfood[pred][j] = 0.0;
			altavailfood[pred][j] = 0.0;
		}

	for(j=0; j<bm->K_num_eweinvert+bm->K_num_detritus-1; j++)
		food[j] = 0.0;

	for(j=0; j<bm->K_num_vert_sp*2; j++)
		contribvert[j] = 0.0;

	/* Setup food vector - invertebrate prey and detritus */
	for(i=0; i<PBinv_id; i++){
		food[i] = biolbiom[i][b];
	}
	for(i=BDpred_id; i<bm->K_num_eweinvert; i++){
		sp = SPpreyid[i];
		food[i] = biolbiom[sp][b];
	}
	for(i=DLpred_id; i<bm->K_num_tot_assess; i++){
		sp = SPpreyid[i];
		ix = i - DLpred_id + bm->K_num_eweinvert;
		food[ix] = biolbiom[sp][b];
	}

	/* Determine vertebrate biomass */
	for(i=0; i<bm->K_num_vert_sp; i++){
		for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
			/* Note: Working with operating model-type age classes so use agemat */
			if(chrt < bm->SP_prms[i][age_mat_id]) 
				k = 0;
			else
				k = 1;
			
			sp = i * 2 + k;

			contribvert[sp] += biolVERTinfo[bstocknums_id][i][chrt][b];

		}
	}

	/* Set up usual case where encounter matches relative biomass in the ecosystem */
	/* Those predator-prey interactions where gape size is ignored */
	for(pred=0; pred<bm->K_num_tot_assess; pred++){
		if(!CON[pred]){
			for(j=0; j<bm->K_num_tot_assess; j++)
				availfood[pred][j] = 0.0;
		} else {
			/* Invertebrates as prey */
			for(j=0; j<bm->K_num_eweinvert; j++){
				availfood[pred][j] = food[j] * dietpref[pred][j];
			}

			/* Detritus in the diet */
			for(j=DLpred_id; j<bm->K_num_tot_assess; j++){
				i = j - DLpred_id + bm->K_num_eweinvert;
				availfood[pred][j] = food[i] * dietpref[pred][j];
			}
		}
	}

	/* Those predator-prey interactions where gape size is taken into account 
	- vertebrates as prey */ 	
	for(j=0; j<bm->K_num_vert_sp; j++){
		for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
			/* Note: Working with operating model-type age classes so use agemat */
			if(chrt < bm->SP_prms[j][age_mat_id])
				k = 0;
			else
				k = 1;
			
			prey = j * 2 + k + bm->K_num_eweinvert;

			/* Gelatinous zooplankton (biomass m-2) */			
			if(biolVERTinfo[bstruct_id][j][chrt][b] >= FunctGroupArray[ZGguild_id].invertProps->sn * bm->SP_prms[ZGguild_id][KLP_id]){
				if(biolVERTinfo[bstruct_id][j][chrt][b] <= FunctGroupArray[ZGguild_id].invertProps->sn * bm->SP_prms[ZGguild_id][KUP_id]){
					availfood[ZGpred_id][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] 
						+ biolVERTinfo[bres_id][j][chrt][b])
						* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[ZGpred_id][prey] / (thisarea + TINY);
				}
			}

			/* Cephalopod food (biomass m-2) */
			if(biolVERTinfo[bstruct_id][j][chrt][b] >= FunctGroupArray[CEPguild_id].invertProps->sn * bm->SP_prms[CEPguild_id][KLP_id]){
				if(biolVERTinfo[bstruct_id][j][chrt][b] <= FunctGroupArray[CEPguild_id].invertProps->sn * bm->SP_prms[CEPguild_id][KUP_id]){
					availfood[CEPpred_id][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] 
						+ biolVERTinfo[bres_id][j][chrt][b])
						* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[CEPpred_id][prey] / (thisarea + TINY);
				}
			}

			/* Prawn food (biomass m-2) */
			if(biolVERTinfo[bstruct_id][j][chrt][b] >= FunctGroupArray[PWNguild_id].invertProps->sn * bm->SP_prms[PWNguild_id][KLP_id]){
				if(biolVERTinfo[bstruct_id][j][chrt][b] <= FunctGroupArray[PWNguild_id].invertProps->sn * bm->SP_prms[PWNguild_id][KUP_id]){
					availfood[PWNpred_id][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] 
						+ biolVERTinfo[bres_id][j][chrt][b])
						* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[PWNpred_id][prey] / (thisarea + TINY);
				}
			}

			/* Macrozoobenthos food (biomass m-2) */
			if(biolVERTinfo[bstruct_id][j][chrt][b] >= FunctGroupArray[BMSguild_id].invertProps->sn * bm->SP_prms[BMSguild_id][KLP_id]){
				if(biolVERTinfo[bstruct_id][j][chrt][b] <= FunctGroupArray[BMSguild_id].invertProps->sn * bm->SP_prms[BMSguild_id][KUP_id]){
					availfood[BMSpred_id][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] 
						+ biolVERTinfo[bres_id][j][chrt][b])
						* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[BMSpred_id][prey] / (thisarea + TINY);
				}
			}
			if(biolVERTinfo[bstruct_id][j][chrt][b] >= FunctGroupArray[BMDguild_id].invertProps->sn * bm->SP_prms[BMDguild_id][KLP_id]){
				if(biolVERTinfo[bstruct_id][j][chrt][b] <= FunctGroupArray[BMDguild_id].invertProps->sn * bm->SP_prms[BMDguild_id][KUP_id]){
					availfood[BMDpred_id][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] 
						+ biolVERTinfo[bres_id][j][chrt][b])
						* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[BMDpred_id][prey] / (thisarea + TINY);
				}
			}

			/* Megabenthos food (biomass m-2) */
			if(biolVERTinfo[bstruct_id][j][chrt][b] >= FunctGroupArray[BMLguild_id].invertProps->sn * bm->SP_prms[BMLguild_id][KLP_id]){
				if(biolVERTinfo[bstruct_id][j][chrt][b] <= FunctGroupArray[BMLguild_id].invertProps->sn * bm->SP_prms[BMLguild_id][KUP_id]){
					availfood[BMLpred_id][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] 
						+ biolVERTinfo[bres_id][j][chrt][b])
						* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[BMLpred_id][prey] / (thisarea + TINY);
				}
			}

			/* Vertebrate food - skip planktivores and start with first piscivores */
			for(ix = 0; ix<bm->K_num_vert_sp; ix++){
				if(bm->SP_prms[ix][flagplankfish_id] < 1){

					/* Set the gap limitations to the default and re-set 
					   where necessary using the swtich statement */
					KLP_sp = bm->SP_prms[ix][KLP_id];
					KUP_sp = bm->SP_prms[ix][KUP_id];

					for(i=0; i<bm->K_num_cohorts; i++){
						/* Note: Working with operating model-type age classes so use agemat */
						if(i < bm->SP_prms[ix][age_mat_id])
							kk = 0;
						else
							kk = 1;

						pred = bm->K_num_eweinvert + ix * 2 + kk;
						sp = ix * 2 + kk;

						contrib = biolVERTinfo[bstocknums_id][ix][i][b] / (contribvert[sp] + TINY); 
						
						/* Determine biomass (m-2) of available food */
						if(biolVERTinfo[bstruct_id][j][chrt][b] >= biolVERTinfo[bstruct_id][ix][i][b] * KLP_sp){
							if(biolVERTinfo[bstruct_id][j][chrt][b] <= biolVERTinfo[bstruct_id][ix][i][b] * KUP_sp){
								availfood[pred][prey] += (biolVERTinfo[bstruct_id][j][chrt][b] 
									+ biolVERTinfo[bres_id][j][chrt][b])
									* biolVERTinfo[bstocknums_id][j][chrt][b] * dietpref[pred][prey] * contrib / (thisarea + TINY);
							}
						}			
					}
				}
			}
		}
	}
	
	/* Normalise the array so each column sums to one */
	for(pred=0; pred<bm->K_num_tot_assess; pred++){
		sum = 0.0;
		for(j=0; j<bm->K_num_tot_assess; j++){
			sum += availfood[pred][j];
		}
		for(j=0; j<bm->K_num_tot_assess; j++){
			availfood[pred][j] *= CON[pred] / (sum + TINY);
		}
	}

	/* Set up case where rare dietary components are encountered more often */
	for(pred=0; pred<bm->K_num_tot_assess; pred++)
		for(j=0; j<bm->K_num_tot_assess; j++)
			if((availfood[pred][j] < 0.01) && (availfood[pred][j] > 0.0))
				altavailfood[pred][j] = 0.1;
			else
				altavailfood[pred][j] = availfood[pred][j];
	for(pred=0; pred<bm->K_num_tot_assess; pred++){
		sum = 0.0;
		for(j=0; j<bm->K_num_tot_assess; j++)
			sum += altavailfood[pred][j];
		for(j=0; j<bm->K_num_tot_assess; j++){
			altavailfood[pred][j] /= (sum + TINY);
			altavailfood[pred][j] *= CON[pred];
		}
	}

	if(verbose > 1){
		for(pred=0; pred<bm->K_num_tot_assess; pred++){
			for(j=0; j<bm->K_num_tot_assess; j++){
				fprintf(ofp,"availfood[%s][%s]: %e, altavailfood[%d][%d]: %e\n",
					spNetName[pred], spNetName[j], availfood[pred][j], pred, j, altavailfood[pred][j]);
			}
		}
	}

	return;

}

void Multinomial(int n, double *p, int **count, int m, int pred)
/* generating a sample from a multinomial */
{

	int i = 0, bin = 0;
	double u = 0, lower = 0, upper = 0;

	/* Generate n uniform variates in the interval [0,1] */
	for(i=0; i<n; i++) {

		u = drandom(0.0, 1.0);

		lower =0.0;
		upper = 0.0;

		for(bin=0; bin<m; bin++){

			/* Locate subinterval, of length p[bin], that contains the variate
			and increment the number in that bin */
			lower = upper;
			upper += p[bin];
			if((lower <= u) && (u < upper)){
				count[pred][bin]++;
				break;
			}
		}
	}

	return;
}

void CalculateTrophicLevels(MSEBoxModel *bm, double **tl, double **indiet, double **offdiet, 
							double **totdiet, FILE *ofp)
/* Routine to calculate trophic levels for the various groups 
calculated as TLi = 1+sum_over_j(DCij .* TLj)
Note TLplant = 1, TLdetrit = 1

Assumes coefftmat[pred][prey] and diet[pred][prey]
*/
{
	int i = 0, j = 0;
	double ans = 0;

	if( verbose )
		fprintf(stderr,"Calculating trophic levels\n");

	/* Inshore */
    for(i=0; i<bm->K_num_tot_assess; i++){
		rhsmat[i] = 1.0;
		for(j=0; j<bm->K_num_tot_assess; j++)
			coefftmat[i][j] = 0.0;
	}
	for(i=0; i<bm->K_num_live; i++){
		for(j=0; j<bm->K_num_tot_assess; j++)
			coefftmat[i][j] = -indiet[i][j];
		coefftmat[i][i] = 1.0 - indiet[i][i];
	}

	for(i=bm->K_num_live; i<bm->K_num_tot_assess; i++){
		for(j=0; j<bm->K_num_tot_assess; j++)
			coefftmat[i][j] = 0.0;
		coefftmat[i][i] = 1.0;
	}

	Ludecomp(coefftmat,bm->K_num_tot_assess,permpivot,&ans);
	Lubacksub(coefftmat,bm->K_num_tot_assess,permpivot,rhsmat);
	
	for(i=0; i<bm->K_num_tot_assess; i++)
		tl[0][i] = rhsmat[i];

	/* Offshore */
    for(i=0; i<bm->K_num_tot_assess; i++){
		rhsmat[i] = 1.0;
		for(j=0; j<bm->K_num_tot_assess; j++)
			coefftmat[i][j] = 0.0;
	}
	for(i=0; i<bm->K_num_live; i++){
		for(j=0; j<bm->K_num_tot_assess; j++)
			coefftmat[i][j] = -offdiet[i][j];
		coefftmat[i][i] = 1.0 - offdiet[i][i];
	}

	for(i=bm->K_num_live; i<bm->K_num_tot_assess; i++){
		for(j=0; j<bm->K_num_tot_assess; j++)
			coefftmat[i][j] = 0.0;
		coefftmat[i][i] = 1.0;
	}

	Ludecomp(coefftmat,bm->K_num_tot_assess,permpivot,&ans);
	Lubacksub(coefftmat,bm->K_num_tot_assess,permpivot,rhsmat);
	
	for(i=0; i<bm->K_num_tot_assess; i++)
		tl[1][i] = rhsmat[i];

	/* Total area */
    for(i=0; i<bm->K_num_tot_assess; i++){
		rhsmat[i] = 1.0;
		for(j=0; j<bm->K_num_tot_assess; j++)
			coefftmat[i][j] = 0.0;
	}
	for(i=0; i<bm->K_num_live; i++){
		for(j=0; j<bm->K_num_tot_assess; j++){
			coefftmat[i][j] = -totdiet[i][j];
		}
		coefftmat[i][i] = 1.0 - totdiet[i][i];
	}

	for(i=bm->K_num_live; i<bm->K_num_tot_assess; i++){
		for(j=0; j<bm->K_num_tot_assess; j++)
			coefftmat[i][j] = 0.0;
		coefftmat[i][i] = 1.0;
	}

	Ludecomp(coefftmat,bm->K_num_tot_assess,permpivot,&ans);
	Lubacksub(coefftmat,bm->K_num_tot_assess,permpivot,rhsmat);
	
	for(i=0; i<bm->K_num_tot_assess; i++){
		tl[2][i] = rhsmat[i];
	}

	return;
}


/*************************** Model Set-up Routines ****************************/

void setPreferenceMatrix(MSEBoxModel *bm, FILE *ofp)
/* This routine constructs the preference matrix used to calculate
the diet matrices (order of prey inverts_pred_id, juvenile and adult of each
vertebrate group and then the detritus groups. Note: for vertebrates there
is a diet entry for adults and another for juveniles
*/
{
    int sp;
    int i = 0, j = 0, prey = 0, stage = 0, ix = 0;

	/* Initialise */
	for(i=0; i<bm->K_num_tot_assess; i++)
		for(j=0; j<bm->K_num_tot_assess; j++)
			dietpref[j][i] = 0.0;

	/* Consumer diets */
	for(j=0; j<bm->K_num_tot_assess; j++){
		prey = SPmappreyid[j]; // Get the guild.
        
		if(j >= FPLeatj_id && j < DLpred_id){
			ix = (j - FPLeatj_id) / 2;
			if(ix - floor(ix) < 0.4 ){ 
				/* So odd numbers idenitifed as difference = 0.5
				   not set to 0.5 here incase of rounding error putting
				   it as 0.49999 etc 
				*/
				stage = 0;
			} else {
				stage = 1;
			}

			dietpref[FPLeatj_id][j] = bm->pSPVERTeat[FPL_id][prey][0][stage];
			dietpref[FPLeata_id][j] = bm->pSPVERTeat[FPL_id][prey][1][stage];
			dietpref[FPOeatj_id][j] = bm->pSPVERTeat[FPO_id][prey][0][stage];
			dietpref[FPOeata_id][j] = bm->pSPVERTeat[FPO_id][prey][1][stage];
			dietpref[FPSeatj_id][j] = bm->pSPVERTeat[FPS_id][prey][0][stage];
			dietpref[FPSeata_id][j] = bm->pSPVERTeat[FPS_id][prey][1][stage];
			dietpref[FVDeatj_id][j] = bm->pSPVERTeat[FVD_id][prey][0][stage];
			dietpref[FVDeata_id][j] = bm->pSPVERTeat[FVD_id][prey][1][stage];
			dietpref[FVVeatj_id][j] = bm->pSPVERTeat[FVV_id][prey][0][stage];
			dietpref[FVVeata_id][j] = bm->pSPVERTeat[FVV_id][prey][1][stage];
			dietpref[FVSeatj_id][j] = bm->pSPVERTeat[FVS_id][prey][0][stage];
			dietpref[FVSeata_id][j] = bm->pSPVERTeat[FVS_id][prey][1][stage];
			dietpref[FVTeatj_id][j] = bm->pSPVERTeat[FVT_id][prey][0][stage];
			dietpref[FVTeata_id][j] = bm->pSPVERTeat[FVT_id][prey][1][stage];
			dietpref[FVOeatj_id][j] = bm->pSPVERTeat[FVO_id][prey][0][stage];
			dietpref[FVOeata_id][j] = bm->pSPVERTeat[FVO_id][prey][1][stage];
			dietpref[FVBeatj_id][j] = bm->pSPVERTeat[FVB_id][prey][0][stage];
			dietpref[FVBeata_id][j] = bm->pSPVERTeat[FVB_id][prey][1][stage];
			dietpref[FBPeatj_id][j] = bm->pSPVERTeat[FBP_id][prey][0][stage];
			dietpref[FBPeata_id][j] = bm->pSPVERTeat[FBP_id][prey][1][stage];
			dietpref[FMMeatj_id][j] = bm->pSPVERTeat[FMM_id][prey][0][stage];
			dietpref[FMMeata_id][j] = bm->pSPVERTeat[FMM_id][prey][1][stage];
			dietpref[FMNeatj_id][j] = bm->pSPVERTeat[FMN_id][prey][0][stage];
			dietpref[FMNeata_id][j] = bm->pSPVERTeat[FMN_id][prey][1][stage];
			dietpref[FDDeatj_id][j] = bm->pSPVERTeat[FDD_id][prey][0][stage];
			dietpref[FDDeata_id][j] = bm->pSPVERTeat[FDD_id][prey][1][stage];
			dietpref[FDSeatj_id][j] = bm->pSPVERTeat[FDS_id][prey][0][stage];
			dietpref[FDSeata_id][j] = bm->pSPVERTeat[FDS_id][prey][1][stage];
			dietpref[FDBeatj_id][j] = bm->pSPVERTeat[FDB_id][prey][0][stage];
			dietpref[FDBeata_id][j] = bm->pSPVERTeat[FDB_id][prey][1][stage];
			dietpref[FDCeatj_id][j] = bm->pSPVERTeat[FDC_id][prey][0][stage];
			dietpref[FDCeata_id][j] = bm->pSPVERTeat[FDC_id][prey][1][stage];
			dietpref[FDOeatj_id][j] = bm->pSPVERTeat[FDO_id][prey][0][stage];
			dietpref[FDOeata_id][j] = bm->pSPVERTeat[FDO_id][prey][1][stage];
			dietpref[FDFeatj_id][j] = bm->pSPVERTeat[FDF_id][prey][0][stage];
			dietpref[FDFeata_id][j] = bm->pSPVERTeat[FDF_id][prey][1][stage];
			dietpref[FDEeatj_id][j] = bm->pSPVERTeat[FDE_id][prey][0][stage];
			dietpref[FDEeata_id][j] = bm->pSPVERTeat[FDE_id][prey][1][stage];
			dietpref[FDMeatj_id][j] = bm->pSPVERTeat[FDM_id][prey][0][stage];
			dietpref[FDMeata_id][j] = bm->pSPVERTeat[FDM_id][prey][1][stage];
			dietpref[FDPeatj_id][j] = bm->pSPVERTeat[FDP_id][prey][0][stage];
			dietpref[FDPeata_id][j] = bm->pSPVERTeat[FDP_id][prey][1][stage];
			dietpref[SHBeatj_id][j] = bm->pSPVERTeat[SHB_id][prey][0][stage];
			dietpref[SHBeata_id][j] = bm->pSPVERTeat[SHB_id][prey][1][stage];
			dietpref[SHDeatj_id][j] = bm->pSPVERTeat[SHD_id][prey][0][stage];
			dietpref[SHDeata_id][j] = bm->pSPVERTeat[SHD_id][prey][1][stage];
			dietpref[SHCeatj_id][j] = bm->pSPVERTeat[SHC_id][prey][0][stage];
			dietpref[SHCeata_id][j] = bm->pSPVERTeat[SHC_id][prey][1][stage];
			dietpref[SHPeatj_id][j] = bm->pSPVERTeat[SHP_id][prey][0][stage];
			dietpref[SHPeata_id][j] = bm->pSPVERTeat[SHP_id][prey][1][stage];
			dietpref[SHReatj_id][j] = bm->pSPVERTeat[SHR_id][prey][0][stage];
			dietpref[SHReata_id][j] = bm->pSPVERTeat[SHR_id][prey][1][stage];
			dietpref[SSKeatj_id][j] = bm->pSPVERTeat[SSK_id][prey][0][stage];
			dietpref[SSKeata_id][j] = bm->pSPVERTeat[SSK_id][prey][1][stage];
			dietpref[SBeatj_id][j] = bm->pSPVERTeat[SB_id][prey][0][stage];
			dietpref[SBeata_id][j] = bm->pSPVERTeat[SB_id][prey][1][stage];
			dietpref[SPeatj_id][j] = bm->pSPVERTeat[SP_id][prey][0][stage];
			dietpref[SPeata_id][j] = bm->pSPVERTeat[SP_id][prey][1][stage];
			dietpref[REPeatj_id][j] = bm->pSPVERTeat[REP_id][prey][0][stage];
			dietpref[REPeata_id][j] = bm->pSPVERTeat[REP_id][prey][1][stage];
			dietpref[PINeatj_id][j] = bm->pSPVERTeat[PIN_id][prey][0][stage];
			dietpref[PINeata_id][j] = bm->pSPVERTeat[PIN_id][prey][1][stage];
			dietpref[WDGeatj_id][j] = bm->pSPVERTeat[WDG_id][prey][0][stage];
			dietpref[WDGeata_id][j] = bm->pSPVERTeat[WDG_id][prey][1][stage];
			dietpref[WHBeatj_id][j] = bm->pSPVERTeat[WHB_id][prey][0][stage];
			dietpref[WHBeata_id][j] = bm->pSPVERTeat[WHB_id][prey][1][stage];
			dietpref[WHSeatj_id][j] = bm->pSPVERTeat[WHS_id][prey][0][stage];
			dietpref[WHSeata_id][j] = bm->pSPVERTeat[WHS_id][prey][1][stage];
			dietpref[WHTeatj_id][j] = bm->pSPVERTeat[WHT_id][prey][0][stage];
			dietpref[WHTeata_id][j] = bm->pSPVERTeat[WHT_id][prey][1][stage];
		} else {
//            //TODO: there must be a better way of doing this.
//            for(sp = FPLeatj_id; sp <= WDGeata_id; sp++)
//            {
//                dietpref[sp][j] = bm->pSPeat[SPpreyid[sp]][prey];
//            }                
       
			dietpref[FPLeatj_id][j] = bm->pSPeat[FPL_id][prey];
			dietpref[FPLeata_id][j] = bm->pSPeat[FPL_id][prey];
			dietpref[FPOeatj_id][j] = bm->pSPeat[FPO_id][prey];
			dietpref[FPOeata_id][j] = bm->pSPeat[FPO_id][prey];
			dietpref[FPSeatj_id][j] = bm->pSPeat[FPS_id][prey];
			dietpref[FPSeata_id][j] = bm->pSPeat[FPS_id][prey];
			dietpref[FVDeatj_id][j] = bm->pSPeat[FVD_id][prey];
			dietpref[FVDeata_id][j] = bm->pSPeat[FVD_id][prey];
			dietpref[FVVeatj_id][j] = bm->pSPeat[FVV_id][prey];
			dietpref[FVVeata_id][j] = bm->pSPeat[FVV_id][prey];
			dietpref[FVSeatj_id][j] = bm->pSPeat[FVS_id][prey];
			dietpref[FVSeata_id][j] = bm->pSPeat[FVS_id][prey];
			dietpref[FVTeatj_id][j] = bm->pSPeat[FVT_id][prey];
			dietpref[FVTeata_id][j] = bm->pSPeat[FVT_id][prey];
			dietpref[FVOeatj_id][j] = bm->pSPeat[FVO_id][prey];
			dietpref[FVOeata_id][j] = bm->pSPeat[FVO_id][prey];
			dietpref[FVBeatj_id][j] = bm->pSPeat[FVB_id][prey];
			dietpref[FVBeata_id][j] = bm->pSPeat[FVB_id][prey];
			dietpref[FBPeatj_id][j] = bm->pSPeat[FBP_id][prey];
			dietpref[FBPeata_id][j] = bm->pSPeat[FBP_id][prey];
			dietpref[FMMeatj_id][j] = bm->pSPeat[FMM_id][prey];
			dietpref[FMMeata_id][j] = bm->pSPeat[FMM_id][prey];
			dietpref[FMNeatj_id][j] = bm->pSPeat[FMN_id][prey];
			dietpref[FMNeata_id][j] = bm->pSPeat[FMN_id][prey];
			dietpref[FDDeatj_id][j] = bm->pSPeat[FDD_id][prey];
			dietpref[FDDeata_id][j] = bm->pSPeat[FDD_id][prey];
			dietpref[FDSeatj_id][j] = bm->pSPeat[FDS_id][prey];
			dietpref[FDSeata_id][j] = bm->pSPeat[FDS_id][prey];
			dietpref[FDBeatj_id][j] = bm->pSPeat[FDB_id][prey];
			dietpref[FDBeata_id][j] = bm->pSPeat[FDB_id][prey];
			dietpref[FDCeatj_id][j] = bm->pSPeat[FDC_id][prey];
			dietpref[FDCeata_id][j] = bm->pSPeat[FDC_id][prey];
			dietpref[FDOeatj_id][j] = bm->pSPeat[FDO_id][prey];
			dietpref[FDOeata_id][j] = bm->pSPeat[FDO_id][prey];
			dietpref[FDFeatj_id][j] = bm->pSPeat[FDF_id][prey];
			dietpref[FDFeata_id][j] = bm->pSPeat[FDF_id][prey];
			dietpref[FDEeatj_id][j] = bm->pSPeat[FDE_id][prey];
			dietpref[FDEeata_id][j] = bm->pSPeat[FDE_id][prey];
			dietpref[FDMeatj_id][j] = bm->pSPeat[FDM_id][prey];
			dietpref[FDMeata_id][j] = bm->pSPeat[FDM_id][prey];
			dietpref[FDPeatj_id][j] = bm->pSPeat[FDP_id][prey];
			dietpref[FDPeata_id][j] = bm->pSPeat[FDP_id][prey];
			dietpref[SHBeatj_id][j] = bm->pSPeat[SHB_id][prey];
			dietpref[SHBeata_id][j] = bm->pSPeat[SHB_id][prey];
			dietpref[SHDeatj_id][j] = bm->pSPeat[SHD_id][prey];
			dietpref[SHDeata_id][j] = bm->pSPeat[SHD_id][prey];
			dietpref[SHCeatj_id][j] = bm->pSPeat[SHC_id][prey];
			dietpref[SHCeata_id][j] = bm->pSPeat[SHC_id][prey];
			dietpref[SHPeatj_id][j] = bm->pSPeat[SHP_id][prey];
			dietpref[SHPeata_id][j] = bm->pSPeat[SHP_id][prey];
			dietpref[SHReatj_id][j] = bm->pSPeat[SHR_id][prey];
			dietpref[SHReata_id][j] = bm->pSPeat[SHR_id][prey];
			dietpref[SSKeatj_id][j] = bm->pSPeat[SSK_id][prey];
			dietpref[SSKeata_id][j] = bm->pSPeat[SSK_id][prey];
			dietpref[SBeatj_id][j] = bm->pSPeat[SB_id][prey];
			dietpref[SBeata_id][j] = bm->pSPeat[SB_id][prey];
			dietpref[SPeatj_id][j] = bm->pSPeat[SP_id][prey];
			dietpref[SPeata_id][j] = bm->pSPeat[SP_id][prey];
			dietpref[REPeatj_id][j] = bm->pSPeat[REP_id][prey];
			dietpref[REPeata_id][j] = bm->pSPeat[REP_id][prey];
			dietpref[PINeatj_id][j] = bm->pSPeat[PIN_id][prey];
			dietpref[PINeata_id][j] = bm->pSPeat[PIN_id][prey];
			dietpref[WDGeatj_id][j] = bm->pSPeat[WDG_id][prey];
			dietpref[WDGeata_id][j] = bm->pSPeat[WDG_id][prey];
			dietpref[WHBeatj_id][j] = bm->pSPeat[WHB_id][prey];
			dietpref[WHBeata_id][j] = bm->pSPeat[WHB_id][prey];
			dietpref[WHSeatj_id][j] = bm->pSPeat[WHS_id][prey];
			dietpref[WHSeata_id][j] = bm->pSPeat[WHS_id][prey];
			dietpref[WHTeatj_id][j] = bm->pSPeat[WHT_id][prey];
			dietpref[WHTeata_id][j] = bm->pSPeat[WHT_id][prey];
		}

		dietpref[ZSpred_id][j] = bm->pSPeat[ZSguild_id][prey];
		dietpref[ZMpred_id][j] = bm->pSPeat[ZMguild_id][prey];
		dietpref[ZLpred_id][j] = bm->pSPeat[ZLguild_id][prey];
		dietpref[ZGpred_id][j] = bm->pSPeat[ZGguild_id][prey];
		dietpref[BDpred_id][j] = bm->pSPeat[BDguild_id][prey];
		dietpref[BCpred_id][j] = bm->pSPeat[BCguild_id][prey];
		dietpref[BFSpred_id][j] = bm->pSPeat[BFSguild_id][prey];
		dietpref[BFFpred_id][j] = bm->pSPeat[BFFguild_id][prey];
		dietpref[BFDpred_id][j] = bm->pSPeat[BFDguild_id][prey];
		dietpref[BGpred_id][j] = bm->pSPeat[BGguild_id][prey];
		dietpref[BMSpred_id][j] = bm->pSPeat[BMSguild_id][prey];
		dietpref[BMLpred_id][j] = bm->pSPeat[BMLguild_id][prey];
		dietpref[BMDpred_id][j] = bm->pSPeat[BMDguild_id][prey];
		
		dietpref[CEPpred_id][j] = (bm->pSPeat[jCEPguild_id][prey]
			+ bm->pSPeat[CEPguild_id][prey]) / 2.0;
		dietpref[PWNpred_id][j] = (bm->pSPeat[jPWNguild_id][prey]
			+ bm->pSPeat[PWNguild_id][prey]) / 2.0;
		
	}

	d_free1d(CONii);
	
	return;
}
