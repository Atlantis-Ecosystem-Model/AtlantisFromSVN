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
#include <unistd.h>

void GenData(MSEBoxModel *bm, int groupIndex, int yearIndex);
void GetFishCPUEData(MSEBoxModel *bm, int iyr, int groupIndex);
void GetFishDiscardData(MSEBoxModel *bm, int groupIndex, int iyr);
void GetFishLengthData(MSEBoxModel *bm, int groupIndex, int iyr);
void GetFishAgeData(int yearIndex);

void GetQDevs(MSEBoxModel *bm, int iyr, int groupIndex);
void FindAgeCatches(MSEBoxModel *bm, int itype, int iyr, int groupIndex, double ***tempcatch);
void GetLenProps(MSEBoxModel *bm, int id, int itype, int f, int r, int s, int iyr, double *lenprops, int groupIndex);

void SS3_Data_Gen(MSEBoxModel *bm, int maxyr, int groupIndex);

//******************************************************************************
//
// Name:  FindHistData
// Description: generate the historical data from historical operating model
//
//
// called by : main
// calls :
// created  : Nov 2007 Sally
//
//******************************************************************************
void SS3_Find_Hist_Data(MSEBoxModel *bm) {

	int t, HistYrMin, HistYrMax;
	int groupIndex;

	for (groupIndex = 0; groupIndex < bm->K_num_tot_sp; groupIndex++) {

		if (bm->RBCestimation.RBCspeciesArray[groupIndex].CurrentYear == (bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMax_id] - 1))
			HistYrMin = 0;	//bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMin_id];
		else
			HistYrMin = bm->RBCestimation.RBCspeciesArray[groupIndex].CurrentYear + 1 - bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMin_id];

		HistYrMax = bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMax_id];

		for (t = HistYrMin; t < HistYrMax; t++) {
			SS3_Data_Gen(bm, t, groupIndex);
		}
	}
}

void SS3_Data_Gen(MSEBoxModel *bm, int maxyr, int groupIndex) {

	int numYears;
	int yearIndex, fleetIndex, it;
	double sum;

	printf("maxyr = %d\n", maxyr);
	numYears = maxyr + 1;	// - HistYrMin + 1;

	for (yearIndex = 0; yearIndex < numYears; yearIndex++) {

		for (it = 0; it < 3; it++) {

			sum = 0;
			for (fleetIndex = 0; fleetIndex < (int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id]; fleetIndex++) {
				sum = sum + bm->RBCestimation.RBCspeciesArray[groupIndex].LengthFltYr[it][fleetIndex][yearIndex];

			}

			if (sum > 0) {
				bm->RBCestimation.RBCspeciesArray[groupIndex].LengthYears[it][yearIndex] = 1;
			} else {
				bm->RBCestimation.RBCspeciesArray[groupIndex].LengthYears[it][yearIndex] = 0;
			}
		}
	}

	for (yearIndex = 0; yearIndex < numYears; yearIndex++) {
		GenData(bm, groupIndex, yearIndex);
	}
}

//******************************************************************************
//
// Name:  GenData

// Description:  generates the data for a given year
//
//
// called by : FindHistData  and main
// calls :
// created  : Nov 2007 Sally
//
//******************************************************************************
void GenData(MSEBoxModel *bm, int groupIndex, int yearIndex) {

	printf("GenData, groupIndex = %d, yearIndex = %d", groupIndex, yearIndex);
// fishery CPUE data
	GetFishCPUEData(bm, groupIndex, yearIndex);

// fishery discard data
	GetFishDiscardData(bm, groupIndex, yearIndex);

// fishery length data
	GetFishLengthData(bm, groupIndex, yearIndex);

// fishery age data
	GetFishAgeData(yearIndex);

}

