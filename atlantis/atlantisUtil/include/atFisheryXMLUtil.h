/**
 * \ingroup atUtil
 * \file atFisheryXMLUtil.h
 *
 *  Created on: 01/02/2010
 *      Author: bec
 */

#ifndef ATFISHERYXMLUTIL_H_
#define ATFISHERYXMLUTIL_H_

#define numFisheryParams 76
#define numGroupFisheryParams 42
extern SpeciesParamStruct FisheryParamsArray[numFisheryParams];
extern SpeciesParamStruct FisheryGroupParamsArray[numGroupFisheryParams];

int getFisheryParamIndex(SpeciesParamStruct array[], int size, int paramID);
void readFisheryParamXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
void readFisheryParamXMLFloat(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType, FPTYPE **targetArray, int size);
void readFisheryParamXMLInt(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType, int **targetArray, int size);
void readFishedGroupParamXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int check_type, double **targetArray, int size);

void readImpactedGroupFisheryParamXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
void readFishedGroupFisheryParamXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
void readChangeXML(MSEBoxModel *bm, char *fileName, xmlNodePtr attributeGroup, char *paramName, int paramID, FPTYPE ***array);
void readChangeFishedGroupsXML(MSEBoxModel *bm, char *fileName, xmlNodePtr attributeGroup, char *paramName, int paramID, FPTYPE ****array);

#endif /* ATFISHERYXMLUTIL_H_ */
