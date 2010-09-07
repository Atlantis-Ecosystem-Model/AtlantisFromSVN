/**
 \file
 \brief  Routines to add sampling error and mimic data collection
 \ingroup atassess

 File:           atsurvey.c

 Created:        8/8/2004

 Author:         Beth Fulton

 Purpose:        Routines to add sampling error and mimic data collection
 Modified from general bay version of sampling model

 Arguments:      bm    - Pointer to box model.

 Returns:        void

 Revisions:      8/8/2004 Created from southeast survey.c

 10/9/2004 Added bm->annual_sample so don't need to
 repeat code, just loop until hit annual_sample and then
 do assessment and account keeping routines and sections

 12/9/2004 Added bm->flagecosysassess so only assess
 fisheries independent data when appropriate (i.e.
 when calculating ecosystem indicators not when using
 standard single species assessments

 22/9/2004 Replaced numbers in switch statements with id
 guild numbers.

 7/10/2004 Updated to include additional bioloigcal groups
 (PWN, BFF, BML, FBP, FDE, FDF, FVB, SHR, SSK, REP, SP, WDG)

 19/1/2005 Added Microphytobenthos (MB)

 16/8/2005 Put in default case for all switch statements

 20/8/2005 Generalised survey code so don't assume vertebrate
 identity with regard to ebing a charismatic, or fish etc.

 5/9/2006 Reset parameters so all fisheries can access all fished groups.
 Output still restricted however.

 29/5/2008 Added sample_id entry to sampling arrays so that can allow
 for continuous sampling rather than annual only

 28/05/2008 Bec Gorton
 Fixed a bug in the code zone aggregate code. The invertebrate values
 were being assessed as sp_id = CEPGuild_id + k which was out of the array range.
 This has been changed to sp_id = SPfishedid + k which works.

 29/5/2008 Added sample_id entry to sampling arrays so that can allow
 for continuous sampling rather than annual only

 3/01/2009 Beth Fulton
 Moved the bm->annual_sample iteration to before sampling so instead of testing versus
 ZERO for whether initialisation is needed, now need to test on if(bm->annual_sample == 1).
 Also added MSEBoxModel as required variable in call to SortLengthWeight().

 22-04-2009 Bec Gorton
 Changed the code that calculates the current stock id to use the getCurrentStockID( function.

 25-03-2010 Bec Gorton
 Deleted the InitArray function as its a replication of the Init_Attribute_Array function.


 26-04-2010 Bec Gorton
 Added code to store the coefficent of variance values for the physical
 properties that are sampled so the SD values can be calculated. Also added code to
 sample the physical properties a given number of times. This is used in the Atlantis-CLAM
 integeration code so we can get a sampling SD.
 *********************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"

void SampleStuff(MSEBoxModel *bm, FILE *ofp)
/* This reads in the value of the tracer at each timestep as well as the
 Total coefficient of variation, omitting detritus (i.e. live groups only)
 */
{
	/* Invertebrate and physical samples */
	InvertebrateSampling(bm, ofp);

	/* Mammal Sampling */
	CharismaticEstimates(bm, ofp);

	/* Fisheries information collection */
	FisheriesRecords(bm, ofp);

	/* Fisheries independ data collection and biomass estimation */
	FishEstimates(bm, ofp);

	return;
}

/**
 * \brief Sample the physical properties.
 *
 *
 */
static void SamplePhysicalProperty(MSEBoxModel *bm, int propertyIndex, int bb, int box, int zone, double k_avg, double k_var) {
	double raw, sample;

	raw = phys[propertyIndex][box];
	sample = Add_Error(flagphys, raw, k_avg, k_var);
	samplephys[propertyIndex - 2][zone][sample_id] += sample * samplearea[bb];
	cvphys[0][propertyIndex][zone] += sample;// * samplearea[bb];
	cvphys[1][propertyIndex][zone] += sample * sample;//(sample * samplearea[bb]) * (sample * samplearea[bb]);
	cvphys[2][propertyIndex][zone]++;
}