//******************************************************************************
//
// Name:  GetFishCPUEData
// Description:  generates the fishery CPUE data for a given year
//
//
// Equations : 1.32, 1.34
// called by : GenData
// calls :
// created  : Nov 2007 Sally
//
//******************************************************************************
void GetFishCPUEData(MSEBoxModel *bm, int iyr, int groupIndex) {
	double norm, sigma;
	int f, r, s;
	double ***tempcatch;
	double **catch_fr;
	double *catch_f;
	int Nfleets = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id];
	int Nregions = bm->K_num_reg;
	int Nsexes = bm->K_num_sexes;

	tempcatch = Util_Alloc_Init_3D_Double(bm->K_num_sexes, bm->K_num_reg, (int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

	catch_fr = Util_Alloc_Init_2D_Double(bm->K_num_reg, (int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);
	catch_f = Util_Alloc_Init_1D_Double((int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

// get the Q deviations for this year
	GetQDevs(bm, iyr, groupIndex);

// Qs for this year  eqn 1.34
//	if (Debug) Histfile<<"Q by fleet and region"<<endl<<"year flt reg  q"<<endl;
	for (f = 0; f < Nfleets; f++)
		for (r = 0; r < Nregions; r++) {
			bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEq[f][r][iyr] = bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEqmu[f]
					* exp(
							bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEQdevs[f][r][iyr]
									- 0.5 * bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEvar[f]
											* bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEvar[f]);
		}

// find catch by fleet, region and sex
	FindAgeCatches(bm, 1, iyr, groupIndex, tempcatch);    // the 1 means retained catch

// sum catches over sexes
	for (f = 0; f < Nfleets; f++)
		for (r = 0; r < Nregions; r++)
			for (s = 0; s < Nsexes; s++)
				catch_fr[f][r] = catch_fr[f][r] + tempcatch[f][r][s];

// generate CPUEs   eqn 1.32
	for (f = 0; f < Nfleets; f++)
		for (r = 0; r < Nregions; r++) {
			if (bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEyears[f][r][iyr] && bm->RBCestimation.RBCspeciesArray[groupIndex].Ia[f][r]) {
				//NumCPUE = NumCPUE + 1;
				sigma = sqrt(log(1 + bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcv[f] * bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcv[f])); //  log-normal sigma from cv
				norm = xnorm(0, sigma, &bm->RBCestimation.Iseedz);
				// include bias correction
				bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][r][iyr] = bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEq[f][r][iyr]
						* pow(bm->RBCestimation.RBCspeciesArray[groupIndex].RetVulBio[f][r][iyr], bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEpow[f])
						* exp(norm - 0.5 * sigma * sigma);

			}
		}

// combine CPUEgen over regions for each fleet, weighted mean by catch in each fleet and region
	for (f = 0; f < Nfleets; f++) {
		bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][0][iyr] = 0.0;
		for (r = 0; r < Nregions; r++) {
			bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][0][iyr] = bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][0][iyr]
					+ catch_fr[f][r] * bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][r][iyr];
			catch_f[f] = catch_f[f] + catch_fr[f][r];
		}
		if (catch_f[f] > 0.0) {
			bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][0][iyr] = bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][0][iyr] / catch_f[f];
		} else {
			bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEgen[f][0][iyr] = 0.0;
		}

	}

	free3d(tempcatch);
	free2d(catch_fr);
	free1d(catch_f);

}

//******************************************************************************
//
// Name:  GetFishDiscardData
// Description:  generates the discard rate/biomass data for a given year
//
//
// Equations :
// called by : GenData
// calls :
// created  : Nov 2007 Sally
//
//******************************************************************************
void GetFishDiscardData(MSEBoxModel *bm, int groupIndex, int iyr) {
	int f, r;
	double expdisc, sumcatch;
	int Nfleets = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id];
	int Nregions = bm->K_num_reg;
	int sumregion = 0;  // region=0 is sum over regions

	for (f = 0; f < Nfleets; f++)
		if (bm->RBCestimation.RBCspeciesArray[groupIndex].DiscYears[f][iyr]) {
			expdisc = 0.0;
			sumcatch = 0.0;
			for (r = 0; r < Nregions; r++) {
				expdisc = expdisc + bm->RBCestimation.RBCspeciesArray[groupIndex].DiscData[f][r][iyr][1];
				sumcatch = sumcatch + bm->RBCestimation.RBCspeciesArray[groupIndex].TotCatch[f][r][iyr];
			}
			if (bm->RBCestimation.DiscType == 2)   // fraction of total
				expdisc = expdisc / (sumcatch + 0.0001);
			bm->RBCestimation.RBCspeciesArray[groupIndex].DiscData[f][sumregion][iyr][0] = expdisc
					+ xnorm(0.0, bm->RBCestimation.RBCspeciesArray[groupIndex].DiscCV[f] * expdisc, &bm->RBCestimation.Iseedz);
		}
}

