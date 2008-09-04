/**************************************************************************//**
\file
\brief Header file for conversion code to take Atlantis variables to pass to EwE

    File:		atlink.h
	Created:	5/9/2008
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2008
    Revisions:

*************/

typedef enum
{
	TYPE_BIOMASS,
	TYPE_PRODUCTION,
	TYPE_MORTALITY,
	TYPE_NUTRIENTS,
	TYPE_PHYSCHEM
}LINK_DATA_TYPES;

typedef enum
{
	refresh_id,
	numdt_id,
	ingroup_id,
	io_nrow_id,
	io_ncol_id,
	cumday_id,
	EwEdt_id,
	timehandling_id,
	spacehandling_id,
	k_num_linkparams
}LINK_PARAM_LIST;

typedef enum
{
	WEIGHTED_AVERAGE,
	FIXED_POINT
}LINK_CALC_TYPES;

/* Declarations so enums can be used in code */
LINK_DATA_TYPES link_data_types;
LINK_PARAM_LIST link_param_list;
LINK_CALC_TYPES link_calc_types;

/* Routine prototypes */
int GetArrays(Boxmodel bm);
int SendArrays(Boxmodel bm);

void CreateConvertedArray(Boxmodel bm);
void LinkToModel(Boxmodel bm);
void LoadCoversionParameters(Boxmodel bm);
void UnpackArrays(Boxmodel bm);
void WeightedAvg(Boxmodel bm);