void InvertebrateSampling(MSEBoxModel *bm, FILE *ofp)
/* Fisheries independent sampling of invertebrates and physical characteristics
 */
{
	int bb = 0, b = 0, i = 0, j = 0, z = 0, chrt = 0, flag = 0, sampleIndex;
	FPTYPE raw = 0, sample = 0, k_avg = 0, k_var = 0, min = 0, correct_size = 0;
	int sp;
	int detIndex;

	/* Intialise CV arrays */
	for (z = 0; z < bm->nfzones; z++) {
		for (j = 0; j < bm->K_num_tot_sp; j++) {
			if (FunctGroupArray[j].isDetritus == TRUE) {
				for (chrt = 0; chrt < 3; chrt++)
					cvsample[chrt][j][z] = 0.0;
			}
		}

		zasum[z] = 0.0;

		zoneboxes[z] = 0;
		/* Init the physcial cv array */
		for (j = 0; j < num_sampled_phy_id; j++)
			for (chrt = 0; chrt < 3; chrt++)
				cvphys[chrt][j][z] = 0.0;
	}

	/* Calculate proportional area sampled at each site */
	for (bb = 0; bb < bm->nsbox; bb++) {
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;
		zasum[z] += bm->boxes[b].area;
		zoneboxes[z]++;
	}
	bm->totarea = 0;
	bm->inshorearea = 0.0;
	bm->offshorearea = 0.0;
	for (bb = 0; bb < bm->nfzones; bb++) {
		bm->totarea += zasum[bb];
		if (InOffshorei[bb])
			bm->inshorearea += zasum[bb];
		else
			bm->offshorearea += zasum[bb];
	}
	/* Normalise relative areas */
	bm->inshorearea /= (bm->totarea + TINY);
	bm->offshorearea /= (bm->totarea + TINY);

	for (bb = 0; bb < bm->nsbox; bb++) {
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;
		samplearea[bb] = bm->boxes[b].area / (zasum[z] + TINY);
		totalarea[bb] = bm->boxes[b].area / (bm->totarea + TINY);
	}

	/* Scientific sampling */

	if (verbose)
		fprintf(stderr, "Sampling invert data\n");

	for (bb = 0; bb < bm->nsbox; bb++) {
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;

		if (bm->flagecosysassess) {
			/* Physical characteristics */

			for (sampleIndex = 0; sampleIndex < phys_samplingsize; sampleIndex++) {

				SamplePhysicalProperty(bm, salinity_id, bb, b, z, k_avgsalt, k_varsalt);
				SamplePhysicalProperty(bm, temperature_id, bb, b, z, k_avgsalt, k_varsalt);

				for (i = light_wc_id; i < don_wc_id; i++) {
					SamplePhysicalProperty(bm, i, bb, b, z, k_avgphys, k_varphys);
				}
				for (i = don_wc_id; i < vol_id; i++) {
					SamplePhysicalProperty(bm, i, bb, b, z, k_avgnuts, k_varnuts);
				}
			}
			/* Processes */
			for (i = 0; i < 3; i++) {
				raw = physprocess[i][b];
				sample = Add_Error(flagphys, raw, k_avgprocs, k_varprocs);
				sampleprocess[i][z][sample_id] += sample * samplearea[bb];
			}
		}

		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == FALSE) {

				/* If the flagecosysassess is on then we do all groups otherwise we just do the fished invertebrates */
				if (bm->flagecosysassess || FunctGroupArray[sp].isFished == TRUE) {

					if (FunctGroupArray[sp].isDetritus == FALSE) {

						raw = biolbiom[sp][b][WC];
						sample = Add_Error(spErrorStructure[FunctGroupArray[sp].invert_type].spErrorStructureFlag, raw,
								spErrorStructure[FunctGroupArray[sp].invert_type].k_avg_Biomass[WC],
								spErrorStructure[FunctGroupArray[sp].invert_type].k_var_Biomass[WC]);
						samplebiom[sp][z][sample_id] += sample * samplearea[bb];

						cvsample[0][sp][z] += sample * samplearea[bb];
						cvsample[1][sp][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
						cvsample[2][sp][z]++;
					} else {

						detIndex = sp + bm->K_num_detritus - bm->K_num_tot_sp;
						raw = biolbiom[sp][b][WC];
						sample = Add_Error(spErrorStructure[FunctGroupArray[sp].invert_type].spErrorStructureFlag, raw,
								spErrorStructure[FunctGroupArray[sp].invert_type].k_avg_Biomass[WC],
								spErrorStructure[FunctGroupArray[sp].invert_type].k_var_Biomass[WC]);
						sampledetbiom[detIndex][z][WC][sample_id] += sample * samplearea[bb];

						raw = biolbiom[sp][b][SED];
						sample = Add_Error(spErrorStructure[FunctGroupArray[sp].invert_type].spErrorStructureFlag, raw,
								spErrorStructure[FunctGroupArray[sp].invert_type].k_avg_Biomass[SED],
								spErrorStructure[FunctGroupArray[sp].invert_type].k_var_Biomass[SED]);
						sampledetbiom[detIndex][z][SED][sample_id] += sample * samplearea[bb];
					}

				}

			}
		}
		if (bm->flagecosysassess) {
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == FALSE && FunctGroupArray[sp].isDetritus == FALSE) {

					raw = biolprod[sp][b];
					sample = Add_Error(flagprod, raw, spErrorStructure[FunctGroupArray[sp].invert_type].k_avg_pp,
							spErrorStructure[FunctGroupArray[sp].invert_type].k_var_pp);
					sampleprod[sp][z][sample_id] += sample * samplearea[bb];
				}
			}
		}

		/* Leave this as a seperate loop so the calls to random number generators are in the same order as the original code */
		if (bm->flagecosysassess) {
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == FALSE && (FunctGroupArray[sp].isPredator == TRUE || FunctGroupArray[sp].isBacteria == TRUE)) {

					raw = bioleat[sp][b];
					sample = Add_Error(flageat, raw, spErrorStructure[FunctGroupArray[sp].invert_type].k_avg_eat,
							spErrorStructure[FunctGroupArray[sp].invert_type].k_var_eat);
					sampleeat[sp][z][sample_id] += sample * samplearea[bb];
				}
			}
		}

		//
		//
		//			/* Biomass */
		//			/* Large phytoplankton */
		//			raw = biolbiom[PLinv_id][b];
		//			sample = Add_Error(flaginvpbiom, raw, k_avgphytl, k_varphytl);
		//			samplebiom[PLinv_id][z][sample_id] += sample * samplearea[bb];
		//			cvsample[0][PLinv_id][z] += sample * samplearea[bb];
		//			cvsample[1][PLinv_id][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
		//			cvsample[2][PLinv_id][z]++;
		//			/* Small phytoplankton */
		//			raw = biolbiom[PSinv_id][b];
		//			sample = Add_Error(flaginvpbiom, raw, k_avgphyts, k_varphyts);
		//			samplebiom[PSinv_id][z][sample_id] += sample * samplearea[bb];
		//			cvsample[0][PSinv_id][z] += sample * samplearea[bb];
		//			cvsample[1][PSinv_id][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
		//			cvsample[2][PSinv_id][z]++;
		//			/* Small zooplankton */
		//			raw = biolbiom[ZSinv_id][b];
		//			sample = Add_Error(flaginvpbiom, raw, k_avgzoops, k_varzoops);
		//			samplebiom[ZSinv_id][z][sample_id] += sample * samplearea[bb];
		//			cvsample[0][ZSinv_id][z] += sample * samplearea[bb];
		//			cvsample[1][ZSinv_id][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
		//			cvsample[2][ZSinv_id][z]++;
		//			/* Large zooplankton */
		//			for(i=ZMinv_id; i<CEPinv_id; i++){
		//				raw = biolbiom[i][b];
		//				sample = Add_Error(flaginvpbiom, raw, k_avgzoopl, k_varzoopl);
		//				samplebiom[i][z][sample_id] += sample * samplearea[bb];
		//				cvsample[0][i][z] += sample * samplearea[bb];
		//				cvsample[1][i][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
		//				cvsample[2][i][z]++;
		//			}
		//			/* Pelagic bacteria */
		//			raw = biolbiom[PBinv_id][b];
		//			sample = Add_Error(flaginvpbiom, raw, k_avgpbact, k_varpbact);
		//			samplebiom[PBinv_id][z][sample_id] += sample * samplearea[bb];
		//			cvsample[0][PBinv_id][z] += sample * samplearea[bb];
		//			cvsample[1][PBinv_id][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
		//			cvsample[2][PBinv_id][z]++;
		//			/* Sediment bacteria */
		//			raw = biolbiom[BBinv_id][b];
		//			sample = Add_Error(flaginfbiom, raw, k_avgsbact, k_varsbact);
		//			samplebiom[BBinv_id][z][sample_id] += sample * samplearea[bb];
		//			cvsample[0][BBinv_id][z] += sample * samplearea[bb];
		//			cvsample[1][BBinv_id][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
		//			cvsample[2][BBinv_id][z]++;
		//			/* Small infauna */
		//			raw = biolbiom[BOinv_id][b];
		//			sample = Add_Error(flaginfbiom, raw, k_avginfs, k_varinfs);
		//			samplebiom[BOinv_id][z][sample_id] += sample * samplearea[bb];
		//			cvsample[0][BOinv_id][z] += sample * samplearea[bb];
		//			cvsample[1][BOinv_id][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
		//			cvsample[2][BOinv_id][z]++;
		//			/* Large infauna */
		//			for(i=BDinv_id; i<BFSinv_id; i++){
		//				raw = biolbiom[i][b];
		//				sample = Add_Error(flaginfbiom, raw, k_avginfl, k_varinfl);
		//				samplebiom[i][z][sample_id] += sample * samplearea[bb];
		//				cvsample[0][i][z] += sample * samplearea[bb];
		//				cvsample[1][i][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
		//				cvsample[2][i][z]++;
		//			}
		//		}
		//		/* Cephalopods */
		//		raw = biolbiom[CEPinv_id][b];
		//		sample = Add_Error(flaginvpbiom, raw, k_avgcep, k_varcep);
		//		samplebiom[CEPinv_id][z][sample_id] += sample * samplearea[bb];
		//		cvsample[0][CEPinv_id][z] += sample * samplearea[bb];
		//		cvsample[1][CEPinv_id][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
		//		cvsample[2][CEPinv_id][z]++;
		//		/* Prawns */
		//		raw = biolbiom[PWNinv_id][b];
		//		sample = Add_Error(flagepibiom, raw, k_avgepif2, k_varepif2);
		//		samplebiom[PWNinv_id][z][sample_id] += sample * samplearea[bb];
		//		cvsample[0][PWNinv_id][z] += sample * samplearea[bb];
		//		cvsample[1][PWNinv_id][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
		//		cvsample[2][PWNinv_id][z]++;
		//		/* Sedentary epifauna */
		//		for(i=BFSinv_id; i<BMSinv_id; i++){
		//			raw = biolbiom[i][b];
		//			sample = Add_Error(flagepibiom, raw, k_avgepif1, k_varepif1);
		//			samplebiom[i][z][sample_id] += sample * samplearea[bb];
		//			cvsample[0][i][z] += sample * samplearea[bb];
		//			cvsample[1][i][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
		//			cvsample[2][i][z]++;
		//		}
		//		/* Mobile epifauna */
		//		for(i=BMSinv_id; i<MAinv_id; i++){
		//			raw = biolbiom[i][b];
		//			sample = Add_Error(flagepibiom, raw, k_avgepif2, k_varepif2);
		//			samplebiom[i][z][sample_id] += sample * samplearea[bb];
		//			cvsample[0][i][z] += sample * samplearea[bb];
		//			cvsample[1][i][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
		//			cvsample[2][i][z]++;
		//		}
		if (bm->flagecosysassess) {
			//			/* Phytobenthos */
			//			for(i=MAinv_id; i<DLinv_id; i++){
			//				raw = biolbiom[i][b];
			//				sample = Add_Error(flagepibiom, raw, k_avgppben, k_varppben);
			//				samplebiom[i][z][sample_id] += sample * samplearea[bb];
			//				cvsample[0][i][z] += sample * samplearea[bb];
			//				cvsample[1][i][z] += (sample * samplearea[bb]) * (sample * samplearea[bb]);
			//				cvsample[2][i][z]++;
			//			}
			//			/* Detritus */
			//			for(i=DLinv_id; i<DRinv_id; i++){
			//				raw = biolbiom[i][b];
			//				sample = Add_Error(flagdetbiom, raw, k_avgldet, k_varldet);
			//				samplebiom[i][z][sample_id] += sample * samplearea[bb];
			//			}
			//			for(i=DRinv_id; i<DRsedinv_id+1; i++){
			//				raw = biolbiom[i][b];
			//				sample = Add_Error(flagdetbiom, raw, k_avgrdet, k_varrdet);
			//				samplebiom[i][z][sample_id] += sample * samplearea[bb];
			//			}
			//
			//			/* Production */
			//			/* Phytoplankton */
			//			for(i=PLinv_id; i<ZSinv_id; i++){
			//				raw = biolprod[i][b];
			//				sample = Add_Error(flagprod, raw, k_avgpelpp, k_varpelpp);
			//				sampleprod[i][z][sample_id] += sample * samplearea[bb];
			//			}
			//			/* Zooplankton */
			//			for(i=ZSinv_id; i<CEPinv_id; i++){
			//				raw = biolprod[i][b];
			//				sample = Add_Error(flagprod, raw, k_avgzoopp, k_varzoopp);
			//				sampleprod[i][z][sample_id] += sample * samplearea[bb];
			//			}
			//			/* Cephalopods */
			//			raw = biolprod[CEPinv_id][b];
			//			sample = Add_Error(flagprod, raw, k_avgcepp, k_varcepp);
			//			sampleprod[CEPinv_id][z][sample_id] += sample * samplearea[bb];
			//			/* Prawns */
			//			raw = biolprod[PWNinv_id][b];
			//			sample = Add_Error(flagprod, raw, k_avgepi2p, k_varepi2p);
			//			sampleprod[PWNinv_id][z][sample_id] += sample * samplearea[bb];
			//			/* Pelagic bacteria */
			//			raw = biolprod[PBinv_id][b];
			//			sample = Add_Error(flagprod, raw, k_avgpbactp, k_varpbactp);
			//			sampleprod[PBinv_id][z][sample_id] += sample * samplearea[bb];
			//			/* Sediment bacteria */
			//			raw = biolprod[BBinv_id][b];
			//			sample = Add_Error(flagprod, raw, k_avgsbactp, k_varsbactp);
			//			sampleprod[BBinv_id][z][sample_id] += sample * samplearea[bb];
			//			/* Meiobenthos (small infauna) */
			//			raw = biolprod[BOinv_id][b];
			//			sample = Add_Error(flagprod, raw, k_avginfsp, k_varinfsp);
			//			sampleprod[BOinv_id][z][sample_id] += sample * samplearea[bb];
			//			/* Large infauna */
			//			for(i=BDinv_id; i<BFSinv_id; i++){
			//				raw = biolprod[i][b];
			//				sample = Add_Error(flagprod, raw, k_avginflp, k_varinflp);
			//				sampleprod[i][z][sample_id] += sample * samplearea[bb];
			//			}
			//			/* Filter feeders */
			//			for(i=BFSinv_id; i<BGinv_id; i++){
			//				raw = biolprod[i][b];
			//				sample = Add_Error(flagprod, raw, k_avgepi1p, k_varepi1p);
			//				sampleprod[i][z][sample_id] += sample * samplearea[bb];
			//			}
			//			/* Other epibenthos */
			//			for(i=BGinv_id; i<MAinv_id; i++){
			//				raw = biolprod[i][b];
			//				sample = Add_Error(flagprod, raw, k_avgepi2p, k_varepi2p);
			//				sampleprod[i][z][sample_id] += sample * samplearea[bb];
			//			}
			//			/* Phytobenthos */
			//			for(i=MAinv_id; i<bm->K_num_prod; i++){
			//				raw = biolprod[i][b];
			//				sample = Add_Error(flagprod, raw, k_avgbenpp, k_varbenpp);
			//				sampleprod[i][z][sample_id] += sample * samplearea[bb];
			//			}
			//
			//			/* Consumption */
			//			/* Zooplankton */
			//			for(i=ZSeat_id; i<CEPeat_id; i++){
			//				raw = bioleat[i][b];
			//				sample = Add_Error(flageat, raw, k_avgzoopeat, k_varzoopeat);
			//				sampleeat[i][z][sample_id] += sample * samplearea[bb];
			//			}
			//			/* Cephalopod */
			//			raw = bioleat[CEPeat_id][b];
			//			sample = Add_Error(flageat, raw, k_avgcepeat, k_varcepeat);
			//			sampleeat[CEPeat_id][z][sample_id] += sample * samplearea[bb];
			//			/* Prawns */
			//			raw = bioleat[PWNeat_id][b];
			//			sample = Add_Error(flageat, raw, k_avgepi2eat, k_varepi2eat);
			//			sampleeat[PWNeat_id][z][sample_id] += sample * samplearea[bb];
			//			/* Pelagic bacteria */
			//			raw = bioleat[PBeat_id][b];
			//			sample = Add_Error(flageat, raw, k_avgpbacteat, k_varpbacteat);
			//			sampleeat[PBeat_id][z][sample_id] += sample * samplearea[bb];
			//			/* Sediment bacteria */
			//			raw = bioleat[BBeat_id][b];
			//			sample = Add_Error(flageat, raw, k_avgsbacteat, k_varsbacteat);
			//			sampleeat[BBeat_id][z][sample_id] += sample * samplearea[bb];
			//			/* Meiobenthos */
			//			raw = bioleat[BOeat_id][b];
			//			sample = Add_Error(flageat, raw, k_avginfseat, k_varinfseat);
			//			sampleeat[BOeat_id][z][sample_id] += sample * samplearea[bb];
			//			/* Large infauna */
			//			for(i=BDeat_id; i<BFSeat_id; i++){
			//				raw = bioleat[i][b];
			//				sample = Add_Error(flageat, raw, k_avginfleat, k_varinfleat);
			//				sampleeat[i][z][sample_id] += sample * samplearea[bb];
			//			}
			//			/* Filter feeders */
			//			for(i=BFSeat_id; i<BGeat_id; i++){
			// 				raw = bioleat[i][b];
			//				sample = Add_Error(flageat, raw, k_avgepi1eat, k_varepi1eat);
			//				sampleeat[i][z][sample_id] += sample * samplearea[bb];
			//			}
			//			/* Other epifauna */
			//			for(i=BGeat_id; i<bm->K_num_eat; i++){
			//				raw = bioleat[i][b];
			//				sample = Add_Error(flageat, raw, k_avgepi2eat, k_varepi2eat);
			//				sampleeat[i][z][sample_id] += sample * samplearea[bb];
			//			}

			/* Samples of vertebrates for CVt purposes - for the purposes of sampling biomass
			 treat all vertebrates as having the same CV distribution as for fin-fish
			 */
			flag = flagfishbiom;
			k_avg = k_avgfish;
			k_var = k_varfish;
			for (i = 0; i < bm->K_num_tot_sp; i++) {
				if (FunctGroupArray[i].isVertebrate == TRUE) {
					for (chrt = 0; chrt < FunctGroupArray[i].numCohorts; chrt++) {
						raw = (biolVERTinfo[bstruct_id][i][chrt][b] + biolVERTinfo[bres_id][i][chrt][b]) * biolVERTinfo[bstocknums_id][i][chrt][b]
								/ (bm->boxes[b].area + TINY);
						sample = Add_Error(flag, raw, k_avg, k_var);
						cvsample[0][i][z] += sample;
						cvsample[1][i][z] += (sample * sample);
						cvsample[2][i][z]++;
					}
				}
			}
		}

		/* Correct average back to per year rather than multiple times per year */
		if (bm->annual_sample == numsteps) {
			correct_size = numsteps;

			/* Physical characteristics */
			for (i = 0; i < num_sampled_phy_id - 2; i++)
				samplephys[i - 2][z][sample_id] /= correct_size;
			/* Processes */
			for (i = 0; i < 3; i++)
				sampleprocess[i][z][sample_id] /= correct_size;
			/* Biomass */
			//for(i=0; i<bm->K_num_invert+bm->K_num_detritus; i++)
			for (i = 0; i < bm->K_num_tot_sp; i++) {
				if (FunctGroupArray[i].isVertebrate == FALSE) {
					if (FunctGroupArray[i].isDetritus == TRUE) {
						detIndex = i + bm->K_num_detritus - bm->K_num_tot_sp;
						sampledetbiom[i][WC][z][sample_id] /= correct_size;
						sampledetbiom[i][SED][z][sample_id] /= correct_size;
					} else {
						samplebiom[i][z][sample_id] /= correct_size;
					}
					//samplebiom[i][z][sample_id] /= correct_size;
				}
			}
			/* Production */
			for (i = 0; i < bm->K_num_tot_sp; i++) {
				if (FunctGroupArray[i].isVertebrate == FALSE && FunctGroupArray[i].isDetritus == FALSE) {
					sampleprod[i][z][sample_id] /= correct_size;
				}
			}
			/* Consumption */
			for (i = 0; i < bm->K_num_tot_sp; i++) {
				if (FunctGroupArray[i].isVertebrate == FALSE && FunctGroupArray[i].isGrazer == FALSE) {
					sampleeat[i][z][sample_id] /= correct_size;
				}
			}
		}
		if (verbose > 2 && bm->flagecosysassess) {
			for (i = 0; i < num_sampled_phy_id - 2; i++)
				fprintf(ofp, "samplephys[%d][%d]: %e\n", i, z, samplephys[i - 2][z][sample_id]);
			/* Processes */
			for (i = 0; i < 3; i++)
				fprintf(ofp, "sampleprocess[%d][%d]: %e\n", i, z, sampleprocess[i][z][sample_id]);
			/* Biomass */
			for (i = 0; i < bm->K_num_invert + bm->K_num_detritus; i++) {
				if (FunctGroupArray[i].isVertebrate == FALSE) {
					if (FunctGroupArray[i].isDetritus == TRUE) {
						detIndex = i + bm->K_num_detritus - bm->K_num_tot_sp;
						fprintf(ofp, "sampledetbiom[%d][WC][%d]: %e\n", i, z, sampledetbiom[i][WC][z][sample_id]);
						fprintf(ofp, "sampledetbiom[%d][SED][%d]: %e\n", i, z, sampledetbiom[i][SED][z][sample_id]);
					} else {
						fprintf(ofp, "samplebiom[%d][%d]: %e\n", i, z, samplebiom[i][z][sample_id]);
					}
					//samplebiom[i][z][sample_id] /= correct_size;
				}
			}
			//fprintf(ofp,"samplebiom[%d][%d]: %e\n", i, z, samplebiom[i][z][sample_id]);
			/* Production */
			for (i = 0; i < bm->K_num_tot_sp; i++) {
				if (FunctGroupArray[i].isVertebrate == FALSE && FunctGroupArray[i].isDetritus == FALSE) {
					fprintf(ofp, "sampleprod[%d][%d]: %e\n", i, z, sampleprod[i][z][sample_id]);
				}
			}
			/* Consumption */
			for (i = 0; i < bm->K_num_tot_sp; i++) {
				if (FunctGroupArray[i].isVertebrate == FALSE && FunctGroupArray[i].isGrazer == FALSE) {
					fprintf(ofp, "sampleeat[%d][%d]: %e\n", i, z, sampleeat[i][z][sample_id]);
				}
			}
		}
	}

	/* Get minimum consumption term for inverts */
	if (bm->flagecosysassess) {
		for (z = 0; z < bm->nfzones; z++) {
			min = MAXDOUBLE;
			for (i = 0; i < bm->K_num_tot_sp; i++) {
				if (FunctGroupArray[i].isVertebrate == FALSE && FunctGroupArray[i].isGrazer == FALSE) {
					if ((sampleeat[i][z][sample_id] > 0.0) && (sampleeat[i][z][sample_id] < min))
						min = sampleeat[i][z][sample_id];
				}
			}
			mineat[z][sample_id] = min;

			if (verbose > 2)
				fprintf(ofp, "mineat[%d]: %e\n", z, mineat[z][sample_id]);
		}
	}

	return;
}