//******************************************************************************
//
// Name:  GetFishLengthData
// Description:  generates the fishery length composition data for a given year
//
//
// Equations : 1.38, 1.39, 1.40
// called by : GenData
// calls :
// created  : Nov 2007 Sally
//
//******************************************************************************
void GetFishLengthData(MSEBoxModel *bm, int groupIndex, int iyr) {
	int it, f, r, s, l, jj, vecsize, sex_samp;
	int Nfleets = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id];
	int Nregions = bm->K_num_reg;
	int Nsexes = bm->K_num_sexes;
	double tempsum;
	double *lenprops, *lencomp, *propvec, *newvec;
	int Nlen = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id];

	double ***tempcatch;
	double ***nlens;

	double Nsex_samp = 1;

	tempcatch = Util_Alloc_Init_3D_Double(bm->K_num_sexes, bm->K_num_reg, (int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);
	nlens = Util_Alloc_Init_3D_Double(bm->K_num_sexes, bm->K_num_reg, (int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

	lenprops = Util_Alloc_Init_1D_Double(Nlen, 0.0);
	lencomp = Util_Alloc_Init_1D_Double(Nlen, 0.0);

	vecsize = Nfleets * Nregions * Nsexes;
	propvec = Util_Alloc_Init_1D_Double(vecsize, 0.0);
	newvec = Util_Alloc_Init_1D_Double(vecsize, 0.0);

// loop over type of composition data (ret, whole, disc)
	for (it = 1; it <= 3; it++) {
		if (bm->RBCestimation.RBCspeciesArray[groupIndex].LengthYears[it][iyr] == 1) {
			// find sample sizes by fleet, region and sex
			Util_Init_3D_Double(tempcatch, bm->K_num_sexes, bm->K_num_reg, (int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

			FindAgeCatches(bm, it, iyr, groupIndex, tempcatch);
			Util_Init_3D_Double(nlens, bm->K_num_sexes, bm->K_num_reg, (int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id], 0.0);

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

void GetFishAgeData(int yearIndex) {
}

//
// Name:  GetQDevs
// Description:  get the deviations in Q for a given year
//
//
// Equations : 1.35
// called by : GetFishCPUEData
// calls :
// created  : Nov 2007 Sally
//
//******************************************************************************
void GetQDevs(MSEBoxModel *bm, int iyr, int groupIndex) {
	int f, r;
	double newdev;
	int Nfleets = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id];
	int Nregions = bm->K_num_reg;
	int HistYrMin;

	if (bm->RBCestimation.RBCspeciesArray[groupIndex].CurrentYear == (bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMax_id] - 1))
		HistYrMin = 0;	//bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMin_id];
	else
		HistYrMin = bm->RBCestimation.RBCspeciesArray[groupIndex].CurrentYear + 1 - bm->RBCestimation.RBCspeciesParam[groupIndex][HistYrMin_id];

	printf("groupIndex = %d, iyr= %d\n", groupIndex, iyr);
	for (f = 0; f < Nfleets; f++)
		for (r = 0; r < Nregions; r++) {
			newdev = xnorm(0.0, sqrt(bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEvar[f]), &bm->RBCestimation.Iseedz);
			if (iyr > HistYrMin)
				bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEQdevs[f][r][iyr] = bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcorr[f]
						* bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEQdevs[f][r][iyr - 1]
						+ newdev
								* sqrt(
										1.0
												- bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcorr[f]
														* bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEcorr[f]);
			else
				bm->RBCestimation.RBCspeciesArray[groupIndex].CPUEQdevs[f][r][iyr] = newdev;
		}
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
	int Nfleets = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][NumFisheries_id];
	int Nregions = bm->K_num_reg;
	int Nsexes = bm->K_num_sexes;
	int Nlen = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id];
	int MaxAge = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id];
	int Nstocks = 2;	//???????

	for (f = 0; f < Nfleets; f++)
		for (r = 0; r < Nregions; r++)
			for (s = 0; s < Nsexes; s++)
				for (l = 0; l < Nlen; l++) {
					temp = 0.0;
					for (j = 0; j < Nstocks; j++){
						for (a = 0; a <= MaxAge; a++){
							temp = temp
									+ bm->RBCestimation.RBCspeciesArray[groupIndex].WtLen[j][s][l]
											* bm->RBCestimation.RBCspeciesArray[groupIndex].FracLen[j][s][a][iyr][l]
											* bm->RBCestimation.RBCspeciesArray[groupIndex].Num[j][r][s][a][iyr]
											* exp(-0.5 * bm->RBCestimation.RBCspeciesArray[groupIndex].Mnat[j][r][s][a][iyr]);

						}
					}
					temp = temp * bm->RBCestimation.RBCspeciesArray[groupIndex].Ufleet[f][r][iyr]
							* bm->RBCestimation.RBCspeciesArray[groupIndex].SelLen[f][l][iyr];

					// retained
					if (itype == 1)
						tempcatch[f][r][s] = tempcatch[f][r][s] + temp * bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain[f][l][iyr];

					// whole catch
					if (itype == 2)
						tempcatch[f][r][s] = tempcatch[f][r][s] + temp;

					// discarded
					if (itype == 3)
						tempcatch[f][r][s] = tempcatch[f][r][s] + temp * (1.0 - bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain[f][l][iyr]);
				}
}

//******************************************************************************
//
// Name:  GetLenProps
// Description:  find the length comp sample proportions for a given fleet/survey, region and sex
//
//
// Equations :  eqn 1.38, 1.39
// called by : GetFishLengthData
// calls :
// created  : Nov 2007 Sally
//
//*****************************************************************************
void GetLenProps(MSEBoxModel *bm, int id, int itype, int f, int r, int s, int iyr, double *lenprops, int groupIndex) {
	double retTilde, sumlen;
	int l, a, j;
	int Nlen = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][Nlen_id];
	int Nstocks = 2;	//???????
	int MaxAge = (int) bm->RBCestimation.RBCspeciesParam[groupIndex][MaxAge_id];

// check for allocation of fleet to this region
	if (id == 1 && bm->RBCestimation.RBCspeciesArray[groupIndex].Ia[f][r] == 0)
		return;

	for (l = 0; l < Nlen; l++) {
		lenprops[l] = 0.0;
		//eqn 1.40
		if (id == 2 || itype == 2)
			retTilde = 1.0;
		if (id == 1 && itype == 1)
			retTilde = bm->RBCestimation.RBCspeciesArray[groupIndex].LenRetain[f][l][iyr];
		if (id == 1 && itype == 3)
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

