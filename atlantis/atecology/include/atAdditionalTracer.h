/*
 * atAdditionalTracer.h
 *
 *  Created on: Aug 30, 2012
 *      Author: bec
 */

#ifndef ATADDITIONALTRACER_H_
#define ATADDITIONALTRACER_H_



double Calculate_Phosphorus_Uptake(MSEBoxModel *bm, int guild, double hN_sp, double hI_sp, double PCM, double PRatio, double biomass);
double Calculate_Carbon_Uptake(MSEBoxModel *bm, int guild, double hN_sp, double hI_sp, double CCM, double CRatio, double biomass);
int Calculate_Phosphorus(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType);
int Calculate_Carbon(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType);


extern void Update_Weighted_Ratios(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, HABITAT_TYPES habitatType, int pred, int predchrt, int prey, int preychrt, double eaten, HABITAT_TYPES globalHabitat);

void Integrate_Ratio_Variables(MSEBoxModel *bm, double *tracerArray, double *fluxArray, double tsz, double dtsz, HABITAT_TYPES habitat);

void Calculate_Element_Release(MSEBoxModel *bm, BoxLayerValues *boxLayerInfo, int guild, double brokenDown, HABITAT_TYPES habitat, HABITAT_TYPES globalHabitat);

void Calculate_Element_Flux(MSEBoxModel *bm, double *tracerArray, double *fluxArray, HABITAT_TYPES habitat);
#endif /* ATADDITIONALTRACER_H_ */
