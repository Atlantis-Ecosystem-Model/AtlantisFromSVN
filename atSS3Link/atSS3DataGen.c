#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <atSS3Util.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>
#include <atSS3LinkLib.h>

void GetCatch_n_DiscardData(MSEBoxModel *bm, int groupIndex, int iyr);
void GetFishCPUEData(MSEBoxModel *bm, int iyr, int groupIndex);
void GetFishLengthData(MSEBoxModel *bm, int groupIndex, int iyr);
void GetFishAgeData(MSEBoxModel *bm, int groupIndex, int iyr);

void FindAgeCatches(MSEBoxModel *bm, int itype, int iyr, int groupIndex, double ***tempcatch);
void GetLenProps(MSEBoxModel *bm, int id, int itype, int f, int r, int s, int iyr, double *lenprops, int groupIndex);
void GetAgeProps(MSEBoxModel *bm, int groupIndex, int id,int itype,int f,int r,int s,int iyr, double *ageprops);

/******************************************************************************
 *
 * Name:  GenData
 * Description:  generates the data for a given year
 *
 ******************************************************************************/
void GenData(MSEBoxModel *bm, int groupIndex, int yearIndex) {

	// find out which data to generate
	FindWhichData(bm, groupIndex, yearIndex);

	// fishery catch and discard data
	GetCatch_n_DiscardData(bm, groupIndex, yearIndex);

	// fishery CPUE data
	GetFishCPUEData(bm, groupIndex, yearIndex);

	// fishery length data
	GetFishLengthData(bm, groupIndex, yearIndex);

	// fishery age data
	GetFishAgeData(bm, groupIndex, yearIndex);

}

/******************************************************************************
 *
 * Name:  FindWhichData
 * Description: sets up flags for which data to generate in projection
 *
 ******************************************************************************/