void CharismaticEstimates(MSEBoxModel *bm, FILE *ofp)
/* Fisheries independent sampling and also estimates of biomass etc based on catch for the
 mammal groups (mammals and birds) */
{

	int chrt = 0, b = 0, z = 0, i = 0, j = 0, k = 0, bb = 0, nsample = 0, samplen1 = 0, samplen2 = 0, sp = 0, ltc = 0, cage = 0, fishery_id = 0;
	FPTYPE wgt = 0, lngth = 0, raw = 0, sample = 0, sampleN = 0, sampleW = 0, rawn = 0, sum = 0, vol = 0;
	/* FPTYPE correct_size = 0; Not used here as all vertebrates corrected at the end of FishEstimates() */

	int cmaxage = bm->maxage - 1;
	int cmaxsize = bm->K_num_size - 1;

	if (verbose) {
		fprintf(stderr, "Sampling mammal data\n");
		fprintf(ofp, "Sampling mammal data\n");
	}

	/* Initialise the local arrays */
	for (z = 0; z < bm->nfzones; z++) {
		for (k = 0; k < 3; k++) {
			for (chrt = 0; chrt < bm->K_num_sampleage; chrt++) {
				samplenums[chrt][k] = 0.0;
			}
		}
	}

	for (z = 0; z < bm->nfzones; z++) {
		for (k = 0; k < 4; k++) {
			for (i = 0; i < bm->K_num_tot_sp; i++) {
				if (FunctGroupArray[i].isVertebrate == TRUE) {
					totnums[k][i][z] = 0.0;
				}
			}
		}
	}

	/* Initialise the bins */
	if (bm->annual_sample == 1) {
		for (i = 0; i < bm->K_num_size; i++)
			for (b = 0; b < bm->nfzones; b++)
				for (k = 0; k < bm->K_num_tot_sp; k++) {
					if ((FunctGroupArray[k].speciesParams[isbird_id] > 0) || (FunctGroupArray[k].speciesParams[ismammal_id] > 0)) {
						for (j = 0; j < 5; j++)
							sizebins[j][k][b][i][0][sample_id] = 0.0;
					}
				}

		for (k = 0; k < bm->K_num_tot_sp; k++) {
			if ((FunctGroupArray[k].speciesParams[isbird_id] > 0) || (FunctGroupArray[k].speciesParams[ismammal_id] > 0)) {
				for (b = 0; b < bm->nfzones; b++)
					for (j = 0; j < bm->maxage; j++)
						for (i = 0; i < bm->K_num_size; i++)
							agebins[k][b][j][i][sample_id] = 0.0;
			}
		}

		/* Bird information */
		if (verbose)
			fprintf(stderr, "Sampling birds\n");

		for (b = 0; b < bm->nbox; b++) {
			if (bm->boxes[b].type != BOUNDARY) {
				z = bm->boxes[b].zone - 1;
				vol = phys[vol_id][b];

				for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
					if (FunctGroupArray[sp].isVertebrate == TRUE) {
						if (FunctGroupArray[sp].speciesParams[isbird_id] > 0) {
							for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
								if (chrt < 2) {
									/* Get information for nestlings and newly fledged seabirds */
									/* Weights */
									raw = biolVERTinfo[bstruct_id][sp][chrt][b] + biolVERTinfo[bres_id][sp][chrt][b];
									sample = Add_Error(flagverts, raw, k_avgweight, k_varweight);
									sampleW = sample;
									individVERTinfo[iweight_id][chrt][sp][z][sample_id] += sample;

									/* Numbers in stock */
									raw = biolVERTinfo[bstocknums_id][sp][chrt][b];
									sample = Add_Error(flagcount, raw, k_avgcount, k_varcount);
									sampleN = sample;
									individVERTinfo[istocknums_id][chrt][sp][z][sample_id] += sample;

									/* Numbers in catch*/
									raw = biolVERTinfo[bcatchnums_id][sp][chrt][b];
									sample = Add_Error(flagcount, raw, k_avgcobs, k_varcobs);
									individVERTinfo[icatchnums_id][chrt][sp][z][sample_id] += sample;

									/* Biomass */
									individVERTinfo[ibiomass_id][chrt][sp][z][sample_id] += sampleW * sampleN / (bm->boxes[b].area + TINY);

									/* Discards */
									raw = biolVERTinfo[bdiscards_id][sp][chrt][b];
									sample = Add_Error(flagcount, raw, k_avgcobs, k_varcobs);
									individVERTinfo[idiscards_id][chrt][sp][z][sample_id] += sample;

									/* Condition */
									raw = biolVERTinfo[bres_id][chrt][b][sp];
									sample = Add_Error(flagverts, raw, k_avgweight, k_varweight);

									individVERTinfo[icondn_id][chrt][sp][z][sample_id] += (sample / (sampleW + TINY)) * (bm->boxes[b].area / (bm->totarea
											+ TINY));

								} else {
									/* Get Adult seabird information */
									/* Weights */
									raw = biolVERTinfo[bstruct_id][sp][chrt][b] + biolVERTinfo[bres_id][sp][chrt][b];
									sample = Add_Error(flagverts, raw, k_avgweight, k_varweight);
									sampleW = sample;
									individVERTinfo[iweight_id][2][sp][z][sample_id] += sample;

									/* Numbers in stock */
									raw = biolVERTinfo[bstocknums_id][sp][chrt][b];
									sample = Add_Error(flagcount, raw, k_avgcount, k_varcount);
									sampleN = sample;
									individVERTinfo[istocknums_id][2][sp][z][sample_id] += sample;

									/* Numbers in catch*/
									raw = biolVERTinfo[bcatchnums_id][sp][chrt][b];
									sample = Add_Error(flagcount, raw, k_avgcobs, k_varcobs);
									individVERTinfo[icatchnums_id][2][sp][z][sample_id] += sample;

									/* Biomass */
									individVERTinfo[ibiomass_id][2][sp][z][sample_id] += sampleW * sampleN / (bm->boxes[b].area + TINY);

									/* Discards */
									raw = biolVERTinfo[bdiscards_id][sp][chrt][b];
									sample = Add_Error(flagcount, raw, k_avgcobs, k_varcobs);
									individVERTinfo[idiscards_id][2][sp][z][sample_id] += sample;

									/* Condition */
									raw = biolVERTinfo[bres_id][sp][chrt][b];
									sample = Add_Error(flagverts, raw, k_avgweight, k_varweight);
									individVERTinfo[icondn_id][2][sp][z][sample_id] += (sample / (sampleW + TINY)) * (bm->boxes[b].area / (bm->totarea + TINY));
								}
							}
						}
					}
				}
			}
		}

		for (z = 0; z < bm->nfzones; z++) {
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE) {
					if (FunctGroupArray[sp].speciesParams[isbird_id] > 0) {
						for (chrt = 0; chrt < 3; chrt++) {
							/* Bird stock biomass */
							stockinfo[sbiomass_id][sp][z][sample_id] += individVERTinfo[ibiomass_id][chrt][sp][z][sample_id];

							/* Bird stock numbers */
							stockinfo[sstocknums_id][sp][z][sample_id] += individVERTinfo[istocknums_id][chrt][sp][z][sample_id];

							/* Bird catch numbers */
							stockinfo[scatchnums_id][sp][z][sample_id] += individVERTinfo[icatchnums_id][chrt][sp][z][sample_id];
						}
						for (chrt = 0; chrt < 3; chrt++) {
							/* Normalise individual bird numbers */
							individVERTinfo[istocknums_id][chrt][sp][z][sample_id] /= (stockinfo[sstocknums_id][sp][z][sample_id] + TINY);
							individVERTinfo[icatchnums_id][chrt][sp][z][sample_id] /= (stockinfo[scatchnums_id][sp][z][sample_id] + TINY);
						}
					}
				}
			}
		}

		for (bb = 0; bb < bm->nsbox; bb++) {
			b = bm->nsboxes[bb];
			z = bm->boxes[b].zone - 1;
			vol = phys[vol_id][b];

			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE) {
					if (FunctGroupArray[sp].speciesParams[isbird_id] > 0) {
						for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
							/* Bird production */
							raw = biolVERTinfo[bprod_id][sp][chrt][b];
							sample = Add_Error(flagprod, raw, k_avgprodn, k_varprodn);
							stockinfo[sprod_id][sp][z][sample_id] += sample * samplearea[bb] * ceil(biolVERTinfo[bstocknums_id][sp][chrt][b]) / (vol + TINY);

							/* Bird consumption */
							raw = biolVERTinfo[beat_id][sp][chrt][b];
							sample = Add_Error(flageat, raw, k_avgeat, k_vareat);
							stockinfo[seat_id][sp][z][sample_id] += sample * samplearea[bb];
						}
					}
				}
			}
		}
	}

	/* Mammal information */
	if (verbose)
		fprintf(stderr, "Sampling mammals\n");

	for (b = 0; b < bm->nbox; b++) {
		if (bm->boxes[b].type != BOUNDARY) {
			z = bm->boxes[b].zone - 1;

			/* Total mammal stock numbers */
			for (j = 0; j < bm->K_num_tot_sp; j++) {
				if (FunctGroupArray[j].isVertebrate == TRUE) {
					if (FunctGroupArray[j].speciesParams[ismammal_id] > 0) {
						for (chrt = 0; chrt < FunctGroupArray[j].numCohorts; chrt++) {
							raw = biolVERTinfo[bstocknums_id][j][chrt][b];
							sample = Add_Error(flagcount, raw, k_avgcount, k_varcount);
							stockinfo[sstocknums_id][j][z][sample_id] += sample;
						}
					}
				}
			}
		}
	}

	for (bb = 0; bb < bm->nsbox; bb++) {
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;
		vol = phys[vol_id][b];

		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE) {
				if (FunctGroupArray[sp].speciesParams[ismammal_id] > 0) {
					/* Determine subsample numbers
					 [0][time_yr] = sample from the stock
					 [1][time_yr] = sample from the catch
					 [2][time_yr] = sample from the discards

					 time_yr = 0 = end of year
					 time_yr = 1 = mid year
					 */
					for (chrt = 0; chrt < 3; chrt++)
						totn[chrt] = 0;

					for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
						rawn = biolVERTinfo[bstocknums_id][sp][chrt][b];
						sample = Add_Error(flagcount, rawn, k_avgcount, k_varcount);
						samplenums[chrt][samplestock_id] = ceil(sample);
						totn[samplestock_id] += samplenums[chrt][samplestock_id];
						rawn = biolVERTinfo[bcatchnums_id][sp][chrt][b];
						sample = Add_Error(flagcount, rawn, k_avgcobs, k_varcobs);
						samplenums[chrt][samplecatch_id] = ceil(sample);
						totn[samplecatch_id] += samplenums[chrt][samplecatch_id];
						rawn = biolVERTinfo[bdiscards_id][sp][chrt][b] / (raw + TINY);
						sample = Add_Error(flagcount, rawn, k_avgcobs, k_varcobs);
						samplenums[chrt][samplediscard_id] = ceil(sample);
						totn[samplediscard_id] += samplenums[chrt][samplediscard_id];
					}
					for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
						for (i = samplestock_id; i < samplediscard_id + 1; i++) {
							samplenums[chrt][i] /= (totn[i] + TINY);
						}
					}

					/* Sampling mammal size structure per zone */
					fishery_id = (int) (FunctGroupArray[sp].speciesParams[primary_fishery_id]);
					for (chrt = 0; chrt < FunctGroupArray[sp].numCohorts; chrt++) {
						if (verbose > 1)
							fprintf(stderr, "Box: %d mammal sampling %s cohort: %d\n", b, FunctGroupArray[sp].groupCode, chrt);

						/* Individual size */
						raw = biolVERTinfo[bstruct_id][sp][chrt][b] + biolVERTinfo[bres_id][sp][chrt][b];

						/* Stock*/
						sample = samplenums[chrt][samplestock_id] * totn[samplestock_id];
						samplen1 = (int) (ceil(sample));
						samplen2 = (int) floor(ROUNDGUARD + (FunctGroupArray[sp].speciesParams[samplesize_id] * samplenums[chrt][samplestock_id]));

						if (!samplen2 && (samplen1 > 0))
							samplen2 = 1;

						if (samplen1 < samplen2)
							nsample = samplen1;
						else
							nsample = samplen2;
						i = 0;
						while (nsample && i <= nsample) {
							wgt = Add_Error(flagverts, raw, k_avgweight, k_varweight);
							lngth = GetLength(wgt, sp);
							SortLengthWeight(bm, 0, 1, sizestocknums_id, z, sp, fishery_id, lngth, 1, wgt, cmaxsize, sample_id, &ltc, ofp);
							cage = (int) (floor((chrt + drandom(0.0, 1.0)) * FunctGroupArray[sp].speciesParams[AgeClassSize_id] + 0.5));

							LengthAgeKey(z, sp, cmaxsize, lngth, cage, cmaxage, 1, sample_id);

							/* Condition */
							if (bm->sample_now) {
								raw = biolVERTinfo[bres_id][sp][chrt][b];
								sample = Add_Error(flagverts, raw, k_avgweight, k_varweight);
								individVERTinfo[icondn_id][ltc][sp][z][sample_id] += (sample / (wgt + TINY)) * samplearea[bb] / (nsample + TINY);
							}

							i++;
						}

						/* Catch */
						sample = samplenums[chrt][samplecatch_id] * totn[samplecatch_id];
						samplen1 = (int) (ceil(sample));
						samplen2 = (int) floor(ROUNDGUARD + (FunctGroupArray[sp].speciesParams[samplesize_id] * samplenums[chrt][samplecatch_id]));

						// printf("samplen2 = %d, FunctGroupArray[sp].speciesParams[samplesize_id] = %d, samplenums[chrt][samplecatch_id] = %e \n", samplen2, FunctGroupArray[sp].speciesParams[samplesize_id], samplenums[chrt][samplecatch_id]);


						if (!samplen2 && (samplen1 > 0))
							samplen2 = 1;

						if (samplen1 < samplen2)
							nsample = samplen1;
						else
							nsample = samplen2;
						i = 0;
						while (nsample && i <= nsample) {
							wgt = Add_Error(flagverts, raw, k_avgweight, k_varweight);
							lngth = GetLength(wgt, sp);
							SortLengthWeight(bm, 0, 1, sizecatchnums_id, z, sp, fishery_id, lngth, 1, wgt, cmaxsize, sample_id, &ltc, ofp);
							i++;
						}

						/* Discards */
						sample = samplenums[chrt][samplediscard_id] * totn[samplediscard_id];
						samplen1 = (int) (ceil(sample));
						samplen2 = (int) floor(ROUNDGUARD + (FunctGroupArray[sp].speciesParams[samplesize_id] * samplenums[chrt][samplediscard_id]));

						//printf("samplen2 = %d, FunctGroupArray[sp].speciesParams[samplesize_id] = %d, samplenums[chrt][samplediscard_id] = %e \n", samplen2, FunctGroupArray[sp].speciesParams[samplesize_id], samplenums[chrt][samplediscard_id]);

						if (!samplen2 && (samplen1 > 0))
							samplen2 = 1;

						if (samplen1 < samplen2)
							nsample = samplen1;
						else
							nsample = samplen2;
						i = 0;
						while (nsample && i <= nsample) {
							wgt = Add_Error(flagverts, raw, k_avgweight, k_varweight);
							lngth = GetLength(wgt, sp);
							SortLengthWeight(bm, 0, 1, sizediscardnums_id, z, sp, fishery_id, lngth, 1, wgt, cmaxsize, sample_id, &ltc, ofp);
							i++;

						}

						if (bm->sample_now) {
							/* Production by mammals */
							raw = biolVERTinfo[bprod_id][sp][chrt][b];
							sample = Add_Error(flagprod, raw, k_avgprodn, k_varprodn);
							stockinfo[sprod_id][sp][z][sample_id] += sample * samplearea[bb] * ceil(biolVERTinfo[bstocknums_id][sp][chrt][b]) / (vol + TINY);

							/* Consumption by mammals */
							raw = biolVERTinfo[beat_id][sp][chrt][b];
							sample = Add_Error(flageat, raw, k_avgeat, k_vareat);
							stockinfo[seat_id][sp][z][sample_id] += sample * samplearea[bb];
						}
					}
				}
			}
		}
	}

	if (verbose)
		fprintf(stderr, "Update mammal stock and individ arrays\n");

	/* Correct biomass and producrion estimates for number of samples taken in the year */
	if (bm->annual_sample == numsteps) {
		/* Scaling size structure per zone so it sums to one - only do this annually (i.e. once sampling complete) */
		for (z = 0; z < bm->nfzones; z++) {
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE) {
					if (FunctGroupArray[sp].speciesParams[ismammal_id] > 0) {
						for (i = 0; i < bm->K_num_size; i++)
							for (j = 1; j < 4; j++)
								totnums[j][sp][z] += sizebins[j][sp][z][i][0][sample_id];
					}
				}
			}
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE) {
					if (FunctGroupArray[sp].speciesParams[ismammal_id] > 0) {
						for (i = 0; i < bm->K_num_size; i++) {
							/* Size distribution */
							individVERTinfo[istocknums_id][i][sp][z][sample_id] = sizebins[sizestocknums_id][sp][z][i][0][sample_id]
									/ (totnums[totstocknums_id][sp][z] + TINY);

							/* Average weight of individual in that size bin */
							individVERTinfo[iweight_id][i][sp][z][sample_id] = sizebins[sizeweight_id][sp][z][i][0][sample_id]
									/ (totnums[totstocknums_id][sp][z] + totnums[totcatchnums_id][sp][z] + totnums[totdiscardnums_id][sp][z] + TINY);

							/* Biomass */
							individVERTinfo[ibiomass_id][i][sp][z][sample_id] = stockinfo[sstocknums_id][sp][z][sample_id]
									* individVERTinfo[istocknums_id][i][sp][z][sample_id] * individVERTinfo[iweight_id][i][sp][z][sample_id];

							/* Stock biomass */
							stockinfo[sbiomass_id][sp][z][sample_id] += individVERTinfo[ibiomass_id][i][sp][z][sample_id];

							/* Size distribution of catch */
							individVERTinfo[icatchnums_id][i][sp][z][sample_id] = sizebins[sizecatchnums_id][sp][z][i][0][sample_id]
									/ (totnums[totcatchnums_id][sp][z] + TINY);

							/* Size distribution of discards */
							individVERTinfo[idiscards_id][i][sp][z][sample_id] = sizebins[sizediscardnums_id][sp][z][i][0][sample_id]
									/ (totnums[totdiscardnums_id][sp][z] + TINY);

							/* Age-length keys */
							sum = 0.0;
							for (j = 0; j < bm->maxage; j++) {
								agelengthkey[i][j][sp][z][sample_id] = agebins[sp][z][j][i][sample_id];
								/* Normalise so each length bin adds up to one across the ages */
								sum += agelengthkey[i][j][sp][z][sample_id];
							}
							for (j = 0; j < bm->maxage; j++)
								agelengthkey[i][j][sp][z][sample_id] /= (sum + TINY);
						}

					}
				}
			}
		}
	}
	return;
}
/**
 *  Sums over the sample timestep so you have total fisheries catch (etc) for the period
 *  as the collected records */
