/**************************************************************************//**
\file
\brief Header file for conversion code to take Atlantis variables to pass to EwE
\groupdef atLink

    File:		atlink.h
	Created:	5/9/2008
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2008
    Revisions:

*************/

typedef enum
{
	type_id,
	value_id
}LINK_DATA_ENTRIES;

//typedef enum
//{
//	TYPE_BIOMASS,
//	TYPE_PRODUCTION,
//	TYPE_MORTALITY,
//	TYPE_NUTRIENTS,
//	TYPE_PHYSCHEM
//}LINK_DATA_TYPES;

//typedef enum
//{
//	refresh_id,
//	numdt_id,
//	ingroup_id,
//	outgroup_id,
//	io_nrow_id,
//	io_ncol_id,
//	cumday_id,
//	EwEdt_id,
//	timehandling_id,
//	spacehandling_id,
//	ulx_id,
//	uly_id,
//	ullat_id,
//	ullong_id,
//	ulref_id,
//	io_area_id,
//	k_num_linkparams
//}LINK_PARAM_LIST;

typedef enum
{
	WEIGHTED_AVERAGE,
	FIXED_POINT
}LINK_CALC_TYPES;

/* Declarations so enums can be used in code */
//LINK_PARAM_LIST link_param_list;
LINK_CALC_TYPES link_calc_types;
DATA_TYPES link_data_types;
//LINK_DATA_TYPES link_data_types;
LINK_DATA_ENTRIES link_data_entries;

/* Array definitions */
char **ExportName;
//double ****ExportArray;
//double ****ImportArray;

/* Routine prototypes */
int GetArrays(MSEBoxModel *bm);
int SendArrays(MSEBoxModel *bm);

void CreateConvertedArray(MSEBoxModel *bm);
void LinkToModel(MSEBoxModel *bm);
void LoadCoversionParameters(MSEBoxModel *bm);
void UnpackArrays(MSEBoxModel *bm);
void WeightedAvg(MSEBoxModel *bm);


t;









