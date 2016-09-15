/**
 * \ingroup atUtil
 * \file atIndustryXMLUtil.h
 *
 *  Created on: 01/02/2010
 *      Author: bec
 */

#ifndef ATINDUSTRYXMLUTIL_H_
#define ATINDUSTRYXMLUTIL_H_

#define numIndustryParams 99
extern IndustParamStruct IndustryParamsArray[numIndustryParams];

int Util_XML_Get_Industry_Param_Index(IndustParamStruct array[], int size, int paramID);
void Util_XML_Read_Industry_Param(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
void Util_XML_Read_Industry_Param_Double(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType, double *targetArray, int size, int industryIndex);
void Util_XML_Read_Industry_Param_Int(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType, int *targetArray, int size);

void Util_XML_Read_Impacted_Group_Param(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
void Util_XML_Read_Industry_Group_Param(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
void Util_XML_Read_Change_Values(MSEBoxModel *bm, char *fileName, xmlNodePtr attributeGroup, char *paramName, int paramID, double ***array);
void Util_XML_Read_Change_Fished_Groups(MSEBoxModel *bm, char *fileName, xmlNodePtr attributeGroup, char *paramName, int paramID, double ****array);
void Util_XML_Read_Vert_Industry_Param(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);

void Util_XML_Read_1D_Suitability_Param_Double(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType, double *targetArray, int size);
void Util_XML_Read_2D_Suitability_Param_Double(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType, double **targetArray, int size);
void Util_XML_Read_Ship_Infrastructure(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType);
void Util_XML_Read_Oil_Reserves(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType);
void Util_XML_Soil_Map(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType);
void Util_XML_LandUse_Map(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType);
void Util_XML_Load_Jobs(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType);

void Util_XML_Read_2D_Settlements_Param_Double(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType);

#endif /* ATINDUSTRYXMLUTIL_H_ */