void FisheriesRecords(MSEBoxModel *bm, FILE *ofp) {
	int b = 0, i = 0, k = 0, z = 0, samplen1 = 0, samplen2 = 0, chrt = 0, j = 0, bb = 0, nsample = 0, sp = 0, fishery_id = 0, flagspeffortmodel, nf = 0, ltc =
			0, ij = 0;
	FPTYPE raw = 0, sample = 0, rawwgt = 0, wgt = 0, lngth = 0, correct_size = 0;
	int cmaxsize = bm->K_num_size - 1;

	int Yr = (int) floor(ROUNDGUARD + ((bm->dayt - bm->tassessstart) / 365.0));

	// printf("Yr = %d\n", Yr);
	if (verbose) {
		fprintf(stderr, "Sampling fisheries data\n");
		fprintf(ofp, "Sampling fisheries data\n");
	}

	/* Reset the totals to zero */
	if (bm->annual_sample == 1) {
		for (b = 0; b < bm->nbox; b++) {
			for (i = 0; i < bm->K_num_tot_sp; i++) {
				if (FunctGroupArray[i].isImpacted == TRUE) {
					for (sp = 0; sp < bm->K_num_fisheries; sp++) {
						for (k = 0; k < 3; k++)
							fishery[k][sp][i][b][sample_id] = 0.0;
					}
				}
			}
		}
	}

	/* Assuming the following data structure
	 fishery[0][group][b] = catch of XX
	 fishery[1][group][b] = effort on XX
	 fishery[2][group][b] = discards of XX

	 Get totals since last sample period (e.g. sum over the year).
	 Note: Do NOT * bm->boxes[b].area here as already done in original operating model.

	 Collect annual fisheries data
	 */
	if (bm->annual_sample == numsteps) {
		for (b = 0; b < bm->nbox; b++) {
			if (bm->boxes[b].type != BOUNDARY) {
				/* Collect data for target groups */
				for (k = 0; k < bm->K_num_tot_sp; k++) {
					/* fished groups that are not bird or mammals */
					if (FunctGroupArray[sp].isFished == TRUE && FunctGroupArray[sp].speciesParams[isbird_id] < 1
							&& FunctGroupArray[sp].speciesParams[ismammal_id] < 1) {
						for (nf = 0; nf < bm->K_num_fisheries; nf++) {

							/* Assign values */
							flagspeffortmodel = (int) (bm->FISHERYprms[nf][flageffortmodel_id]);
							if ((flagspeffortmodel != rec_effort) && (flagspeffortmodel != rec_econ_model)) {
								/* Only collect states for commerical fisheries */

								for (ij = 0; ij < bm->boxes[b].nz; ij++)
									fishery[fcatch_id][nf][k][b][sample_id] += bm->CumCatch[k][nf][b][ij];
								fishery[feffort_id][nf][k][b][sample_id] += bm->CumEffort[nf][b];
								fishery[fdiscards_id][nf][k][b][sample_id] += bm->CumDiscards[k][nf][b];
							}
						}
					}
				}

				for (k = 0; k < bm->K_num_tot_sp; k++) {
					if (FunctGroupArray[k].isImpacted == TRUE) {
						/* Ignore the groups that are not birds and not mammals - these will have been accounted for above. */
						if (FunctGroupArray[sp].speciesParams[isbird_id] < 1 && FunctGroupArray[sp].speciesParams[ismammal_id] < 1)
							continue;

						/* Collect data for discard groups */

						//TODO: check with Beth if this should only collect states for commercial fisheries.
						for (nf = 0; nf < bm->K_num_fisheries; nf++) {
							/* Assign values */
							fishery[feffort_id][nf][k][b][sample_id] += bm->CumEffort[nf][b];
							fishery[fdiscards_id][nf][k][b][sample_id] += bm->CumDiscards[k][nf][b];
						}
					}
				}
				//
				//				for (k = 0; k < bm->K_num_impacted_sp; k++) {
				//					/* Check whether already done in loop above, if they have skip to next k */
				//					done_already = 0;
				//
				//					/* if its a bird or mammal then we won't have done it above */
				//					if (FunctGroupArray[sp].speciesParams[isbird_id] < 1 && FunctGroupArray[sp].speciesParams[ismammal_id] < 1)
				//						done_already = 1;
				//
				//					switch (k) {
				//					case FPL_id:
				//					case FPO_id:
				//					case FPS_id:
				//					case FVD_id:
				//					case FVV_id:
				//					case FVS_id:
				//					case FVB_id:
				//					case FVT_id:
				//					case FVO_id:
				//					case FMM_id:
				//					case FMN_id:
				//					case FBP_id:
				//					case FDD_id:
				//					case FDE_id:
				//					case FDS_id:
				//					case FDB_id:
				//					case FDC_id:
				//					case FDO_id:
				//					case FDF_id:
				//					case FDM_id:
				//					case FDP_id:
				//					case SHB_id:
				//					case SHD_id:
				//					case SHC_id:
				//					case SHP_id:
				//					case SHR_id:
				//					case SSK_id:
				//					case PIN_id:
				//					case WHB_id:
				//					case WHT_id:
				//						done_already = 1;
				//						break;
				//					case SB_id:
				//					case SP_id:
				//					case REP_id:
				//					case WDG_id:
				//					case WHS_id:
				//						done_already = 0;
				//						break;
				//					case CEPguild_id:
				//					case BFSguild_id:
				//					case BFFguild_id:
				//					case BFDguild_id:
				//					case BGguild_id:
				//					case PWNguild_id:
				//					case BMDguild_id:
				//					case BMLguild_id:
				//					case BMSguild_id:
				//					case ZLguild_id:
				//						done_already = 1;
				//						break;
				//					case BCguild_id:
				//					case MAguild_id:
				//					case ZGguild_id:
				//					case BDguild_id:
				//					case SGguild_id:
				//					case MBguild_id:
				//						done_already = 0;
				//						break;
				//					default:
				//						quit("No such species id defined (%d) - how did it get here in the indicator calculation?\n", k);
				//						break;
				//					}
				//
				//					if (done_already)
				//						continue;
				//
				//					/* Collect data for discard groups */
				//					for (nf = 0; nf < bm->K_num_fisheries; nf++) {
				//						/* Assign values */
				//						fishery[feffort_id][nf][k][b][sample_id] += bm->CumEffort[nf][b];
				//						fishery[fdiscards_id][nf][k][b][sample_id] += bm->CumDiscards[k][nf][b];
				//					}
				//				}
			}
		}

		/* Add error to the totals */
		for (b = 0; b < bm->nbox; b++) {

			if (bm->boxes[b].type != BOUNDARY) {
				z = bm->boxes[b].zone - 1;
				for (k = 0; k < bm->K_num_tot_sp; k++) {
					if (FunctGroupArray[k].isImpacted == TRUE) {
						for (nf = 0; nf < bm->K_num_fisheries; nf++) {
							raw = fishery[fcatch_id][nf][k][b][sample_id];
							sample = Add_Error(flagcatch, raw, k_avgcatch, k_varcatch);
							fishery[fcatch_id][nf][k][b][sample_id] = sample;
							raw = fishery[feffort_id][nf][k][b][sample_id];
							sample = Add_Error(flageffort, raw, k_avgeffort, k_vareffort);
							fishery[feffort_id][nf][k][b][sample_id] = sample;
							raw = fishery[fdiscards_id][nf][k][b][sample_id];
							sample = Add_Error(flagdiscrd, raw, k_avgtdiscrd, k_vartdiscrd);
							fishery[fdiscards_id][nf][k][b][sample_id] = sample;
						}
					}
				}

				/* Aggregate by zone */
				/* Invertebrates */
				for (k = 0; k < bm->K_num_tot_sp; k++) {
					if (FunctGroupArray[k].isVertebrate == FALSE && FunctGroupArray[k].isFished == FALSE) {

						for (nf = 0; nf < bm->K_num_fisheries; nf++) {
							invstockinfo[fcatch_id][k][z][sample_id] += fishery[fcatch_id][nf][k][b][sample_id];
							invstockinfo[feffort_id][k][z][sample_id] += fishery[feffort_id][nf][k][b][sample_id];
							invstockinfo[fdiscards_id][k][z][sample_id] += fishery[fdiscards_id][nf][k][b][sample_id];

							/* Collect assessment data */
							bm->EffortRecord[Yr][k][commerical_id] += fishery[feffort_id][nf][k][b][sample_id];
						}
					}
				}
				/* Vertebrates */
				for (k = 0; k < bm->K_num_tot_sp; k++) {
					if (FunctGroupArray[k].isVertebrate == TRUE) {
						for (nf = 0; nf < bm->K_num_fisheries; nf++) {
							stockinfo[stotcatch_id][k][z][sample_id] += fishery[fcatch_id][nf][k][b][sample_id];
							stockinfo[stoteffort_id][k][z][sample_id] += fishery[feffort_id][nf][k][b][sample_id];
							stockinfo[sdiscards_id][k][z][sample_id] += fishery[fdiscards_id][nf][k][b][sample_id];

							/* Collect assessment data */
							bm->EffortRecord[Yr][k][commerical_id] += fishery[feffort_id][nf][k][b][sample_id];
						}
					}
				}
			}
		}
	}

	/* Size based data */
	if (verbose)
		fprintf(stderr, "Sampling fisheries size data\n");

	/* Initialise the bins */
	if (bm->annual_sample == 1) {
		for (i = 0; i < bm->K_num_size; i++) {
			for (b = 0; b < bm->nfzones; b++) {
				for (k = 0; k < bm->K_num_tot_sp; k++) {
					if (FunctGroupArray[k].isVertebrate == TRUE) {
						for (j = 0; j < 5; j++) {
							sizebins[j][k][b][i][1][sample_id] = 0.0;
						}
					}
				}
			}
		}
	}

	for (bb = 0; bb < bm->nsbox; bb++) {
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;

		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE) {
				if ((FunctGroupArray[sp].speciesParams[isbird_id] < 1) && (FunctGroupArray[sp].speciesParams[ismammal_id] < 1)) {
					/* Determine subsample numbers */
					for (chrt = 0; chrt < 3; chrt++)
						totn[chrt] = 0.0;

					for (chrt = 0; chrt < bm->K_num_cohorts; chrt++) {
						/* Numbers in catch */
						raw = biolVERTinfo[bcatchnums_id][sp][chrt][b];
						sample = Add_Error(flagcount, raw, k_avgcobs, k_varcobs);
						samplenums[chrt][samplecatch_id] = ceil(sample);
						totn[samplecatch_id] += samplenums[chrt][samplecatch_id];

						/* Collect assessment data */
						bm->CatchRecord[Yr][sp][chrt][commerical_id] += sample;

						/* Numbers in discards */
						rawwgt = biolVERTinfo[bstruct_id][sp][chrt][b] + biolVERTinfo[bres_id][sp][chrt][b];
						raw = biolVERTinfo[bdiscards_id][sp][chrt][b] / (rawwgt + TINY);
						sample = Add_Error(flagcount, raw, k_avgcobs, k_varcobs);
						samplenums[chrt][samplediscard_id] = ceil(sample);
						totn[samplediscard_id] += samplenums[chrt][samplediscard_id];

						/* Collect assessment data */
						bm->CatchRecord[Yr][sp][chrt][commerical_id] += sample;
					}
					for (chrt = 0; chrt < bm->K_num_cohorts; chrt++) {
						for (k = samplecatch_id; k < samplediscard_id + 1; k++) {
							samplenums[chrt][k] /= (totn[k] + TINY);
						}
					}
					fishery_id = (int) (FunctGroupArray[sp].speciesParams[primary_fishery_id]);
					for (chrt = 0; chrt < bm->K_num_cohorts; chrt++) {
						if (verbose > 1)
							fprintf(stderr, "Box: %d Fisheries sampling %s cohort: %d\n", b, FunctGroupArray[sp].groupCode, chrt);

						rawwgt = biolVERTinfo[bstruct_id][sp][chrt][b] + biolVERTinfo[bres_id][sp][chrt][b];
						sample = samplenums[chrt][samplecatch_id] * totn[samplecatch_id];
						samplen1 = (int) (ceil(sample));
						samplen2 = (int) floor(ROUNDGUARD + (FunctGroupArray[sp].speciesParams[samplesize_id] * samplenums[chrt][samplecatch_id]));

						// printf("samplen2 = %d, FunctGroupArray[sp].speciesParams[samplesize_id] = %d, samplenums[chrt][samplecatch_id] = %e \n", samplen2, FunctGroupArray[sp].speciesParams[samplesize_id], samplenums[chrt][samplecatch_id]);


						if (!samplen2 && (samplen1 > 0))
							samplen2 = 1;

						if (samplen1 < samplen2)
							nsample = samplen1;
						else
							nsample = samplen2;
						i = 0;

						while (nsample && i <= nsample) {
							wgt = Add_Error(flagverts, rawwgt, k_avgweight, k_varweight);
							lngth = GetLength(wgt, sp);
							SortLengthWeight(bm, 1, 1, sizecatchnums_id, z, sp, fishery_id, lngth, 1, wgt, cmaxsize, sample_id, &ltc, ofp);

							/* Condition */
							if (bm->sample_now) {
								rawwgt = biolVERTinfo[bres_id][sp][chrt][b];
								sample = Add_Error(flagverts, rawwgt, k_avgweight, k_varweight);
								individVERTinfo[icondn_id][ltc][sp][z][sample_id] += (sample / (wgt + TINY)) * samplearea[bb] / (nsample + TINY);
							}

							i++;
						}

						sample = samplenums[chrt][samplediscard_id] * totn[samplediscard_id];
						samplen1 = (int) (ceil(sample));
						samplen2 = (int) floor(ROUNDGUARD + (FunctGroupArray[sp].speciesParams[samplesize_id] * samplenums[chrt][samplediscard_id]));

						if (!samplen2 && (samplen1 > 0))
							samplen2 = 1;

						if (samplen1 < samplen2)
							nsample = samplen1;
						else
							nsample = samplen2;
						i = 0;
						while (nsample && i <= nsample) {
							wgt = Add_Error(flagverts, rawwgt, k_avgweight, k_varweight);
							lngth = GetLength(wgt, sp);
							SortLengthWeight(bm, 1, 1, sizediscardnums_id, z, sp, fishery_id, lngth, 1, wgt, cmaxsize, sample_id, &ltc, ofp);
							i++;
						}
					}
				}
			}
		}
	}

	if (verbose)
		fprintf(stderr, "Update fish stock and individ arrays\n");

	/* Scaling size structure per zone so it sums to one - only do this annually (i.e. once sampling complete) */
	if (bm->annual_sample == numsteps) {
		for (z = 0; z < bm->nfzones; z++) {
			for (i = 0; i < bm->K_num_size; i++) {
				for (b = 0; b < bm->K_num_tot_sp; b++) {
					if (FunctGroupArray[sp].isVertebrate == TRUE) {
						if ((FunctGroupArray[b].speciesParams[isbird_id] < 1) && (FunctGroupArray[b].speciesParams[ismammal_id] < 1)) {
							for (j = 2; j < 4; j++)
								totnums[j][b][z] += sizebins[j][b][z][i][1][sample_id];
						}
					}
				}
			}
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE) {
					if (FunctGroupArray[sp].speciesParams[isbird_id] < 1) {
						for (i = 0; i < bm->K_num_size; i++) {
							if (FunctGroupArray[b].speciesParams[ismammal_id] < 1) {
								/* Store fish info */
								/* In case never get a fisheries independent estimate for this use
								 caught and discarded fish to give an average weight of individual
								 in that size bin, this value will be replaced by a fisheries
								 independent one if it is collected */
								individVERTinfo[iweight_id][i][sp][z][sample_id] = sizebins[sizeweight_id][sp][z][i][1][sample_id]
										/ (sizebins[sizecatchnums_id][sp][z][i][1][sample_id] + sizebins[sizediscardnums_id][sp][z][i][1][sample_id] + TINY);

								/* Size distribution of catch */
								individVERTinfo[icatchnums_id][i][sp][z][sample_id] = sizebins[sizecatchnums_id][sp][z][i][1][sample_id]
										/ (totnums[totcatchnums_id][sp][z] + TINY);

								/* Size distribution of discards */
								individVERTinfo[idiscards_id][i][sp][z][sample_id] = sizebins[sizediscardnums_id][sp][z][i][1][sample_id]
										/ (totnums[totdiscardnums_id][sp][z] + TINY);
							} else {
								/* Store mammal bycatch info */
								/* Total number of mammals caught */
								stockinfo[scatchnums_id][sp][z][sample_id] += stockinfo[stotcatch_id][sp][z][sample_id]
										* individVERTinfo[icatchnums_id][i][sp][z][sample_id] / (individVERTinfo[iweight_id][i][sp][z][sample_id] + TINY);

								/* Total number of mammals in discards */
								stockinfo[sdiscardnums_id][sp][z][sample_id] += stockinfo[sdiscards_id][sp][z][sample_id]
										* individVERTinfo[idiscards_id][i][sp][z][sample_id] / (individVERTinfo[iweight_id][i][sp][z][sample_id] + TINY);
							}
						}
					} else {
						for (i = 0; i < 3; i++) {
							/* Total number of seabirds caught */
							stockinfo[scatchnums_id][sp][z][sample_id] += stockinfo[stotcatch_id][sp][z][sample_id]
									* individVERTinfo[icatchnums_id][i][sp][z][sample_id] / (individVERTinfo[iweight_id][i][sp][z][sample_id] + TINY);

							/* Total number of seabirds in discards */
							stockinfo[sdiscardnums_id][sp][z][sample_id] += stockinfo[sdiscards_id][sp][z][sample_id]
									* individVERTinfo[idiscards_id][i][sp][z][sample_id] / (individVERTinfo[iweight_id][i][sp][z][sample_id] + TINY);
						}
					}
				}
			}
		}

		/* Correct invertebrate estimates for number of samples in the year */
		correct_size = numsteps;
		for (z = 0; z < bm->nfzones; z++) {
			for (sp = 0; sp < bm->K_num_invfished; sp++) {
				for (j = 0; j < (fdiscards_id + 1); j++) {
					invstockinfo[j][sp][z][sample_id] /= correct_size;
				}
			}
		}
	}
	return;
}

