
typedef enum
{
	TYPE_BIOMASS,
	TYPE_PRODUCTION,
	TYPE_MORTALITY,
	TYPE_NUTRIENTS,
	TYPE_PHYSCHEM
}DATA_TYPES;

typedef struct 
{
	/* Link parameters */
    int refresh;
	FPTYPE numdt;
	int ingroup;
	int outgroup;
	int io_nrow;
	int io_ncol;
	FPTYPE cumday;
	FPTYPE EwEdt;
	int timehandling;
	int spacehandling;
	FPTYPE ulx;
	FPTYPE uly;
	FPTYPE ullat;
	FPTYPE ullong;
	FPTYPE ulref;
	FPTYPE io_area;	
}convertPRMSStruct;

typedef struct {
	char 		*parameterName;
	FPTYPE 		**values;
	FPTYPE 		**area;
	DATA_TYPES 	dataType;	

}LinkTransportStruct;

typedef struct {
	
	/* The link parameters structure */
    convertPRMSStruct convertPRMS;
    LinkTransportStruct *ImportArray;
	LinkTransportStruct *ExportArray;		
    
}EwELinkStruct;

EwELinkStruct *eweLinkModule;