void FindWhichData(MSEBoxModel *bm, int groupIndex, int iyr) {
	int f,r,it;
	double *sumcatch;
	double tcatch;
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]);
	int Nregions = (int)(bm->RBCestimation.RBCspeciesParam[groupIndex][NumRegions_id]);

	sumcatch = Util_Alloc_Init_1D_Double((int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

	// Find if need CPUE and discards
	tcatch = 0.0;
	for (f=0 ;f < Nfleets; f++) {
		for (r=0; r < Nregions; r++) {
			// CPUE to be stored for the current year? 1 = yes (possible if catch and effort exist and need CPUE data for the assessment)
			if((bm->RBCestimation.RBCspeciesArray[groupIndex].CatchData[f][r][iyr] > 0)
					&& (bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEfuture[f] != 0))
				bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEyears[f][r][iyr] = 1;
			// Discards to be stored for the current year? 1 = yes (possible if discard data exists and need discards for the assessment)
			if ((bm->RBCestimation.RBCspeciesArray[groupIndex].DiscData[f][r][iyr] > 0)
					&& (bm->RBCestimation.RBCspeciesArray[groupIndex].DiscFuture[f] != 0))
				bm->RBCestimation.RBCspeciesArray[groupIndex].DiscYears[f][iyr] = 1;
			tcatch += bm->RBCestimation.RBCspeciesArray[groupIndex].CatchData[f][r][iyr];
			sumcatch[f] += bm->RBCestimation.RBCspeciesArray[groupIndex].CatchData[f][r][iyr];
		}
	}

	// Find if need length and or age frequencies - yes if have catch data for the fisheries and need length/age frequencies for the assessment
	if (tcatch > 0.0) {
		for (it = 0; it < 3; it++){
			if (bm->RBCestimation.RBCspeciesArray[groupIndex].LengthFuture[it] != 0) {
				bm->RBCestimation.RBCspeciesArray[groupIndex].LengthYears[it][iyr] = 1;
				for (f = 0; f < Nfleets; f++) {
					if (sumcatch[f] > 0.0)
						bm->RBCestimation.RBCspeciesArray[groupIndex].LengthFltYr[it][f][iyr] = 1;
				}
			}
			if (bm->RBCestimation.RBCspeciesArray[groupIndex].AgeFuture[it] != 0) {
				bm->RBCestimation.RBCspeciesArray[groupIndex].AgeYears[it][iyr] = 1;
				for (f = 0; f < Nfleets; f++) {
					if (sumcatch[f] > 0.0)
						bm->RBCestimation.RBCspeciesArray[groupIndex].AgeFltYr[it][f][iyr] = 1;
				}
			}
		}
	}

	free1d(sumcatch);
	return;
}

/******************************************************************************
 *
 * Name:  GetCatch_n_DiscardData
 * Description:  generates the catch, effort and discard rate for a given year
 *
 ******************************************************************************/
void GetCatch_n_DiscardData(MSEBoxModel *bm, int groupIndex, int iyr) {
	int f, r, b, ij;
	double expdisc, sumcatch, actualcatch, actualeffort, actualdiscard, sigma, norm;
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]);
	int Nregions = (int)(bm->RBCestimation.RBCspeciesParam[groupIndex][NumRegions_id]);
	int sumregion = Nregions;  // sum over regions

	for (f = 0; f < Nfleets; f++) {
		for (r = 0; r < Nregions; r++) {
			expdisc = 0.0;
			sumcatch = 0.0;
			actualcatch = 0.0;
			actualeffort = 0.0;
			actualdiscard = 0.0;
			for(b=0; b<bm->nbox; b++) {
				if (bm->RBCestimation.RBCspeciesArray[groupIndex].regID[b]) {
					actualeffort += bm->CumEffort[f][b];
					actualdiscard += bm->CumDiscards[groupIndex][f][b];
					for(ij=0; ij<bm->boxes[b].nz; ij++) {
						actualcatch += bm->CumCatch[groupIndex][f][b][ij];
					}
				}
			}
			// Get the catch data - always required
			sigma = sqrt(log(1 + bm->RBCestimation.RBCspeciesArray[groupIndex].CatchCV[f] * bm->RBCestimation.RBCspeciesArray[groupIndex].CatchCV[f])); //  log-normal sigma from cv
			norm = Util_xnorm(0.0, sigma, &bm->RBCestimation.Iseedz);
			bm->RBCestimation.RBCspeciesArray[groupIndex].CatchData[f][r][iyr] = actualcatch * exp(norm - 0.5 * sigma * sigma);

			// Get the effort data - always required
			sigma = sqrt(log(1 + bm->RBCestimation.RBCspeciesArray[groupIndex].EffortCV[f] * bm->RBCestimation.RBCspeciesArray[groupIndex].EffortCV[f])); //  log-normal sigma from cv
			norm = Util_xnorm(0.0, sigma, &bm->RBCestimation.Iseedz);
			bm->RBCestimation.RBCspeciesArray[groupIndex].EffortData[f][r][iyr] = actualeffort * exp(norm - 0.5 * sigma * sigma);

			// Get the discard data and rate
			sigma = sqrt(log(1 + bm->RBCestimation.RBCspeciesArray[groupIndex].DiscCV[f] * bm->RBCestimation.RBCspeciesArray[groupIndex].DiscCV[f])); //  log-normal sigma from cv
			norm = Util_xnorm(0.0, sigma, &bm->RBCestimation.Iseedz);
			bm->RBCestimation.RBCspeciesArray[groupIndex].DiscData[f][r][iyr] = actualdiscard * exp(norm - 0.5 * sigma * sigma);
			if (bm->RBCestimation.RBCspeciesArray[groupIndex].DiscYears[f][iyr]) {
				expdisc += bm->RBCestimation.RBCspeciesArray[groupIndex].DiscData[f][r][iyr];
				sumcatch += bm->RBCestimation.RBCspeciesArray[groupIndex].TotCatch[f][r][iyr];
			}
		}

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].DiscYears[f][iyr]) {
			if (bm->RBCestimation.DiscType == 2)   // fraction of total
				expdisc = expdisc / (sumcatch + 0.0001);
			bm->RBCestimation.RBCspeciesArray[groupIndex].DiscData[f][sumregion][iyr] = expdisc
					+ Util_xnorm(0.0, bm->RBCestimation.RBCspeciesArray[groupIndex].DiscCV[f] * expdisc, &bm->RBCestimation.Iseedz);
		}
	}

	return;
}