/* Fisheries independent sampling and also estimates of biomass etc based on catch */
void FishEstimates(MSEBoxModel *bm, FILE *ofp) {
	int chrt = 0, z = 0, b = 0, bb = 0, i = 0, j = 0, k = 0, samplen1 = 0, samplen2 = 0, nsample = 0, sp = 0, diffdz = 0, nzk = 0, relk = 0, ltc = 0, cage = 0,
			matage = 0, fishery_id = 0, sp_AgeClassSize = 0, stock_id = 0, ai = 0;
	FPTYPE rawn = 0, sample = 0, rawwgt = 0, q = 0, lngth = 0, avail = 0, bioms = 0, wgt = 0, rawlngth = 0, vol = 0, raw = 0, sum = 0, step1 = 0, eaten = 0,
			min = 0, raw1 = 0, raw2 = 0, contrib1 = 0, contrib2 = 0, correct_size = 0;

	int cmaxage = bm->maxage - 1;
	int cmaxsize = bm->K_num_size - 1;

	int Yr = (int) floor(ROUNDGUARD + ((bm->dayt - bm->tassessstart) / 365.0));

	//printf("Yr = %d\n", Yr);

	if (verbose)
		fprintf(stderr, "Sampling fisheries independent data\n");

	/* Initialise the bins */
	if (bm->annual_sample == 1) {
		for (i = 0; i < bm->K_num_size; i++)
			for (b = 0; b < bm->nfzones; b++)
				for (k = 0; k < bm->K_num_tot_sp; k++) {
					if (FunctGroupArray[k].isVertebrate == TRUE) {
						if ((FunctGroupArray[k].speciesParams[isbird_id] < 1) && (FunctGroupArray[k].speciesParams[ismammal_id] < 1)) {
							for (j = 0; j < 2; j++)
								sizebins[j][k][b][i][0][sample_id] = 0.0;
						}
					}
				}

		for (k = 0; k < bm->K_num_tot_sp; k++) {
			if (FunctGroupArray[k].isVertebrate == TRUE) {
				if ((FunctGroupArray[k].speciesParams[isbird_id] < 1) && (FunctGroupArray[k].speciesParams[ismammal_id] < 1)) {
					for (b = 0; b < bm->nfzones; b++)
						for (j = 0; j < bm->maxage; j++)
							for (i = 0; i < bm->K_num_size; i++)
								agebins[k][b][j][i][sample_id] = 0.0;
				}
			}
		}

		for (j = 0; j < bm->nfzones; j++)
			for (b = 0; b < bm->K_num_tot_sp; b++) {
				if (FunctGroupArray[b].isVertebrate == TRUE) {

					if ((FunctGroupArray[b].speciesParams[isbird_id] < 1) && (FunctGroupArray[b].speciesParams[ismammal_id] < 1)) {
						biom[b][j][sample_id] = 0.0;
					}
				}
			}

		for (i = 0; i < bm->K_num_tot_sp; i++) {
			if (FunctGroupArray[i].isVertebrate == TRUE) {
				if ((FunctGroupArray[i].speciesParams[isbird_id] < 1) && (FunctGroupArray[i].speciesParams[ismammal_id] < 1)) {
					for (z = 0; z < bm->nfzones; z++)
						for (j = 0; j < bm->K_num_size; j++)
							nsq[i][z][j][sample_id] = 0;
				}
			}
		}
	}

	/* Get pop ratios */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			for (z = 0; z < bm->nfzones; z++)
				checkedz[z] = 0;

			sp_AgeClassSize = (int) (FunctGroupArray[sp].speciesParams[AgeClassSize_id]);
			for (bb = 0; bb < bm->nsbox; bb++) {
				b = bm->nsboxes[bb];
				z = bm->boxes[b].zone - 1;

				if (!checkedz[z]) {
					/* If not already done this zone find current
					 fine scale age distribution within each cohort
					 */
					diffdz = bm->wcnz - bm->boxes[b].nz;
					for (nzk = 0; nzk < bm->boxes[b].nz; nzk++) {
						if (!checkedz[z]) {
							/* Determine relative depth */
							relk = nzk + diffdz;
							stock_id = getCurrentStockID(bm, sp, b, relk);

							for (chrt = 0; chrt < bm->K_num_cohorts; chrt++) {
								for (ai = 0; ai < sp_AgeClassSize; ai++) {
									zoneVERTpopratio[sp][chrt][ai][z] = bm->tempVERTpopratio[stock_id][sp][chrt][ai];
								}
							}
							checkedz[z] = 1;
						}
					}
				}
			}
		}
	}

	for (bb = 0; bb < bm->nsbox; bb++) {
		b = bm->nsboxes[bb];
		z = bm->boxes[b].zone - 1;
		vol = phys[vol_id][b];

		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE) {
				if ((FunctGroupArray[sp].speciesParams[isbird_id] < 1) && (FunctGroupArray[sp].speciesParams[ismammal_id] < 1)) {
					fishery_id = (int) (FunctGroupArray[sp].speciesParams[primary_fishery_id]);
					/* Determine subsample numbers */
					for (chrt = 0; chrt < 3; chrt++)
						totn[chrt] = 0.0;

					for (chrt = 0; chrt < bm->K_num_cohorts; chrt++) {
						rawn = biolVERTinfo[bstocknums_id][sp][chrt][b];
						sample = Add_Error(flagcount, rawn, k_avgcount, k_varcount);
						samplenums[chrt][samplestock_id] = ceil(sample);
						totn[samplestock_id] += samplenums[chrt][samplestock_id];

						/* Collect assessment data */
						bm->CatchRecord[Yr][sp][chrt][survey_id] += sample;

					}
					for (chrt = 0; chrt < bm->K_num_cohorts; chrt++)
						samplenums[chrt][samplestock_id] /= (totn[samplestock_id] + TINY);

					for (chrt = 0; chrt < bm->K_num_cohorts; chrt++) {
						if (verbose > 1)
							fprintf(stderr, "Box: %d Independ sampling of %s cohort: %d\n", b, FunctGroupArray[sp].groupCode, chrt);

						rawwgt = biolVERTinfo[bstruct_id][sp][chrt][b] + biolVERTinfo[bres_id][sp][chrt][b];
						rawlngth = GetLength(rawwgt, sp);
						avail = aprm[sp][fishery_id];
						q = Selectivity(rawlngth, fishery_id, avail, 0, ofp);
						sample = samplenums[chrt][samplestock_id] * totn[samplestock_id];
						bioms = sample * q * rawwgt;
						biom[sp][z][sample_id] += bioms;
						samplen1 = (int) ceil(sample * q);
						samplen2 = (int) floor(ROUNDGUARD + (FunctGroupArray[sp].speciesParams[samplesize_id] * samplenums[chrt][samplestock_id]));

						if (!samplen1 && (samplen2 > 0))
							samplen1 = 1;
						if (!samplen2 && (samplen1 > 0))
							samplen2 = 1;

						if (samplen1 < samplen2)
							nsample = samplen1;
						else
							nsample = samplen2;

						i = 0;

						while (nsample && i <= nsample) {
							wgt = Add_Error(flagverts, rawwgt, k_avgweight, k_varweight);
							lngth = GetLength(wgt, sp);
							SortLengthWeight(bm, 0, 1, sizestocknums_id, z, sp, fishery_id, lngth, 1, wgt, cmaxsize, sample_id, &ltc, ofp);
							cage = (int) (floor((chrt + drandom(0.0, 1.0)) * FunctGroupArray[sp].speciesParams[AgeClassSize_id] + 0.5));
							LengthAgeKey(z, sp, cmaxsize, lngth, cage, cmaxage, 1, sample_id);
							/* Get estimate of catchability */
							SortLengthWeight(bm, 0, 2, sizeselectnums_id, z, sp, fishery_id, lngth, 1, wgt, cmaxsize, sample_id, &ltc, ofp);
							i++;
						}

						if (bm->sample_now) {
							/* Production */
							raw = biolVERTinfo[bprod_id][sp][chrt][b];
							sample = Add_Error(flagprod, raw, k_avgprodn, k_varprodn);

							stockinfo[sprod_id][sp][z][sample_id] += sample * samplearea[bb] * ceil(biolVERTinfo[bstocknums_id][sp][chrt][b]) / (vol + TINY);

							/* Consumption */
							raw = biolVERTinfo[beat_id][sp][chrt][b];
							sample = Add_Error(flageat, raw, k_avgeat, k_vareat);
							stockinfo[seat_id][sp][z][sample_id] += sample * samplearea[bb];
						}
					}
				}
			}
		}
	}

	if (verbose)
		fprintf(stderr, "Update fish stock and individ arrays\n");

	/* Scaling size structure per zone so it sums to one - only do this annually (i.e. once sampling complete) */
	if (bm->annual_sample == numsteps) {
		for (z = 0; z < bm->nfzones; z++) {
			for (b = 0; b < bm->K_num_tot_sp; b++) {
				if (FunctGroupArray[b].isVertebrate == TRUE) {
					if ((FunctGroupArray[b].speciesParams[isbird_id] < 1) && (FunctGroupArray[b].speciesParams[ismammal_id] < 1)) {
						totnums[totstocknums_id][b][z] = 0.0;
						for (i = 0; i < bm->K_num_size; i++) {
							totnums[totstocknums_id][b][z] += sizebins[sizestocknums_id][b][z][i][0][sample_id];
						}
					}
				}
			}
			/* Assign final values */
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE) {
					if ((FunctGroupArray[sp].speciesParams[isbird_id] < 1.0) && (FunctGroupArray[sp].speciesParams[ismammal_id] < 1.0)) {
						/* Stock biomass */
						stockinfo[sbiomass_id][sp][z][sample_id] = biom[sp][z][sample_id] / 2.0;

						for (i = 0; i < bm->K_num_size; i++) {
							/* Catchability */
							individVERTinfo[iq_id][i][sp][z][sample_id] = sizebins[sizeselectnums_id][sp][z][i][0][sample_id] / (nsq[sp][z][i][sample_id]
									+ TINY);

							/* Size distribution of stock - correcting for selectivity */
							individVERTinfo[istocknums_id][i][sp][z][sample_id] = (sizebins[sizestocknums_id][sp][z][i][0][sample_id]
									/ (totnums[totstocknums_id][sp][z] + TINY)) / (individVERTinfo[iq_id][i][sp][z][sample_id] + TINY);

							fprintf(ofp, "Time: %e, %s-%d, z: %d, individVERTinfo: %e, sizebin; %e, totnums: %e, iq: %e\n", bm->dayt,
									FunctGroupArray[sp].groupCode, i, z, individVERTinfo[istocknums_id][i][sp][z][sample_id],
									sizebins[sizestocknums_id][sp][z][i][0][sample_id], totnums[totstocknums_id][sp][z],
									individVERTinfo[iq_id][i][sp][z][sample_id]);

							/* Average weight of individual in that size bin */
							step1 = sizebins[sizeweight_id][sp][z][i][0][sample_id] / (sizebins[sizestocknums_id][sp][z][i][0][sample_id] + TINY);
							if (step1 > 0)
								individVERTinfo[iweight_id][i][sp][z][sample_id] = step1;

							/* Numbers in the catch */
							stockinfo[scatchnums_id][sp][z][sample_id] += stockinfo[stotcatch_id][sp][z][sample_id]
									* individVERTinfo[icatchnums_id][i][sp][z][sample_id] / (individVERTinfo[iweight_id][i][sp][z][sample_id] + TINY);

							/* Numbers in the discards */
							stockinfo[sdiscardnums_id][sp][z][sample_id] += stockinfo[sdiscards_id][sp][z][sample_id]
									* individVERTinfo[idiscards_id][i][sp][z][sample_id] / (individVERTinfo[iweight_id][i][sp][z][sample_id] + TINY);

							/* Age-length keys */
							sum = 0.0;
							for (j = 0; j < bm->maxage; j++) {
								agelengthkey[i][j][sp][z][sample_id] = agebins[sp][z][j][i][sample_id];
								/* Normalise so each length bin adds up to one across the ages */
								sum += agelengthkey[i][j][sp][z][sample_id];
							}
							for (j = 0; j < bm->maxage; j++)
								agelengthkey[i][j][sp][z][sample_id] /= (sum + TINY);
						}

						/* Reset total numbers */
						totnums[totstocknums_id][sp][z] = 0.0;
						for (i = 0; i < bm->K_num_size; i++) {
							totnums[totstocknums_id][sp][z] += individVERTinfo[istocknums_id][i][sp][z][sample_id];
						}

						/* Rescale size distribution so it sums to one */
						for (i = 0; i < bm->K_num_size; i++) {
							individVERTinfo[istocknums_id][i][sp][z][sample_id] = individVERTinfo[istocknums_id][i][sp][z][sample_id]
									/ (totnums[totstocknums_id][sp][z] + TINY);

							fprintf(ofp, "Time: %e %s-%d new individVERT: %e (totnums: %e)\n", bm->dayt, FunctGroupArray[sp].groupCode, i,
									individVERTinfo[istocknums_id][i][sp][z][sample_id], totnums[totstocknums_id][sp][z]);

							/* Do stuff that was dependent on rescaled size distribution */
							/* Biomass per size bin - corrected for selectivity */
							individVERTinfo[ibiomass_id][i][sp][z][sample_id] = stockinfo[sbiomass_id][sp][z][sample_id]
									* individVERTinfo[istocknums_id][i][sp][z][sample_id];

							/* Numbers in the stock - corrected for selectivity */
							stockinfo[sstocknums_id][sp][z][sample_id] += stockinfo[sbiomass_id][sp][z][sample_id]
									* individVERTinfo[istocknums_id][i][sp][z][sample_id] / (individVERTinfo[iweight_id][i][sp][z][sample_id] + TINY);
						}

						fprintf(ofp, "Time: %e %s-%d z: %d, stocknums: %e, stockinfo: %e, individVERT: %e, individWGT: %e\n", bm->dayt,
								FunctGroupArray[sp].groupCode, i, z, stockinfo[sstocknums_id][sp][z][sample_id], stockinfo[sbiomass_id][sp][z][sample_id],
								individVERTinfo[istocknums_id][i][sp][z][sample_id], individVERTinfo[iweight_id][i][sp][z][sample_id]);

					}
				}
			}
		}

		/* Calculate minimum consumption and population make-up for vertebrates */
		for (z = 0; z < bm->nfzones; z++) {
			min = MAXDOUBLE;
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE) {
					if (FunctGroupArray[sp].speciesParams[isbird_id] < 1) {
						/* Initialise */
						raw1 = 0.0;
						raw2 = 0.0;

						/* Get data */
						/* Note: Using year classes so use agemat * age classsize */
						matage = (int) (FunctGroupArray[sp].speciesParams[age_mat_id] * FunctGroupArray[sp].speciesParams[AgeClassSize_id]);
						if (matage > bm->maxage)
							matage = bm->maxage;
						for (chrt = 0; chrt < matage; chrt++) {
							for (i = 0; i < bm->K_num_size; i++) {
								contrib1 = individVERTinfo[istocknums_id][i][sp][z][sample_id] * agelengthkey[i][chrt][sp][z][sample_id];
								raw1 += contrib1;
								contrib2 = individVERTinfo[icatchnums_id][i][sp][z][sample_id] * agelengthkey[i][chrt][sp][z][sample_id];
								raw2 += contrib2;
							}
						}
						/* Percentage of the stock that are juveniles */
						pop_fraction[0][sp][z] = max(0, raw1);
						/* Percentage of the catch that are juveniles */
						pop_fraction[1][sp][z] = max(0, raw2);
						/* Minimum consumption - test juveniles then adult population components */
						eaten = stockinfo[seat_id][sp][z][sample_id] * raw1;
						if ((eaten > 0.0) && (eaten < min))
							min = eaten;
						raw = 1.0 - pop_fraction[0][sp][z];
						eaten = stockinfo[seat_id][sp][z][sample_id] * raw;
						if ((eaten > 0.0) && (eaten < min))
							min = eaten;
					} else {
						/* Birds */
						if ((stockinfo[seat_id][sp][z][sample_id] > 0.0) && (stockinfo[seat_id][sp][z][sample_id] < min))
							min = stockinfo[seat_id][sp][z][sample_id];
					}
				}
			}
			/* Store result for the zone */
			if (min < mineat[z][sample_id])
				mineat[z][sample_id] = min;

			if (verbose > 2) {
				fprintf(ofp, "mineat[%d]: %e\n", z, mineat[z][sample_id]);
				for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
					if (FunctGroupArray[sp].isVertebrate == TRUE) {
						fprintf(ofp, "stockinfo[sbiomass_id][%s][%d]: %e\n", FunctGroupArray[sp].groupCode, z, stockinfo[sbiomass_id][sp][z][sample_id]);
						fprintf(ofp, "stockinfo[sstocknums_id][%s][%d]: %e\n", FunctGroupArray[sp].groupCode, z, stockinfo[sstocknums_id][sp][z][sample_id]);
						fprintf(ofp, "stockinfo[scatchnums_id][%s][%d]: %e\n", FunctGroupArray[sp].groupCode, z, stockinfo[scatchnums_id][sp][z][sample_id]);
						fprintf(ofp, "stockinfo[sprod_id][%s][%d]: %e\n", FunctGroupArray[sp].groupCode, z, stockinfo[sprod_id][sp][z][sample_id]);
						fprintf(ofp, "stockinfo[seat_id][%s][%d]: %e\n", FunctGroupArray[sp].groupCode, z, stockinfo[seat_id][sp][z][sample_id]);
						fprintf(ofp, "stockinfo[sdiscardnums_id][%s][%d]: %e\n", FunctGroupArray[sp].groupCode, z, stockinfo[sdiscardnums_id][sp][z][sample_id]);
						fprintf(ofp, "stockinfo[stotcatch_id][%s][%d]: %e\n", FunctGroupArray[sp].groupCode, z, stockinfo[stotcatch_id][sp][z][sample_id]);
						fprintf(ofp, "stockinfo[stoteffort_id][%s][%d]: %e\n", FunctGroupArray[sp].groupCode, z, stockinfo[stoteffort_id][sp][z][sample_id]);
						fprintf(ofp, "stockinfo[sdiscards_id][%s][%d]: %e\n", FunctGroupArray[sp].groupCode, z, stockinfo[sdiscards_id][sp][z][sample_id]);
						fprintf(ofp, "stockinfo[ssizemat_id][%s][%d]: %e\n", FunctGroupArray[sp].groupCode, z, stockinfo[ssizemat_id][sp][z][sample_id]);
						fprintf(ofp, "stockinfo[scondn_id][%s][%d]: %e\n", FunctGroupArray[sp].groupCode, z, stockinfo[scondn_id][sp][z][sample_id]);
					}
				}

				for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
					if (FunctGroupArray[sp].isVertebrate == TRUE) {
						for (j = 0; j < bm->K_num_size; j++) {
							fprintf(ofp, "individVERTinfo[iweight_id][%d][%s][%d]: %e\n", j, FunctGroupArray[sp].groupCode, z,
									individVERTinfo[iweight_id][j][sp][z][sample_id]);
							fprintf(ofp, "individVERTinfo[istocknums_id][%d][%s][%d]: %e\n", j, FunctGroupArray[sp].groupCode, z,
									individVERTinfo[istocknums_id][j][sp][z][sample_id]);
							fprintf(ofp, "individVERTinfo[icatchnums_id][%d][%s][%d]: %e\n", j, FunctGroupArray[sp].groupCode, z,
									individVERTinfo[icatchnums_id][j][sp][z][sample_id]);
							fprintf(ofp, "individVERTinfo[ibiomass_id][%d][%s][%d]: %e\n", j, FunctGroupArray[sp].groupCode, z,
									individVERTinfo[ibiomass_id][j][sp][z][sample_id]);
							fprintf(ofp, "individVERTinfo[idiscards_id][%d][%s][%d]: %e\n", j, FunctGroupArray[sp].groupCode, z,
									individVERTinfo[idiscards_id][j][sp][z][sample_id]);
							fprintf(ofp, "individVERTinfo[iq_id][%d][%s][%d]: %e\n", j, FunctGroupArray[sp].groupCode, z,
									individVERTinfo[iq_id][j][sp][z][sample_id]);
							fprintf(ofp, "individVERTinfo[icondn_id][%d][%s][%d]: %e\n", j, FunctGroupArray[sp].groupCode, z,
									individVERTinfo[icondn_id][j][sp][z][sample_id]);

						}
					}
				}
			}
		}

		/* Correct vertebrate estimates for number of samples in the year (including charismatics) */
		correct_size = numsteps;
		for (z = 0; z < bm->nfzones; z++) {
			for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
				if (FunctGroupArray[sp].isVertebrate == TRUE) {
					for (j = 0; j < (sdiscards_id + 1); j++) { // As sizemat and scondn calculated as indicators
						stockinfo[j][sp][z][sample_id] /= correct_size;
					}
				}
			}
			for (sp = 0; sp < bm->K_num_charis; sp++) {
				oldbaby[sp][z][sample_id] /= correct_size;
			}
		}
	}

	return;
}