/******************************************************************************
 *
 * Name:  GetFishCPUEData
 * Description:  generates the fishery CPUE data for a given year
 *
 ******************************************************************************/
void GetFishCPUEData(MSEBoxModel *bm, int groupIndex, int iyr) {
	double norm, sigma, actualCPUE, catch, totcatch, this_Effort, cpue_dev;
	int f, r;
	int Nfleets = (int) (bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]);
	int Nregions = (int) (bm->RBCestimation.RBCspeciesParam[groupIndex][NumRegions_id]);

	// Get CPUE
	for (f = 0; f < Nfleets; f++) {
		for (r = 0; r < Nregions; r++) {
			if (bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEyears[f][r][iyr]) {
				this_Effort = bm->RBCestimation.RBCspeciesArray[groupIndex].EffortData[f][r][iyr];
				actualCPUE = bm->RBCestimation.RBCspeciesArray[groupIndex].CatchData[f][r][iyr] / (this_Effort + small_num);

				// random walk component
				sigma = sqrt(bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEvar[f]);
				norm = Util_xnorm(0.0, sigma, &bm->RBCestimation.Iseedz);
				bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEdevs[f][r][iyr] = bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcorr[f]
				        * bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEdevs[f][r][iyr-1]
						+ norm * sqrt(1.0 - bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcorr[f] * bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcorr[f]);

				// error on CPUE
				sigma = sqrt(log(1 + bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcv[f] * bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcv[f])); //  log-normal sigma from cv
				norm = Util_xnorm(0.0, sigma, &bm->RBCestimation.Iseedz);
				cpue_dev = bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEdevs[f][r][iyr];
				bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][r][iyr] = actualCPUE * cpue_dev * exp(norm - 0.5 * sigma * sigma);

			}
		}
	}

	// Get weighted average over all regions
	for (f = 0; f < Nfleets; f++) {
		totcatch = 0.0;
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][Nregions][iyr] = 0.0;
		for (r = 0; r < Nregions; r++) {
			catch = bm->RBCestimation.RBCspeciesArray[groupIndex].CatchData[f][r][iyr];
			bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][Nregions][iyr] += catch * bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][r][iyr];
			totcatch += catch;
		}
		if (totcatch > 0.0) {
			bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][Nregions][iyr] = bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][Nregions][iyr] / (totcatch + small_num);
		} else {
			bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][Nregions][iyr] = 0.0;
		}
	}

	return;
}


/******************************************************************************
 *
 * Name:  GetFishLengthData
 * Description:  generates the fishery length composition data for a given year
 *
 ******************************************************************************/