/* Sorting animals into size bins
 If flag set = 0 then want length only
 flag = 1 want weight of the fish as well as the length
 flag = 2 want selectivity estimate for fish that size

 Also returns the size class the animal was sorted into so that condition factors can be stored
 for that animal in the entries for that size class
 */
void SortLengthWeight(MSEBoxModel *bm, int casetype, int flag, int ni, int z, int i, int fishery_id, FPTYPE l, FPTYPE num, FPTYPE w, int ci, int id,
		int *lengthclass, FILE *ofp)

{
	int chk = 0, k = 0;
	double val = 0, q = 0;

	while ((chk == 0) && (k < ci)) {
		val = FunctGroupArray[i].speciesParams[allometic_bin_start_id] + FunctGroupArray[i].speciesParams[allometic_bin_size_id] * (k + 1);
		if (l <= val) {
			switch (flag) {
			case 0:
				sizebins[ni][i][z][k][casetype][id] += num;

				//if(i == FPL_id)
				//	fprintf(ofp,"Time: %e, adding %e to %s, sizebins[%d][%s][%d][%d][%d][%d]: %e\n", bm->dayt, num, bm->spNAME[i], ni, bm->spNAME[i], z, k, casetype, id, sizebins[ni][i][z][k][casetype][id]);
				break;
			case 1:
				sizebins[sizeweight_id][i][z][k][casetype][id] += w * num;
				sizebins[ni][i][z][k][casetype][id] += num;

				//if(i == FPL_id)
				//	fprintf(ofp,"Time: %e, adding %e to %s, sizebins[%d][%s][%d][%d][%d][%d]: %e\n", bm->dayt, num, bm->spNAME[i], ni, bm->spNAME[i], z, k, casetype, id, sizebins[ni][i][z][k][casetype][id]);
				break;
			case 2:
				q = Selectivity(l, fishery_id, 1, 1, ofp);
				sizebins[sizeselectnums_id][i][z][k][casetype][id] += q;
				nsq[i][z][k][id]++;
				break;
			default:
				quit("flag for SortLengthWeight, must be 0, 1 or 2\n");
				break;
			}

			chk = 1;
			/* Return index of the size bin the animal was sorted into */
			*lengthclass = k;
		}
		k++;
	}
	if (chk == 0) {
		switch (flag) {
		case 0:
			sizebins[ni][i][z][ci][casetype][id] += num;

			//if(i == FPL_id)
			//	fprintf(ofp,"Time: %e, adding %e to %s, sizebins[%d][%s][%d][%d][%d][%d]: %e\n", bm->dayt, num, bm->spNAME[i], ni, bm->spNAME[i], z, k, casetype, id, sizebins[ni][i][z][k][casetype][id]);
			break;
		case 1:
			sizebins[sizeweight_id][i][z][ci][casetype][id] += w * num;
			sizebins[ni][i][z][ci][casetype][id] += num;

			//if(i == FPL_id)
			//	fprintf(ofp,"Time: %e, adding %e to %s, sizebins[%d][%s][%d][%d][%d][%d]: %e\n", bm->dayt, num, bm->spNAME[i], ni, bm->spNAME[i], z, k, casetype, id, sizebins[ni][i][z][k][casetype][id]);
			break;
		case 2:
			q = Selectivity(l, fishery_id, 1, 1, ofp);
			sizebins[sizeselectnums_id][i][z][ci][casetype][id] += q;
			nsq[i][z][ci][id]++;
			break;
		default:
			quit("flag for SortLengthWeight, must be 0, 1 or 2\n");
			break;
		}
		/* Return index of the size bin the animal was sorted into */
		*lengthclass = ci;
	}
}

void LengthAgeKey(int z, int i, int ni, FPTYPE l, int c, int cmax, FPTYPE n, int id)
/* Age sampled fish and create age length key */
{
	int chk = 0, k = 0, samplec = 0;
	FPTYPE val = 0, sample = 0;

	sample = Add_Error(flagage, c, k_avgage, k_varage);
	samplec = (int) (sample);
	if (samplec > cmax)
		samplec = cmax;

	while ((chk == 0) && (k < ni)) {
		val = FunctGroupArray[i].speciesParams[allometic_bin_start_id] + FunctGroupArray[i].speciesParams[allometic_bin_size_id] * (k + 1);
		if (l <= val) {
			agebins[i][z][samplec][k][id] += n;
			chk = 1;
		}
		k++;
	}
	if (chk == 0) {
		agebins[i][z][samplec][ni][id] += n;
	}
}

FPTYPE Add_Error(int er_case, FPTYPE true_val, FPTYPE a, FPTYPE v) {
	FPTYPE rndnum = 0, ans = 0, step1 = 0, step2 = 0, step3 = 0;
	int idum;

	idum = -1;
	rndnum = drandom(0.0, 1.0);

	switch (er_case) {
	case uniform_err: /* Uniform */
		step1 = -a * true_val;
		step2 = a * true_val;
		ans = true_val + drandom(step1, step2);
		break;
	case normal_err: /* Normal */
		step1 = drandom(0.0, 1.0);
		step2 = drandom(0.0, 1.0);
		step3 = sqrt(-2.0 * log(step1)) * cos(2.0 * 3.1415926 * step2);
		ans = step3 * sqrt(v) + true_val * a;
		break;
	case lognorm_err: /* Lognormal - note - v/2 is the bias correction term
	 needed when generating lognorml by exponentiating a standard normal */
		step1 = drandom(0.0, 1.0);
		step2 = drandom(0.0, 1.0);
		step3 = sqrt(-2.0 * log(step1)) * cos(2.0 * 3.1415926 * step2);
		ans = exp(step3 * sqrt(v) - v / 2.0) * (true_val * a);
		break;
	default:
		quit("No such error case defined - how did it get here?\n");
		break;
	}

	return (ans);
}