void GetFishLengthData(MSEBoxModel *bm, int groupIndex, int iyr) {
	int it, f, r, s, l, jj, vecsize, sex_samp;
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]);
	int Nregions = (int)(bm->RBCestimation.RBCspeciesParam[groupIndex][NumRegions_id]);
	int Nsexes = bm->K_num_sexes;
	double tempsum;
	double *lenprops, *lencomp, *propvec, *newvec;
	int Nlen = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id];

	double ***tempcatch;
	double ***nlens;

	double Nsex_samp = 1;

	//TO FINISH

	tempcatch = Util_Alloc_Init_3D_Double(bm->K_num_sexes, Nregions, Nfleets, 0.0);
	nlens = Util_Alloc_Init_3D_Double(bm->K_num_sexes, Nregions, Nfleets, 0.0);

	lenprops = Util_Alloc_Init_1D_Double(Nlen, 0.0);
	lencomp = Util_Alloc_Init_1D_Double(Nlen, 0.0);

	vecsize = Nfleets * Nregions * Nsexes;
	propvec = Util_Alloc_Init_1D_Double(vecsize, 0.0);
	newvec = Util_Alloc_Init_1D_Double(vecsize, 0.0);

	// loop over type of composition data (retained, whole, discarded)
	for (it = 1; it <= 3; it++) {
		if (bm->RBCestimation.RBCspeciesArray[groupIndex].LengthYears[it][iyr] == 1) {
			// find sample sizes by fleet, region and sex
			FindAgeCatches(bm, it, iyr, groupIndex, tempcatch);

			// sum and find proportions eqn 1.38
			tempsum = 0.0;
			for (f = 0; f < Nfleets; f++)
				for (r = 0; r < Nregions; r++)
					for (s = 0; s < Nsexes; s++)
						tempsum = tempsum + tempcatch[f][r][s];
			jj = 0;
			for (f = 0; f < Nfleets; f++) {
				for (r = 0; r < Nregions; r++) {
					for (s = 0; s < Nsexes; s++) {
						tempcatch[f][r][s] = tempcatch[f][r][s] / tempsum;
						//nlens(f,r,s) = (int) (tempcatch(f,r,s)*LengthN(it)+0.5);
						jj = jj + 1;
						propvec[jj] = tempcatch[f][r][s];
					}
				}
			}
			Util_Init_1D_Double(newvec, vecsize, 0.0);

			GenMnomial(propvec, vecsize, bm->RBCestimation.RBCspeciesArray[groupIndex].LengthN[it], newvec, &bm->RBCestimation.Iseedx, 0);

			jj = 0;
			for (f = 0; f < Nfleets; f++)
				for (r = 0; r < Nregions; r++)
					for (s = 0; s < Nsexes; s++) {
						jj = jj + 1;
						nlens[f][r][s] = (int) newvec[jj];
					}

			for (f = 0; f < Nfleets; f++) {
				for (r = 0; r < Nregions; r++) {
					for (s = 0; s < Nsexes; s++) {
						if (nlens[f][r][s] > 0) {
							if (Nsex_samp == 1)
								sex_samp = 1;   // this combines samples over sexes
							else
								sex_samp = s;
							// get expected proportions
							GetLenProps(bm, 1, it, f, r, s, iyr, lenprops, groupIndex);  // selectivity applied
							//GetLenProps(2,it,f,r,s,iyr,lenprops);     // no selectivity
							//generate the length composition   ################ next line
							GenMnomial(lenprops, Nlen, nlens[f][r][s], lencomp, &bm->RBCestimation.Iseedz, 0);
							bm->RBCestimation.RBCspeciesArray[groupIndex].LFss[f][sex_samp][iyr][it] =
									bm->RBCestimation.RBCspeciesArray[groupIndex].LFss[f][sex_samp][iyr][it] + nlens[f][r][s];
							// save to global and sum over regions
							for (l = 0; l < Nlen; l++)   //####################
								bm->RBCestimation.RBCspeciesArray[groupIndex].LenComp[f][sex_samp][iyr][it][l] =
										bm->RBCestimation.RBCspeciesArray[groupIndex].LenComp[f][sex_samp][iyr][it][l] + (int) lencomp[l];

						}
					}
				}
			}
		}
	}

	free3d(tempcatch);
	free3d(nlens);
	free(lenprops);
	free(newvec);
	free(propvec);
}