FPTYPE GetLength(FPTYPE w, int sp) {
	FPTYPE ans = 0, wgt = 0, w_on_a = 0, lt = 0, bpow = 0;

	wgt = w * 5.7 * mg_2_g;
	w_on_a = wgt / FunctGroupArray[sp].speciesParams[allometic_li_a_id];
	bpow = (1.0 / (FunctGroupArray[sp].speciesParams[allometic_li_b_id] + TINY));
	lt = pow(w_on_a, bpow);
	ans = ceil(lt * 100.0);
	ans /= 100.0;

	return (ans);
}

FPTYPE GetWeight(FPTYPE l, int sp) {
	FPTYPE ans = 0, wgt = 0, bpow = 0;

	bpow = FunctGroupArray[sp].speciesParams[allometic_li_b_id];
	wgt = FunctGroupArray[sp].speciesParams[allometic_li_a_id] * pow(l, bpow);
	ans = wgt;

	return (ans);
}

FPTYPE Selectivity(FPTYPE li, int i, FPTYPE av, int err, FILE *ofp) {

	int q_curve;
	FPTYPE ans = 0, q_lsm = 0, q_sigma = 0, step1 = 0, step2 = 0, step3 = 0, raw = 0, sample = 0, bpow = 0, apow = 0;

	q_curve = (int) (qprm[2][i]);
	q_lsm = qprm[0][i];
	q_sigma = qprm[1][i];

	if (err) {
		if (flagcurve == 4)
			q_curve = q_curve;
		else {
			raw = q_curve;
			sample = Add_Error(flagcurve, raw, k_avgcurve, k_varcurve);
			q_curve = (int) (floor(sample + 0.5));
		}
		raw = q_lsm;
		q_lsm = Add_Error(flagprms, raw, k_avgprms, k_varprms);
		raw = q_sigma;
		q_sigma = Add_Error(flagprms, raw, k_avgprms, k_varprms);
	}

	switch (q_curve) {
	case const_q: /* Constant proportion of age class */
		ans = q_lsm;
		break;
	case logistic_q: /* Dynamic so selectivity based on size, logistic */
		ans = 1.0 / (1.0 + exp(-q_sigma * (li - q_lsm)));
		break;
	case normal_q: /* Dynamic so selectivity based on size, normal */
		step1 = li - q_lsm;
		step2 = -(step1 * step1) / (2.0 * q_sigma * q_sigma + TINY);
		ans = exp(step2);
		break;
	case lognorm_q: /* Dynamic so selectivity based on size, lognormal */
		step1 = 1.0 / (q_sigma * sqrt(2.0 * 3.141592654) + TINY);
		step2 = (log(li) - q_lsm) * (log(li) - q_lsm);
		step3 = 2.0 * q_sigma * q_sigma + TINY;
		ans = step1 * exp(-step2 / step3);
		break;
	case gamma_q: /* Dynamic so selectivity based on size, gamma */
		step1 = q_lsm * q_lsm + 4.0 * q_sigma * q_sigma;
		step2 = ((sqrt(step1) - q_lsm) / 2.0) + TINY;
		apow = li / (q_lsm + TINY);
		bpow = q_lsm / step2;
		ans = pow(apow, bpow) * exp((q_lsm - li) / step2);
		break;
	default:
		quit("No such selectivtiy curve defined (%d) - how did it get here?\n", q_curve);
		break;
	}

	/* Put in sanity check */
	if (ans < 0.0)
		ans = 0.0;

	ans *= av;

	return (ans);
}