//******************************************************************************
//
// Name:  GetFishAgeData
// Description:  generates the fishery age composition data for a given year
//
// created  : Nov 2007 Sally
//
//******************************************************************************
void GetFishAgeData(MSEBoxModel *bm, int groupIndex, int iyr)
{
	int it, f, r, s, a, vecsize, jj, sex_samp;
	double ***tempcatch;
	int ***nages;
	double tempsum;
	double *ageprops;
	double *agecomp;
	double *propvec;
	double *newvec;
	int Nregions = (int)(bm->RBCestimation.RBCspeciesParam[groupIndex][NumRegions_id]);
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]);

	//TO FINISH



	tempcatch = Util_Alloc_Init_3D_Double(bm->K_num_sexes, Nregions, Nfleets, 0.0);
	nages = Util_Alloc_Init_3D_Int(bm->K_num_sexes, Nregions, Nfleets, 0);

	ageprops = Util_Alloc_Init_1D_Double((int)(bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id]) + 1, 0.0);
	agecomp = Util_Alloc_Init_1D_Double((int)(bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id]) + 1, 0.0);

	vecsize = Nfleets * Nregions * bm->K_num_sexes;
	propvec = Util_Alloc_Init_1D_Double(vecsize, 0.0);
	newvec = Util_Alloc_Init_1D_Double(vecsize, 0.0);

	// loop over type of composition data (retained, whole, discarded)
	for (it = 0; it < 3; it++) {
		if (bm->RBCestimation.RBCspeciesArray[groupIndex].AgeYears[it][iyr] == 1){
			// find sample sizes by fleet, region and sex
			for (f = 0; f < bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]; f++){
				for (r = 0; r < Nregions; r++){
					for (s=0; s < bm->K_num_sexes; s++){
						tempcatch[f][r][s] = 0.0;
					}
				}
			}

			FindAgeCatches(bm, it, iyr, groupIndex, tempcatch);

			for (f = 0; f < bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]; f++){
				for (r = 0; r < Nregions; r++){
					for (s=0; s < bm->K_num_sexes; s++){
						nages[f][r][s] = 0;
					}
				}
			}

			// sum and find proportions
			tempsum = 0.0;
			for (f = 0; f < bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]; f++){
				for (r = 0; r < Nregions; r++){
					for (s = 0; s < bm->K_num_sexes; s++){
						tempsum = tempsum + tempcatch[f][r][s];
					}
				}
			}
			jj = 0;
			for (f = 0; f < bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]; f++){
				for (r = 0; r < Nregions; r++){
					for (s=0; s < bm->K_num_sexes; s++){
						tempcatch[f][r][s] = tempcatch[f][r][s] / tempsum;

						//nlens[f][r][s] = (int) (tempcatch[f][r][s] * LengthN[it] + 0.5);

						jj = jj+1;
						propvec[jj] = tempcatch[f][r][s];
					}
				}
			}

			for (f = 0; f < vecsize; f++){
				newvec[f] = 0.0;
			}

			GenMnomial(propvec, vecsize, bm->RBCestimation.RBCspeciesArray[groupIndex].AgeN[it], newvec, &bm->RBCestimation.Iseedx, 0);

			jj=0;
			for (f = 0; f < bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]; f++){
				for (r = 0; r < Nregions; r++){
					for (s=0; s < bm->K_num_sexes; s++){
						jj = jj+1;
						nages[f][r][s] = (int)(newvec[jj]);
					}
				}
			}

			for (f = 0; f < bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]; f++){
				for (r = 0; r < Nregions; r++){
					for (s=0; s < bm->K_num_sexes; s++){
						if (nages[f][r][s] > 0){
							if (bm->RBCestimation.RBCspeciesParam[groupIndex][Nsex_samp_id] == 1)
								sex_samp = 1;   // this combines samples over sexes
							else
								sex_samp = s;

							// get expected proportions
							GetAgeProps(bm, groupIndex, 1, it, f, r, s, iyr, ageprops);

							//generate the age composition
							GenMnomial(ageprops, bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id]+1, nages[f][r][s], agecomp, &bm->RBCestimation.Iseedz, 0);

							// keep track of sample sizes
							bm->RBCestimation.RBCspeciesArray[groupIndex].AFss[f][sex_samp][iyr][it] = bm->RBCestimation.RBCspeciesArray[groupIndex].AFss[f][sex_samp][iyr][it] + nages[f][r][s];

							// save to global and sum over regions
							for (a=0; a <= bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id]; a++)
								bm->RBCestimation.RBCspeciesArray[groupIndex].AgeComp[f][sex_samp][iyr][it][a] = bm->RBCestimation.RBCspeciesArray[groupIndex].AgeComp[f][sex_samp][iyr][it][a] + (int)(agecomp[a+1]);

						}
					}
				}
			}
		}
	}

	// Clean-up
	i_free3d(nages);
	free3d(tempcatch);
	free1d(ageprops);
	free1d(agecomp);
	free1d(propvec);
	free1d(newvec);


	return;
}

//******************************************************************************
//
// Name:  FindAgeCatches
// Description:  find the retained, discarded or whole catch by fleet, region and sex for a particular year
//
//
// Equations : not quite denominator of eqn 1.38 ? ufleet, wtlen extra
// called by : GetFishLengthData
// calls :
// created  : Nov 2007 Sally
//
//*****************************************************************************
void FindAgeCatches(MSEBoxModel *bm, int itype, int iyr, int groupIndex, double ***tempcatch) {
	int f, r, s, a, l, j;
	double temp;
	int Nfleets = (int)(bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]);
	int Nregions = (int)(bm->RBCestimation.RBCspeciesParam[groupIndex][NumRegions_id]);
	int Nsexes = bm->K_num_sexes;
	int Nlen = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id];
	int MaxAge = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id];
	int Nstocks = FunctGroupArray[groupIndex].speciesParams[numstock_id];


	//TO FINISH


	for (f = 0; f < Nfleets; f++) {
		for (r = 0; r < Nregions; r++) {
			for (s = 0; s < Nsexes; s++) {
				for (l = 0; l < Nlen; l++) {
					temp = 0.0;
					for (j = 0; j < Nstocks; j++){
						for (a = 0; a <= MaxAge; a++){
							temp = temp + bm->RBCestimation.RBCspeciesArray[groupIndex].WtLen[j][s][l]
											* bm->RBCestimation.RBCspeciesArray[groupIndex].FracLen[j][s][a][iyr][l]
											* bm->RBCestimation.RBCspeciesArray[groupIndex].Num[j][r][s][a][iyr]
											* exp(-0.5 * bm->RBCestimation.RBCspeciesArray[groupIndex].Mnat[j][r][s][a][iyr]);

						}
					}
					temp = temp * bm->RBCestimation.RBCspeciesArray[groupIndex].Ufleet[f][r][iyr]
							* bm->RBCestimation.RBCspeciesArray[groupIndex].SelLen[f][l][iyr];

					// retained
					if (itype == retained_id)
						tempcatch[f][r][s] = tempcatch[f][r][s] + temp * bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain[f][l][iyr];

					// whole catch
					if (itype == whole_id)
						tempcatch[f][r][s] = tempcatch[f][r][s] + temp;

					// discarded
					if (itype == discarded_id)
						tempcatch[f][r][s] = tempcatch[f][r][s] + temp * (1.0 - bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain[f][l][iyr]);
				}
			}
		}
	}
}

//******************************************************************************
//
// Name:  GetLenProps
// Description:  find the length comp sample proportions for a given fleet/survey, region and sex
//
// created  : Nov 2007 Sally
//
//*****************************************************************************
void GetLenProps(MSEBoxModel *bm, int id, int itype, int f, int r, int s, int iyr, double *lenprops, int groupIndex) {
	double retTilde, sumlen;
	int l, a, j;
	int Nlen = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id];
	int Nstocks = FunctGroupArray[groupIndex].speciesParams[numstock_id];
	int MaxAge = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id];


	//TO FINISH


	// check for allocation of fleet to this region
	if (id == 1 && bm->RBCestimation.RBCspeciesArray[groupIndex].Ia[f][r] == 0)
		return;

	for (l = 0; l < Nlen; l++) {
		lenprops[l] = 0.0;
		//eqn 1.40
		if (id == 2 || itype == whole_id)
			retTilde = 1.0;
		if (id == 1 && itype == retained_id)
			retTilde = bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain[f][l][iyr];
		if (id == 1 && itype == discarded_id)
			retTilde = 1.0 - bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain[f][l][iyr];
		//eqn 1.39
		for (j = 0; j < Nstocks; j++)
			for (a = 0; a < MaxAge; a++)
				lenprops[l] = lenprops[l]
						+ bm->RBCestimation.RBCspeciesArray[groupIndex].FracLen[j][s][a][iyr][l]
								* bm->RBCestimation.RBCspeciesArray[groupIndex].Num[j][r][s][a][iyr]
								* exp(-0.5 * bm->RBCestimation.RBCspeciesArray[groupIndex].Mnat[j][r][s][a][iyr]);
		//fishery
		if (id == 1)
			lenprops[l] = lenprops[l] * bm->RBCestimation.RBCspeciesArray[groupIndex].SelLen[f][l][iyr] * retTilde;
		//survey
	}

	sumlen = 0.0;
	for (l = 0; l < Nlen; l++)
		sumlen = sumlen + lenprops[l];

// normalise to get proportions
	for (l = 0; l < Nlen; l++)
		lenprops[l] = lenprops[l] / sumlen;

}


//******************************************************************************
//
// Name:  GetAgeProps
// Description:  find the age comp sample proportions for a given fleet/survey, region and sex
//
// created  : Nov 2007 Sally
//
//*****************************************************************************
void GetAgeProps(MSEBoxModel *bm, int groupIndex, int id, int itype, int f, int r, int s, int iyr, double *ageprops){
	double retTilde, sumage, timing;
	int l,a,j;


	//TO FINISH

	timing = 0.5;

	// check for allocation of fleet to this region
	if ((id==1) && (bm->RBCestimation.RBCspeciesArray[groupIndex].Ia[f][r] == 0))
		return;

	for (a=0; a < bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id]; a++){
		ageprops[a+1] = 0.0;
		for (l=0; l < bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id]; l++){
			if ((id == 2) || (itype == 2)) retTilde = 1.0;
			if ((id == 1) && (itype == 1)) retTilde = bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain[f][l][iyr];
			if ((id == 1) && (itype == 3)) retTilde = 1.0 - bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain[f][l][iyr];
			for (j=0; j < FunctGroupArray[groupIndex].speciesParams[numstock_id]; j++){
				if (id == 1)   // fishery
					ageprops[a+1] = ageprops[a+1] + retTilde * bm->RBCestimation.RBCspeciesArray[groupIndex].SelLen[f][l][iyr]
					               * bm->RBCestimation.RBCspeciesArray[groupIndex].FracLen[j][s][a][iyr][l]
					               * bm->RBCestimation.RBCspeciesArray[groupIndex].Num[j][r][s][a][iyr]
					               * exp(-0.5 * bm->RBCestimation.RBCspeciesArray[groupIndex].Mnat[j][r][s][a][iyr]);
				if (id == 2)  // survey
					ageprops[a+1] = ageprops[a+1] + retTilde * bm->RBCestimation.RBCspeciesArray[groupIndex].SelLen[f][l][iyr]
					                * bm->RBCestimation.RBCspeciesArray[groupIndex].FracLen[j][s][a][iyr][l]
					                * bm->RBCestimation.RBCspeciesArray[groupIndex].Num[j][r][s][a][iyr]
					                * exp(-timing * bm->RBCestimation.RBCspeciesArray[groupIndex].Mnat[j][r][s][a][iyr]);
			}
		}
	}

	sumage = 0.0;
	for (a=0; a < bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id]+1; a++)
		sumage = sumage + ageprops[a];

	// normalise to get proportions
	for (a=0; a < bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id]+1;a++)
		ageprops[a] = ageprops[a] / sumage;

}


