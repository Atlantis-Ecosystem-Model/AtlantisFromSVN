/**
 \file
 \brief C file for process subroutines dealing with mangroves (copied across from Sabah CORSA model)
 \ingroup atEcology

 File:	atlanduse.c
 Author:	Beth Fulton
 Created:	23/3/2015
 Purpose:	C file for process dealing with land use (derived from St Lucia model and Sabah netlogo) by Beth Fulton 2015
 Revisions:

 **/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "atecology.h"

/*************************************************************************/
// Prototypes


/*************************************************************************//**/

/*
 * \brief Main mangrove routine (covers growth, aging, recruitment and mortality)
 *
 */
void Land_Boxes(MSEBoxModel *bm, double dtsz, BoxLayerValues *boxLayerInfo, FILE *llogfp) {
    
    
		return;
}

/***************************************************** History **********************************************************************/
/* Simple input-output economic table to act as the regional macroeconomics model that is fed by the dynamic industries and sets
 * demand for housing etc in the populations models
 */
/***************************************************** Initialisation routines ******************************************************/

void Economy::zero()
{
	/* Zero arrays and parameters here */
    
	// parameters
	using_blackboard = 0;
	using_vesselblackboard = 0;
	using_portblackboard = 0;
	using_vensim = 0;
	dirty_cache_layer = 1;
    
	num_regions = 0;
	num_tourism_ops = 0;
	num_vensim = 0;
	num_tourboats = 0;
	num_farms = 0;
	num_farmstay = 0;
	num_brokers = 0;
	num_tourboats = 0;
	num_oilplatforms = 0;
	num_ports = 0;
	num_transport = 0;
	num_urban = 0;
    
	Total_Production = 0.0;
	Total_ValueAdded = 0.0;
	Total_Employment = 0.0;
	Total_Income = 0.0;
    
	//arrays
	UrbanDetail = 0;
	ReDistrib = 0;
    
	// data structures
	AAcc = 0;
	ATouristAcc = 0;
	AVen = 0;
	ATourist = 0;
	ATour = 0;
	AFarmStay = 0;
	AFarm = 0;
	ABroker = 0;
	AOil = 0;
	APort = 0;
	ATransport = 0;
	AOther = 0;
	AOtherNames = 0;
    
	EconomicValues = 0;
	Final = 0;
	Differences = 0;
	Outcome = 0;
	LastValues = 0;
	Extra = 0;
	Multipliers = 0;
	MultiplierII = 0;
	region = 0;
    
	RegNames = 0;
    
	// Node names
	DetailNames = 0;
	IndustNames = 0;
    
	// filenames
	filename = 0;
	tblfile = 0;
    
	return;
}

Economy::Economy(char *txn, double st, double et, R3 loc, char *prj) :
Collector( txn, st, et )
{
	zero();
	class_id = CLASS_ECONOMY;
	classname = GetCName(class_id);
    
	mid_point = loc;
}

Economy::~Economy()
{
	free_stuff();
}

void Economy::free_AgentInfo(AgentInfo *agent, int length){
	int k;
	if(agent){
		for(k=0; k<length; k++){
			if(agent[k].classname) Free(agent[k].classname);
			if(agent[k].name) Free(agent[k].name);
		}
		Free(agent);
	}
}

void Economy::free_AgentVenInfo(AgentVenInfo *agent, int length){
	int k;
	if(agent){
		for(k=0; k<length; k++){
			if(agent[k].classname) Free(agent[k].classname);
			if(agent[k].name) Free(agent[k].name);
		}
		Free(agent);
	}
}

void Economy::free_stuff()
{
	int k, i, j;
    
	if (filename)
		Free(filename);
    
	// check arrays
	if(UrbanDetail) Free(UrbanDetail);
	if(ReDistrib) {
		for(i=0; i<num_regions; i++){
			for(j=0; j<num_Industries; j++){
				if(ReDistrib[i][j]) Free(ReDistrib[i][j]);
			}
			if(ReDistrib[i]) Free(ReDistrib[i]);
		}
		Free(ReDistrib);
	}
    
	// data structures
	free_AgentVenInfo(AAcc, num_vensim);
	free_AgentVenInfo(AVen, num_vensim);
	free_AgentInfo(ATouristAcc, num_tourism_ops);
	free_AgentInfo(ATourist, num_tourism_ops);
	free_AgentInfo(ATour, num_tourboats);
	free_AgentInfo(AFarmStay, num_farms);
	free_AgentInfo(AFarm, num_farms);
	free_AgentInfo(ABroker, num_brokers);
	free_AgentInfo(AOil, num_oilplatforms);
	free_AgentInfo(APort, num_ports);
	free_AgentInfo(ATransport, num_transport);
	if(AOther){
		for(k=0; k<num_urban; k++){
			if(AOther[k].classname) Free(AOther[k].classname);
			if(AOther[k].name) Free(AOther[k].name);
			if(AOther[k].sector_id) Free(AOther[k].sector_id);
		}
		Free(AOther);
	}
    
    
	if (RegNames) Free(RegNames);
    
    
	if(AOtherNames){
		for(k=0; k<num_Industries; k++){
			Free(AOtherNames[k].prodname);
			Free(AOtherNames[k].valname);
			Free(AOtherNames[k].employname);
			Free(AOtherNames[k].incomename);
		}
		Free(AOtherNames);
	}
    
	for(int i=0; i<num_regions; i++){
		if(EconomicValues[i].Production) Free(EconomicValues[i].Production);
		if(Final[i].Production) Free(Final[i].Production);
		if(Differences[i].Production) Free(Differences[i].Production);
		if(Outcome[i].Production) Free(Outcome[i].Production);
		if(LastValues[i].Production) Free(LastValues[i].Production);
		if(Extra[i].Production) Free(Extra[i].Production);
		if(Multipliers[i].Production) Free(Multipliers[i].Production);
		if(MultiplierII[i].Production) Free(MultiplierII[i].Production);
        
		if(EconomicValues[i].ValueAdded) Free(EconomicValues[i].ValueAdded);
		if(Final[i].ValueAdded) Free(Final[i].ValueAdded);
		if(Differences[i].ValueAdded) Free(Differences[i].ValueAdded);
		if(Outcome[i].ValueAdded) Free(Outcome[i].ValueAdded);
		if(LastValues[i].ValueAdded) Free(LastValues[i].ValueAdded);
		if(Extra[i].ValueAdded) Free(Extra[i].ValueAdded);
		if(Multipliers[i].ValueAdded) Free(Multipliers[i].ValueAdded);
		if(MultiplierII[i].ValueAdded) Free(MultiplierII[i].ValueAdded);
        
		if(EconomicValues[i].Employment) Free(EconomicValues[i].Employment);
		if(Final[i].Employment) Free(Final[i].Employment);
		if(Differences[i].Employment) Free(Differences[i].Employment);
		if(Outcome[i].Employment) Free(Outcome[i].Employment);
		if(LastValues[i].Employment) Free(LastValues[i].Employment);
		if(Extra[i].Employment) Free(Extra[i].Employment);
		if(Multipliers[i].Employment) Free(Multipliers[i].Employment);
		if(MultiplierII[i].Employment) Free(MultiplierII[i].Employment);
        
		if(EconomicValues[i].Income) Free(EconomicValues[i].Income);
		if(Final[i].Income) Free(Final[i].Income);
		if(Differences[i].Income) Free(Differences[i].Income);
		if(Outcome[i].Income) Free(Outcome[i].Income);
		if(LastValues[i].Income) Free(LastValues[i].Income);
		if(Extra[i].Income) Free(Extra[i].Income);
		if(Multipliers[i].Income) Free(Multipliers[i].Income);
		if(MultiplierII[i].Income) Free(MultiplierII[i].Income);
        
	}
	if(EconomicValues) Free(EconomicValues);
	if(Final) Free(Final);
	if(Differences) Free(Differences);
	if(Outcome) Free(Outcome);
	if(LastValues) Free(LastValues);
	if(Extra) Free(Extra);
	if(Multipliers) Free(Multipliers);
	if(MultiplierII) Free(MultiplierII);
	if(DetailNames) Free(DetailNames);
	//if(IndustNames) Free(IndustNames);
	if(region) Free(region);
    
	if(tblfile)
		fclose(tblfile);
    
	if(IndustNames){
		for(int i=0; i<num_Industries; i++){
			Free(IndustNames[i]);
		}
		Free(IndustNames);
	}
    
	return;
}

int Economy::PostInit(int pass, double start_time, double end_time)
{
	int i = 0;
	int j = 0;
    
	//if (!PrjAgent::PostInit(pass, start_time, end_time))
	//	return 0;
	if (!Collector::PostInit(pass, start_time, end_time))
		return 0;
    
	/** Initialise parameters **/
	using_blackboard = (int)(PGetN(PARAM_REQ|PARAM_NOR|PARAM_NOU, taxon, classname, "UsingBlackBoard", NULL));
	using_vesselblackboard =  PGetI(PARAM_REQ|PARAM_NOR|PARAM_NOU, taxon, classname, "UsingVesselBlackBoard", NULL);
	using_portblackboard = PGetI(PARAM_REQ|PARAM_NOR|PARAM_NOU, taxon, classname, "UsingPortBlackBoard", NULL);
    
	if(using_blackboard)
		warning("Blackboards not always set up - pay close attention that output sensible");
	if(!using_vesselblackboard)
		fatal(1,"At present agents using boats (tour operators and fishing vessels) only report via blackboards to %s, change the UsingVesselBlackBoard setting in parameter file or recode", name);
	if(!using_portblackboard)
		fatal(1,"At present ports only report via blackboards to %s, change the UsingPortBlackBoard setting in parameter file or recode", name);
    
	using_vensim = PGetI(PARAM_REQ, taxon, classname, "UsingVensim", NULL);
    
	/** Initialise arrays **/
	/* Create list of industry names */
	init_idustNames();
    
	/* Start creating parameter arrays and load the data */
	if (RegNames)
		Free(RegNames);
	RegNames = PGetNodes(taxon, classname, "subregions", NULL);
	if (!RegNames)
		fatal(1, "no subregions types to evaluate for %s", name);
	for (num_regions = 0; RegNames[num_regions]; num_regions++);
    
	if(ReDistrib) abort();  // was Free(ReDistrib);
	ReDistrib = (double ***)Calloc(num_regions, sizeof(double **));
	if(!ReDistrib) abort();
    
	if(region) abort ();   // was Free(region);
	region = (RegInfo *)Calloc(num_regions, sizeof(RegInfo));
	if(!region) abort();
    
	for(i=0; i<num_regions; i++){
		/* Load the parameters from a tbl file - first open the input tbl file */
		char *file = PGetS(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "subregions", RegNames[i], "prop_redistrib_tbl", NULL);
		MTBL *RedistribFile = new MTBL(file);
		if (!RedistribFile){
			fatal(1, "Failed to read-in %s", file);
		}
		char **RecieveCol = RedistribFile->GetCColumn(RedistribFile->GetColumnNum("RecievingSector"));
        
		/* Create the vector to store the parameters in */
		if(ReDistrib[i]) Free(ReDistrib[i]);
		ReDistrib[i] = (double **)Calloc(num_Industries, sizeof(double*));
        
		for(j=0; j<num_Industries; j++){
			if(ReDistrib[i][j]) Free(ReDistrib[i][j]);
			ReDistrib[i][j] = (double *)Calloc(num_Industries, sizeof(double));
            
			int cindx = RedistribFile->GetColumnNum(IndustNames[j]);
			double *weights = RedistribFile->GetFColumn(cindx);
			for(int k=0; k<num_Industries; k++){
				int rindex = GetEconRowIndex(num_Industries, IndustNames[k], RecieveCol);
				ReDistrib[i][j][k] = weights[rindex];
			}
		}
        
		//TODO: at some point we should allow for lat-long readin
		region[i].llcorner.x = PGetN(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "subregions", RegNames[i], "llcorner_x", NULL);
		region[i].llcorner.y = PGetN(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "subregions", RegNames[i], "llcorner_y", NULL);
		region[i].llcorner.z = 0.0;
		region[i].urcorner.x = PGetN(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "subregions", RegNames[i], "urcorner_x", NULL);
		region[i].urcorner.y = PGetN(PARAM_REQ | PARAM_NOU | PARAM_NOR, taxon, classname, "subregions", RegNames[i], "urcorner_y", NULL);
		region[i].urcorner.z = 0.0;
        
		delete RedistribFile;
	}
    
	/* Get interdependencies - now done at start of first time step (to make sure everything exists already) */
	dirty_cache_layer = 1;
    
	/* Create arrays */
	init_arrays();
    
	/* Create output file */
	tblfile = dump2tbl(tblfile, name, start_time);
    
	ReInsertTick(1); // insert first tick into queue
	return 1;
}

/* Create list of industry names for output purposes */
void Economy::init_idustNames()
{
	IndustNames = (char **) Calloc(num_Industries, sizeof(char*));
	//IndustNames = new char*[num_Industries ];
    
	for(int i=0; i<num_Industries; i++){
		IndustNames[i] = (char *) Calloc(100, sizeof(char*));
		switch(i){
            case accomod_id:
                strcpy(IndustNames[i] , "Accommodation");
                break;
            case tourism_id:
                strcpy(IndustNames[i] , "Tourism");
                break;
            case tours_id:
                strcpy(IndustNames[i] , "Tours");
                break;
            case farmstay_id:
                strcpy(IndustNames[i] , "Farmstay");
                break;
            case farms_id:
                strcpy(IndustNames[i] , "Farms");
                break;
            case fishery_id:
                strcpy(IndustNames[i] , "Fisheries");
                break;
            case oil_n_gas_id:
                strcpy(IndustNames[i] , "Oil-n-Gas");
                break;
            case ports_id:
                strcpy(IndustNames[i] , "Ports");
                break;
            case transport_id:
                strcpy(IndustNames[i] , "Transport");
                break;
            case construction_id:
                strcpy(IndustNames[i] , "Construction");
                break;
            case industrial_id:
                strcpy(IndustNames[i] , "Industrial");
                break;
            case warehouse_id:
                strcpy(IndustNames[i], "Warehouse");
                break;
            case retail_id:
                strcpy(IndustNames[i], "Retail");
                break;
            case office_id:
                strcpy(IndustNames[i], "Offices");
                break;
            case service_id:
                strcpy(IndustNames[i], "Services");
                break;
            case hospital_id:
                strcpy(IndustNames[i], "Hospital");
                break;
            case police_id:
                strcpy(IndustNames[i], "Police");
                break;
            default:
                fatal(1,"This industry not named for %s as yet - add code", name);
                break;
		}
	}
	return;
}

/* Create arrays */
void Economy::init_arrays()
{
	int i = 0, j = 0;
    
	if(EconomicValues) Free(EconomicValues);
	EconomicValues = (EconInfo *)Calloc(num_regions, sizeof(EconInfo));
	if(!EconomicValues) abort();
    
	if(Final) Free(Final);
	Final = (EconInfo *)Calloc(num_regions, sizeof(EconInfo));
	if(!Final) abort();
    
	if(Differences) Free(Differences);
	Differences = (EconInfo *)Calloc(num_regions, sizeof(EconInfo));
	if(!Differences) abort();
    
	if(Outcome) Free(Outcome);
	Outcome = (EconInfo *)Calloc(num_regions, sizeof(EconInfo));
	if(!Outcome) abort();
    
	if(LastValues) Free(LastValues);
	LastValues = (EconInfo *)Calloc(num_regions, sizeof(EconInfo));
	if(!LastValues) abort();
    
	if(Extra) Free(Extra);
	Extra = (EconInfo *)Calloc(num_regions, sizeof(EconInfo));
	if(!Extra) abort();
    
	if(Multipliers) Free(Multipliers);
	Multipliers = (EconInfo *)Calloc(num_regions, sizeof(EconInfo));
	if(!Multipliers) abort();
    
	if(MultiplierII) Free(MultiplierII);
	MultiplierII = (EconInfo *)Calloc(num_regions, sizeof(EconInfo));
	if(!MultiplierII) abort();
    
	for(i=0; i<num_regions; i++){
		if(EconomicValues[i].Production) Free(EconomicValues[i].Production);
		EconomicValues[i].Production = (double *)Calloc(num_Industries,sizeof(double));
		if(!EconomicValues[i].Production) abort();
        
		if(Final[i].Production) Free(Final[i].Production);
		Final[i].Production = (double *)Calloc(num_Industries,sizeof(double));
		if(!Final[i].Production) abort();
        
		if(Differences[i].Production) Free(Differences[i].Production);
		Differences[i].Production = (double *)Calloc(num_Industries,sizeof(double));
		if(!Differences[i].Production) abort();
        
		if(Outcome[i].Production) Free(Outcome[i].Production);
		Outcome[i].Production = (double *)Calloc(num_Industries,sizeof(double));
		if(!Outcome[i].Production) abort();
        
		if(LastValues[i].Production) Free(LastValues[i].Production);
		LastValues[i].Production = (double *)Calloc(num_Industries,sizeof(double));
		if(!LastValues[i].Production) abort();
        
		if(Extra[i].Production) Free(Extra[i].Production);
		Extra[i].Production = (double *)Calloc(num_Industries,sizeof(double));
		if(!Extra[i].Production) abort();
        
		if(Multipliers[i].Production) Free(Multipliers[i].Production);
		Multipliers[i].Production = (double *)Calloc(num_Industries,sizeof(double));
		if(!Multipliers[i].Production) abort();
        
		if(MultiplierII[i].Production) Free(MultiplierII[i].Production);
		MultiplierII[i].Production = (double *)Calloc(num_Industries,sizeof(double));
		if(!MultiplierII[i].Production) abort();
        
		if(EconomicValues[i].ValueAdded) Free(EconomicValues[i].ValueAdded);
		EconomicValues[i].ValueAdded = (double *)Calloc(num_Industries,sizeof(double));
		if(!EconomicValues[i].ValueAdded) abort();
        
		if(Final[i].ValueAdded) Free(Final[i].ValueAdded);
		Final[i].ValueAdded = (double *)Calloc(num_Industries,sizeof(double));
		if(!Final[i].ValueAdded) abort();
        
		if(Differences[i].ValueAdded) Free(Differences[i].ValueAdded);
		Differences[i].ValueAdded = (double *)Calloc(num_Industries,sizeof(double));
		if(!Differences[i].ValueAdded) abort();
        
		if(Outcome[i].ValueAdded) Free(Outcome[i].ValueAdded);
		Outcome[i].ValueAdded = (double *)Calloc(num_Industries,sizeof(double));
		if(!Outcome[i].ValueAdded) abort();
        
		if(LastValues[i].ValueAdded) Free(LastValues[i].ValueAdded);
		LastValues[i].ValueAdded = (double *)Calloc(num_Industries,sizeof(double));
		if(!LastValues[i].ValueAdded) abort();
        
		if(Extra[i].ValueAdded) Free(Extra[i].ValueAdded);
		Extra[i].ValueAdded = (double *)Calloc(num_Industries,sizeof(double));
		if(!Extra[i].ValueAdded) abort();
        
		if(Multipliers[i].ValueAdded) Free(Multipliers[i].ValueAdded);
		Multipliers[i].ValueAdded = (double *)Calloc(num_Industries,sizeof(double));
		if(!Multipliers[i].ValueAdded) abort();
        
		if(MultiplierII[i].ValueAdded) Free(MultiplierII[i].ValueAdded);
		MultiplierII[i].ValueAdded = (double *)Calloc(num_Industries,sizeof(double));
		if(!MultiplierII[i].ValueAdded) abort();
        
		if(EconomicValues[i].Employment) Free(EconomicValues[i].Employment);
		EconomicValues[i].Employment = (double *)Calloc(num_Industries,sizeof(double));
		if(!EconomicValues[i].Employment) abort();
        
		if(Final[i].Employment) Free(Final[i].Employment);
		Final[i].Employment = (double *)Calloc(num_Industries,sizeof(double));
		if(!Final[i].Employment) abort();
        
		if(Differences[i].Employment) Free(Differences[i].Employment);
		Differences[i].Employment = (double *)Calloc(num_Industries,sizeof(double));
		if(!Differences[i].Employment) abort();
        
		if(Outcome[i].Employment) Free(Outcome[i].Employment);
		Outcome[i].Employment = (double *)Calloc(num_Industries,sizeof(double));
		if(!Outcome[i].Employment) abort();
        
		if(LastValues[i].Employment) Free(LastValues[i].Employment);
		LastValues[i].Employment = (double *)Calloc(num_Industries,sizeof(double));
		if(!LastValues[i].Employment) abort();
        
		if(Extra[i].Employment) Free(Extra[i].Employment);
		Extra[i].Employment = (double *)Calloc(num_Industries,sizeof(double));
		if(!Extra[i].Employment) abort();
        
		if(Multipliers[i].Employment) Free(Multipliers[i].Employment);
		Multipliers[i].Employment = (double *)Calloc(num_Industries,sizeof(double));
		if(!Multipliers[i].Employment) abort();
        
		if(MultiplierII[i].Employment) Free(MultiplierII[i].Employment);
		MultiplierII[i].Employment = (double *)Calloc(num_Industries,sizeof(double));
		if(!MultiplierII[i].Employment) abort();
        
		if(EconomicValues[i].Income) Free(EconomicValues[i].Income);
		EconomicValues[i].Income = (double *)Calloc(num_Industries,sizeof(double));
		if(!EconomicValues[i].Income) abort();
        
		if(Final[i].Income) Free(Final[i].Income);
		Final[i].Income = (double *)Calloc(num_Industries,sizeof(double));
		if(!Final[i].Income) abort();
        
		if(Differences[i].Income) Free(Differences[i].Income);
		Differences[i].Income = (double *)Calloc(num_Industries,sizeof(double));
		if(!Differences[i].Income) abort();
        
		if(Outcome[i].Income) Free(Outcome[i].Income);
		Outcome[i].Income = (double *)Calloc(num_Industries,sizeof(double));
		if(!Outcome[i].Income) abort();
        
		if(LastValues[i].Income) Free(LastValues[i].Income);
		LastValues[i].Income = (double *)Calloc(num_Industries,sizeof(double));
		if(!LastValues[i].Income) abort();
        
		if(Extra[i].Income) Free(Extra[i].Income);
		Extra[i].Income = (double *)Calloc(num_Industries,sizeof(double));
		if(!Extra[i].Income) abort();
        
		if(Multipliers[i].Income) Free(Multipliers[i].Income);
		Multipliers[i].Income = (double *)Calloc(num_Industries,sizeof(double));
		if(!Multipliers[i].Income) abort();
        
		if(MultiplierII[i].Income) Free(MultiplierII[i].Income);
		MultiplierII[i].Income = (double *)Calloc(num_Industries,sizeof(double));
		if(!MultiplierII[i].Income) abort();
        
		// Load initial conditions
		LastValues[i].Production[accomod_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "accommodation", "production", "start_year", NULL);
		LastValues[i].Production[tourism_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tourism", "production", "start_year", NULL);
		LastValues[i].Production[tours_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tours", "production", "start_year", NULL);
		LastValues[i].Production[farmstay_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farmstay", "production", "start_year", NULL);
		LastValues[i].Production[farms_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farms", "production", "start_year", NULL);
		LastValues[i].Production[fishery_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "fishery", "production", "start_year", NULL);
		LastValues[i].Production[oil_n_gas_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "oil_n_gas", "production", "start_year", NULL);
		LastValues[i].Production[ports_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "ports", "production", "start_year", NULL);
		LastValues[i].Production[transport_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "transport", "production", "start_year", NULL);
		LastValues[i].Production[construction_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "construction", "production", "start_year", NULL);
		LastValues[i].Production[industrial_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "industrial", "production", "start_year", NULL);
		LastValues[i].Production[warehouse_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "warehouse", "production", "start_year", NULL);
		LastValues[i].Production[retail_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "retail", "production", "start_year", NULL);
		LastValues[i].Production[office_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "office", "production", "start_year", NULL);
		LastValues[i].Production[service_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "service", "production", "start_year", NULL);
		LastValues[i].Production[hospital_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "hospital", "production", "start_year", NULL);
		LastValues[i].Production[police_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "police", "production", "start_year", NULL);
        
		LastValues[i].ValueAdded[accomod_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "accommodation", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[tourism_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tourism", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[tours_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tours", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[farmstay_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farmstay", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[farms_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farms", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[fishery_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "fishery", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[oil_n_gas_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "oil_n_gas", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[ports_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "ports", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[transport_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "transport", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[construction_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "construction", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[industrial_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "industrial", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[warehouse_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "warehouse", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[retail_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "retail", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[office_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "office", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[service_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "service", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[hospital_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "hospital", "valueadded", "start_year", NULL);
		LastValues[i].ValueAdded[police_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "police", "valueadded", "start_year", NULL);
        
		LastValues[i].Employment[accomod_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "accommodation", "employment", "start_year", NULL);
		LastValues[i].Employment[tourism_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tourism", "employment", "start_year", NULL);
		LastValues[i].Employment[tours_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tours", "employment", "start_year", NULL);
		LastValues[i].Employment[farmstay_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farmstay", "employment", "start_year", NULL);
		LastValues[i].Employment[farms_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farms", "employment", "start_year", NULL);
		LastValues[i].Employment[fishery_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "fishery", "employment", "start_year", NULL);
		LastValues[i].Employment[oil_n_gas_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "oil_n_gas", "employment", "start_year", NULL);
		LastValues[i].Employment[ports_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "ports", "employment", "start_year", NULL);
		LastValues[i].Employment[transport_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "transport", "employment", "start_year", NULL);
		LastValues[i].Employment[construction_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "construction", "employment", "start_year", NULL);
		LastValues[i].Employment[industrial_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "industrial", "employment", "start_year", NULL);
		LastValues[i].Employment[warehouse_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "warehouse", "employment", "start_year", NULL);
		LastValues[i].Employment[retail_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "retail", "employment", "start_year", NULL);
		LastValues[i].Employment[office_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "office", "employment", "start_year", NULL);
		LastValues[i].Employment[service_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "service", "employment", "start_year", NULL);
		LastValues[i].Employment[hospital_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "hospital", "employment", "start_year", NULL);
		LastValues[i].Employment[police_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "police", "employment", "start_year", NULL);
        
		LastValues[i].Income[accomod_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "accommodation", "income", "start_year", NULL);
		LastValues[i].Income[tourism_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tourism", "income", "start_year", NULL);
		LastValues[i].Income[tours_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tours", "income", "start_year", NULL);
		LastValues[i].Income[farmstay_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farmstay", "income", "start_year", NULL);
		LastValues[i].Income[farms_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farms", "income", "start_year", NULL);
		LastValues[i].Income[fishery_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "fishery", "income", "start_year", NULL);
		LastValues[i].Income[oil_n_gas_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "oil_n_gas", "income", "start_year", NULL);
		LastValues[i].Income[ports_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "ports", "income", "start_year", NULL);
		LastValues[i].Income[transport_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "transport", "income", "start_year", NULL);
		LastValues[i].Income[construction_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "construction", "income", "start_year", NULL);
		LastValues[i].Income[industrial_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "industrial", "income", "start_year", NULL);
		LastValues[i].Income[warehouse_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "warehouse", "income", "start_year", NULL);
		LastValues[i].Income[retail_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "retail", "income", "start_year", NULL);
		LastValues[i].Income[office_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "office", "income", "start_year", NULL);
		LastValues[i].Income[service_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "service", "income", "start_year", NULL);
		LastValues[i].Income[hospital_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "hospital", "income", "start_year", NULL);
		LastValues[i].Income[police_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "police", "income", "start_year", NULL);
        
		Multipliers[i].Production[accomod_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "accommodation", "production", "multiplier", NULL);
		Multipliers[i].Production[tourism_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tourism", "production", "multiplier", NULL);
		Multipliers[i].Production[tours_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tours", "production", "multiplier", NULL);
		Multipliers[i].Production[farmstay_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farmstay", "production", "multiplier", NULL);
		Multipliers[i].Production[farms_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farms", "production", "multiplier", NULL);
		Multipliers[i].Production[fishery_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "fishery", "production", "multiplier", NULL);
		Multipliers[i].Production[oil_n_gas_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "oil_n_gas", "production", "multiplier", NULL);
		Multipliers[i].Production[ports_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "ports", "production", "multiplier", NULL);
		Multipliers[i].Production[transport_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "transport", "production", "multiplier", NULL);
		Multipliers[i].Production[construction_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "construction", "production", "multiplier", NULL);
		Multipliers[i].Production[industrial_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "industrial", "production", "multiplier", NULL);
		Multipliers[i].Production[warehouse_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "warehouse", "production", "multiplier", NULL);
		Multipliers[i].Production[retail_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "retail", "production", "multiplier", NULL);
		Multipliers[i].Production[office_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "office", "production", "multiplier", NULL);
		Multipliers[i].Production[service_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "service", "production", "multiplier", NULL);
		Multipliers[i].Production[hospital_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "hospital", "production", "multiplier", NULL);
		Multipliers[i].Production[police_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "police", "production", "multiplier", NULL);
        
		Multipliers[i].ValueAdded[accomod_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "accommodation", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[tourism_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tourism", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[tours_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tours", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[farmstay_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farmstay", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[farms_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farms", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[fishery_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "fishery", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[oil_n_gas_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "oil_n_gas", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[ports_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "ports", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[transport_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "transport", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[construction_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "construction", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[industrial_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "industrial", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[warehouse_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "warehouse", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[retail_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "retail", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[office_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "office", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[service_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "service", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[hospital_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "hospital", "valueadded", "multiplier", NULL);
		Multipliers[i].ValueAdded[police_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "police", "valueadded", "multiplier", NULL);
        
		Multipliers[i].Employment[accomod_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "accommodation", "employment", "multiplier", NULL);
		Multipliers[i].Employment[tourism_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tourism", "employment", "multiplier", NULL);
		Multipliers[i].Employment[tours_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tours", "employment", "multiplier", NULL);
		Multipliers[i].Employment[farmstay_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farmstay", "employment", "multiplier", NULL);
		Multipliers[i].Employment[farms_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farms", "employment", "multiplier", NULL);
		Multipliers[i].Employment[fishery_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "fishery", "employment", "multiplier", NULL);
		Multipliers[i].Employment[oil_n_gas_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "oil_n_gas", "employment", "multiplier", NULL);
		Multipliers[i].Employment[ports_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "ports", "employment", "multiplier", NULL);
		Multipliers[i].Employment[transport_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "transport", "employment", "multiplier", NULL);
		Multipliers[i].Employment[construction_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "construction", "employment", "multiplier", NULL);
		Multipliers[i].Employment[industrial_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "industrial", "employment", "multiplier", NULL);
		Multipliers[i].Employment[warehouse_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "warehouse", "employment", "multiplier", NULL);
		Multipliers[i].Employment[retail_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "retail", "employment", "multiplier", NULL);
		Multipliers[i].Employment[office_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "office", "employment", "multiplier", NULL);
		Multipliers[i].Employment[service_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "service", "employment", "multiplier", NULL);
		Multipliers[i].Employment[hospital_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "hospital", "employment", "multiplier", NULL);
		Multipliers[i].Employment[police_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "police", "employment", "multiplier", NULL);
        
		Multipliers[i].Income[accomod_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "accommodation", "income", "multiplier", NULL);
		Multipliers[i].Income[tourism_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tourism", "income", "multiplier", NULL);
		Multipliers[i].Income[tours_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tours", "income", "multiplier", NULL);
		Multipliers[i].Income[farmstay_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farmstay", "income", "multiplier", NULL);
		Multipliers[i].Income[farms_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farms", "income", "multiplier", NULL);
		Multipliers[i].Income[fishery_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "fishery", "income", "multiplier", NULL);
		Multipliers[i].Income[oil_n_gas_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "oil_n_gas", "income", "multiplier", NULL);
		Multipliers[i].Income[ports_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "ports", "income", "multiplier", NULL);
		Multipliers[i].Income[transport_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "transport", "income", "multiplier", NULL);
		Multipliers[i].Income[construction_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "construction", "income", "multiplier", NULL);
		Multipliers[i].Income[industrial_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "industrial", "income", "multiplier", NULL);
		Multipliers[i].Income[warehouse_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "warehouse", "income", "multiplier", NULL);
		Multipliers[i].Income[retail_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "retail", "income", "multiplier", NULL);
		Multipliers[i].Income[office_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "office", "income", "multiplier", NULL);
		Multipliers[i].Income[service_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "service", "income", "multiplier", NULL);
		Multipliers[i].Income[hospital_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "hospital", "income", "multiplier", NULL);
		Multipliers[i].Income[police_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "police", "income", "multiplier", NULL);
        
		MultiplierII[i].Production[accomod_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "accommodation", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[tourism_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tourism", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[tours_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tours", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[farmstay_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farmstay", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[farms_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farms", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[fishery_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "fishery", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[oil_n_gas_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "oil_n_gas", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[ports_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "ports", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[transport_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "transport", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[construction_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "construction", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[industrial_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "industrial", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[warehouse_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "warehouse", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[retail_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "retail", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[office_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "office", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[service_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "service", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[hospital_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "hospital", "production", "multiplier_type2", NULL);
		MultiplierII[i].Production[police_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "police", "production", "multiplier_type2", NULL);
        
		MultiplierII[i].ValueAdded[accomod_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "accommodation", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[tourism_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tourism", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[tours_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tours", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[farmstay_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farmstay", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[farms_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farms", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[fishery_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "fishery", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[oil_n_gas_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "oil_n_gas", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[ports_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "ports", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[transport_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "transport", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[construction_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "construction", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[industrial_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "industrial", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[warehouse_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "warehouse", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[retail_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "retail", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[office_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "office", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[service_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "service", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[hospital_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "hospital", "valueadded", "multiplier_type2", NULL);
		MultiplierII[i].ValueAdded[police_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "police", "valueadded", "multiplier_type2", NULL);
        
		MultiplierII[i].Employment[accomod_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "accommodation", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[tourism_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tourism", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[tours_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tours", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[farmstay_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farmstay", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[farms_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farms", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[fishery_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "fishery", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[oil_n_gas_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "oil_n_gas", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[ports_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "ports", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[transport_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "transport", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[construction_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "construction", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[industrial_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "industrial", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[warehouse_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "warehouse", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[retail_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "retail", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[office_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "office", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[service_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "service", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[hospital_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "hospital", "employment", "multiplier_type2", NULL);
		MultiplierII[i].Employment[police_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "police", "employment", "multiplier_type2", NULL);
        
		MultiplierII[i].Income[accomod_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "accommodation", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[tourism_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tourism", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[tours_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "tours", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[farmstay_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farmstay", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[farms_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "farms", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[fishery_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "fishery", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[oil_n_gas_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "oil_n_gas", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[ports_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "ports", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[transport_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "transport", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[construction_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "construction", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[industrial_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "industrial", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[warehouse_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "warehouse", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[retail_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "retail", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[office_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "office", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[service_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "service", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[hospital_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "hospital", "income", "multiplier_type2", NULL);
		MultiplierII[i].Income[police_id] = PGetN(PARAM_REQ | PARAM_NOU, taxon, classname, "subregions", RegNames[i], "police", "income", "multiplier_type2", NULL);
        
		// Initialise the rest
		for(j=0; j<num_Industries; j++){
			Final[i].Production[j] = 0.0;
			Differences[i].Production[j] = 0.0;
			Outcome[i].Production[j] = 0.0;
			LastValues[i].Production[j] = 0.0;
			Extra[i].Production[j] = 0.0;
            
			Final[i].ValueAdded[j] = 0.0;
			Differences[i].ValueAdded[j] = 0.0;
			Outcome[i].ValueAdded[j] = 0.0;
			LastValues[i].ValueAdded[j] = 0.0;
			Extra[i].ValueAdded[j] = 0.0;
            
			Final[i].Employment[j] = 0.0;
			Differences[i].Employment[j] = 0.0;
			Outcome[i].Employment[j] = 0.0;
			LastValues[i].Employment[j] = 0.0;
			Extra[i].Employment[j] = 0.0;
            
			Final[i].Income[j] = 0.0;
			Differences[i].Income[j] = 0.0;
			Outcome[i].Income[j] = 0.0;
			LastValues[i].Income[j] = 0.0;
			Extra[i].Income[j] = 0.0;
		}
	}
    
	return;
}

/* Load interdependent agents */
void Economy::init_agentlists()
{
	int i = 0;
	int k = 0;
	int ncount = 0;
	int *temp = 0;
	int origcounter = 0;
	int ncounter = 0;
    
	if(!using_vensim) {
		num_tourism_ops = 0;
		if(temp) Free(temp);
		temp = FindAgentsByClass(CLASS_TOURISTMANAGER, &ncounter);
        
		// Sort out subregions in the TouristManager agent(s)
		int new_num_tourism_ops = 0;
		int nsub = 0;
		for(int nt=0; nt<ncounter; nt++){
			if(temp[nt] < 0) abort();
			nsub = TouristManager::GetNumSubregions(KID(temp[nt]));
			new_num_tourism_ops += nsub; // Update new total - as can have multiple subregions per touristmanager agent
		}
		num_tourism_ops = new_num_tourism_ops;
        
		origcounter = num_tourism_ops;
		if(!num_tourism_ops) num_tourism_ops = 1;
        
		if(ATouristAcc) abort();	// was Free(ATouristAcc);
		ATouristAcc = (AgentInfo *)Calloc(num_tourism_ops,sizeof(AgentInfo));
		if(!ATouristAcc) abort();
        
		if(ATourist) abort();		// was Free(ATourist);
		ATourist = (AgentInfo *)Calloc(num_tourism_ops,sizeof(AgentInfo));
		if(!ATourist) abort();
        
		num_tourism_ops = origcounter;
        
		// Sort out subregions in the TouristManager agent(s)
		new_num_tourism_ops = 0;
		for(int nt=0; nt<ncounter; nt++){
			if(temp[nt] < 0) abort();
			nsub = TouristManager::GetNumSubregions(KID(temp[nt]));
			for(int ns=0; ns<nsub; ns++){
				k = new_num_tourism_ops + ns;
				ATouristAcc[k].agentid = temp[nt];		// As each touristmanager agent exists only once, so need to link all relevant subregions to it
				ATouristAcc[k].region_id = load_tourist_region(ATouristAcc[k].agentid, ns);	// Now get the location
			}
			new_num_tourism_ops += nsub; // Update new total - as can have multiple subregions per touristmanager agent
		}
        
		for(k=0; k<num_tourism_ops; k++){
			// For accommodation
			// Create data structures
			if(!load_tourist_layers("TourismAgent", "accommodation", "production", ATouristAcc[k].agentid, &ATouristAcc[k].production_id)){
				fatal(1,"Failed to find production layer of tourist agent for %s", name);
			}
			if(!load_tourist_layers("TourismAgent", "accommodation", "valueadded", ATouristAcc[k].agentid, &ATouristAcc[k].valueadded_id)){
				fatal(1,"Failed to find production layer of tourist agent for %s", name);
			}
			if(!load_tourist_layers("TourismAgent", "accommodation", "employment", ATouristAcc[k].agentid, &ATouristAcc[k].employment_id)){
				fatal(1,"Failed to find production layer of tourist agent for %s", name);
			}
			if(!load_tourist_layers("TourismAgent", "accommodation", "income", ATouristAcc[k].agentid, &ATouristAcc[k].income_id)){
				fatal(1,"Failed to find production layer of tourist agent for %s", name);
			}
			GetClassName(ATouristAcc[k].agentid, &ATouristAcc[k].classname, &ATouristAcc[k].name);
            
			// For tourism activities
			ATourist[k].agentid = ATouristAcc[k].agentid;
			ATourist[k].region_id = ATouristAcc[k].region_id;
			GetClassName(ATourist[k].agentid, &ATourist[k].classname, &ATourist[k].name);
            
			if(!load_tourist_layers("TourismAgent", "tourism", "production", ATourist[k].agentid, &ATourist[k].production_id)){
				fatal(1,"Failed to find production layer of tourist agent for %s", name);
			}
			if(!load_tourist_layers("TourismAgent", "tourism", "valueadded", ATourist[k].agentid, &ATourist[k].valueadded_id)){
				fatal(1,"Failed to find production layer of tourist agent for %s", name);
			}
			if(!load_tourist_layers("TourismAgent", "tourism", "employment", ATourist[k].agentid, &ATourist[k].employment_id)){
				fatal(1,"Failed to find production layer of tourist agent for %s", name);
			}
			if(!load_tourist_layers("TourismAgent", "tourism", "income", ATourist[k].agentid, &ATourist[k].income_id)){
				fatal(1,"Failed to find production layer of tourist agent for %s", name);
			}
		}
        
	} else {
		// Using vensim agents
        
		num_vensim = 0;
		if(temp) Free(temp);
		temp = FindAgentsByClass(CLASS_VENSIMTOURISM, &num_vensim);
        
		if (!num_vensim)
			fatal(1,"%s using_vensim on, but could find no vensim agents", name);
        
		origcounter = num_vensim;
		if(!num_vensim) num_vensim = 1;
        
		free_AgentVenInfo(AAcc, num_vensim);
		AAcc = (AgentVenInfo *)Calloc(num_vensim,sizeof(AgentVenInfo));
		if(!AAcc) abort();
        
		free_AgentVenInfo(AVen, num_vensim);
		AVen = (AgentVenInfo *)Calloc(num_vensim,sizeof(AgentVenInfo));
		if(!AVen) abort();
        
		num_vensim = origcounter;
        
		for(k=0; k<num_vensim; k++){
			if(temp[k] < 0) abort();
			if(AVen[k].region_id) Free(AVen[k].region_id);
			AVen[k].region_id = (int *)Calloc(num_regions,sizeof(int));
			if(!AVen[k].region_id) abort();
            
			if(AAcc[k].region_id) Free(AAcc[k].region_id);
			AAcc[k].region_id = (int *)Calloc(num_regions,sizeof(int));
			if(!AAcc[k].region_id) abort();
            
			// For accommodation
			AAcc[k].agentid = temp[k];
			load_vensim_regions(AAcc[k].agentid, k);
			if(!load_details("VensimAgent", "accommodation", "production", AAcc[k].agentid, &AAcc[k].production_id)){
				fatal(1,"Failed to find production layer of vensim agent for %s", name);
			}
			if(!load_details("VensimAgent", "accommodation", "valueadded", AAcc[k].agentid, &AAcc[k].valueadded_id)){
				fatal(1,"Failed to find production layer of vensim agent for %s", name);
			}
			if(!load_details("VensimAgent", "accommodation", "employment", AAcc[k].agentid, &AAcc[k].employment_id)){
				fatal(1,"Failed to find production layer of vensim agent for %s", name);
			}
			if(!load_details("VensimAgent", "accommodation", "income", AAcc[k].agentid, &AAcc[k].income_id)){
				fatal(1,"Failed to find production layer of vensim agent for %s", name);
			}
			GetClassName(AAcc[k].agentid, &AAcc[k].classname, &AAcc[k].name);
            
			// For the other industries
			AVen[k].agentid = temp[k];
			GetClassName(AVen[k].agentid, &AVen[k].classname, &AVen[k].name);
            
			for(i=0; i<num_regions; i++){
				AVen[k].region_id[i] = AAcc[k].region_id[i];
			}
			if(!load_details("VensimAgent", "tourism", "production", AVen[k].agentid, &AVen[k].production_id)){
				fatal(1,"Failed to find production layer of vensim agent for %s", name);
			}
			if(!load_details("VensimAgent", "tourism", "valueadded", AVen[k].agentid, &AVen[k].valueadded_id)){
				fatal(1,"Failed to find production layer of vensim agent for %s", name);
			}
			if(!load_details("VensimAgent", "tourism", "employment", AVen[k].agentid, &AVen[k].employment_id)){
				fatal(1,"Failed to find production layer of vensim agent for %s", name);
			}
			if(!load_details("VensimAgent", "tourism", "income", AVen[k].agentid, &AVen[k].income_id)){
				fatal(1,"Failed to find production layer of vensim agent for %s", name);
			}
		}
	}
    
	num_tourboats = 0;
	if(temp) Free(temp);
	temp = FindAgentsByClass(CLASS_NGOPDUMMY, &num_tourboats);
    
	origcounter = num_tourboats;
	if(!num_tourboats) num_tourboats = 1;
    
	if(ATour) abort();	// was Free(ATour);
	ATour = (AgentInfo *)Calloc(num_tourboats,sizeof(AgentInfo));
	if(!ATour) abort();
    
	num_tourboats = origcounter;
    
	for(k=0; k<num_tourboats; k++){
		if(temp[k] < 0) abort();
		ATour[k].agentid = temp[k];
		ATour[k].region_id = load_tour_region(ATour[k].agentid);
		if(!using_vesselblackboard){
			if(!load_tour_layers("TourAgent", "production", ATour[k].agentid, &ATour[k].production_id)){
				fatal(1,"Failed to find production layer of tour boat agent for %s", name);
			}
			if(!load_tour_layers("TourAgent", "valueadded", ATour[k].agentid, &ATour[k].valueadded_id)){
				fatal(1,"Failed to find production layer of tour boat agent for %s", name);
			}
			if(!load_tour_layers("TourAgent", "employment", ATour[k].agentid, &ATour[k].employment_id)){
				fatal(1,"Failed to find production layer of tour boat agent for %s", name);
			}
			if(!load_tour_layers("TourAgent", "income", ATour[k].agentid, &ATour[k].income_id)){
				fatal(1,"Failed to find production layer of tour boat agent for %s", name);
			}
		}
		GetClassName(ATour[k].agentid, &ATour[k].classname, &ATour[k].name);
        
	}
    
	num_farms = 0;
	if(temp) Free(temp);
	temp = FindAgentsByClass(CLASS_FARMER, &num_farms);
    
	origcounter = num_farms;
	if(!num_farms) num_farms = 1;
    
	free_AgentInfo(AFarmStay, num_farms);
	AFarmStay = (AgentInfo *)Calloc(num_farms,sizeof(AgentInfo));
	if(!AFarmStay) abort();
    
	free_AgentInfo(AFarm, num_farms);
	AFarm = (AgentInfo *)Calloc(num_farms,sizeof(AgentInfo));
	if(!AFarm) abort();
    
	num_farms = origcounter;
    
	for(k=0; k<num_farms; k++){
		// For accommodation
		if(temp[k] < 0) abort();
		AFarmStay[k].agentid = temp[k];
		AFarmStay[k].region_id = load_farm_region(AFarmStay[k].agentid);
		if(!load_farmer_details("FarmerAgent", "tourism", "production", AFarmStay[k].agentid, &AFarmStay[k].production_id)){
			fatal(1,"Failed to find production layer of farm stay agent for %s", name);
		}
		if(!load_farmer_details("FarmerAgent", "tourism", "valueadded", AFarmStay[k].agentid, &AFarmStay[k].valueadded_id)){
			fatal(1,"Failed to find production layer of farm stay agent for %s", name);
		}
		if(!load_farmer_details("FarmerAgent", "tourism", "employment", AFarmStay[k].agentid, &AFarmStay[k].employment_id)){
			fatal(1,"Failed to find production layer of farm stay agent for %s", name);
		}
		if(!load_farmer_details("FarmerAgent", "tourism", "income", AFarmStay[k].agentid, &AFarmStay[k].income_id)){
			fatal(1,"Failed to find production layer of farm stay agent for %s", name);
		}
		GetClassName(AFarmStay[k].agentid, &AFarmStay[k].classname, &AFarmStay[k].name);
        
		// For the other industries
		AFarm[k].agentid = temp[k];
		AFarm[k].region_id = AFarmStay[k].region_id;
		GetClassName(AFarm[k].agentid, &AFarm[k].classname, &AFarm[k].name);
        
		if(!load_farmer_details("FarmerAgent", "farm", "production", AFarm[k].agentid, &AFarm[k].production_id)){
			fatal(1,"Failed to find production layer of farm agent for %s", name);
		}
		if(!load_farmer_details("FarmerAgent", "farm", "valueadded", AFarm[k].agentid, &AFarm[k].valueadded_id)){
			fatal(1,"Failed to find production layer of farm agent for %s", name);
		}
		if(!load_farmer_details("FarmerAgent", "farm", "employment", AFarm[k].agentid, &AFarm[k].employment_id)){
			fatal(1,"Failed to find production layer of farm agent for %s", name);
		}
		if(!load_farmer_details("FarmerAgent", "farm", "income", AFarm[k].agentid, &AFarm[k].income_id)){
			fatal(1,"Failed to find production layer of farm agent for %s", name);
		}
	}
    
	if(temp) Free(temp);
	num_brokers = 0;
	temp = FindAgentsByClass(CLASS_NGBROKERDUMMY, &num_brokers);
    
	origcounter = num_brokers;
	if(!num_brokers) num_brokers = 1;
    
	if(ABroker) abort();     //used to be Free(ABroker);
	ABroker = (AgentInfo *)Calloc(num_brokers,sizeof(AgentInfo));
	if(!ABroker) abort();
    
	num_brokers = origcounter;
    
	for(k=0; k<num_brokers; k++){
		if(temp[k] < 0) abort();
		ABroker[k].agentid = temp[k];
		ABroker[k].region_id = load_broker_region(ABroker[k].agentid);
		if(!using_vesselblackboard){
			if(!load_broker_layers("BrokerAgent", "production", ABroker[k].agentid, &ABroker[k].production_id)){
				fatal(1,"Failed to find production layer of fishing agent for %s", name);
			}
			if(!load_broker_layers("BrokerAgent", "valueadded", ABroker[k].agentid, &ABroker[k].valueadded_id)){
				fatal(1,"Failed to find production layer of fishing agent for %s", name);
			}
			if(!load_broker_layers("BrokerAgent", "employment", ABroker[k].agentid, &ABroker[k].employment_id)){
				fatal(1,"Failed to find production layer of fishing agent for %s", name);
			}
			if(!load_broker_layers("BrokerAgent", "income", ABroker[k].agentid, &ABroker[k].income_id)){
				fatal(1,"Failed to find production layer of fishing agent for %s", name);
			}
		}
		GetClassName(ABroker[k].agentid, &ABroker[k].classname, &ABroker[k].name);
	}
    
	num_oilplatforms = 0;
	if(temp) Free(temp);
	temp = FindAgentsByClass(CLASS_OILNGAS, &num_oilplatforms);
    
	origcounter = num_oilplatforms;
	if(!num_oilplatforms) num_oilplatforms = 1;
    
	free_AgentInfo(AOil, num_oilplatforms);
	AOil = (AgentInfo *)Calloc(num_oilplatforms,sizeof(AgentInfo));
	if(!AOil) abort();
    
	origcounter = num_oilplatforms;
    
	for(k=0; k<num_oilplatforms; k++){
		if(temp[k] < 0) abort();
		AOil[k].agentid = temp[k];
		AOil[k].region_id = load_oil_region(AOil[k].agentid);
		if(!load_oil_layers("OilAgent", "production", AOil[k].agentid, &AOil[k].production_id)){
			fatal(1,"Failed to find production layer of oil-n-gas agent for %s", name);
		}
		if(!load_oil_layers("OilAgent", "valueadded", AOil[k].agentid, &AOil[k].valueadded_id)){
			fatal(1,"Failed to find production layer of  oil-n-gas agent for %s", name);
		}
		if(!load_oil_layers("OilAgent", "employment", AOil[k].agentid, &AOil[k].employment_id)){
			fatal(1,"Failed to find production layer of  oil-n-gas agent for %s", name);
		}
		if(!load_oil_layers("OilAgent", "income", AOil[k].agentid, &AOil[k].income_id)){
			fatal(1,"Failed to find production layer of  oil-n-gast agent for %s", name);
		}
        
		GetClassName(AOil[k].agentid, &AOil[k].classname, &AOil[k].name);
	}
    
	num_ports = 0;
	if(temp) Free(temp);
	temp = FindAgentsByClass(CLASS_PORT, &num_ports);
    
	origcounter = num_ports;
	if(!num_ports) num_ports = 1;
    
	free_AgentInfo(APort, num_ports);
	APort = (AgentInfo *)Calloc(num_ports,sizeof(AgentInfo));
	if(!APort) abort();
    
	num_ports = origcounter;
    
	for(k=0; k<num_ports; k++){
		if(temp[k] < 0) abort();
		APort[k].agentid = temp[k];
		APort[k].region_id = load_port_region(APort[k].agentid);
		if(!using_portblackboard){
			if(!load_port_layers("PortAgent", "production", APort[k].agentid, &APort[k].production_id)){
				fatal(1,"Failed to find production layer of port-n-gas agent for %s", name);
			}
			if(!load_port_layers("PortAgent", "valueadded", APort[k].agentid, &APort[k].valueadded_id)){
				fatal(1,"Failed to find production layer of  port-n-gas agent for %s", name);
			}
			if(!load_port_layers("PortAgent", "employment", APort[k].agentid, &APort[k].employment_id)){
				fatal(1,"Failed to find production layer of  port-n-gas agent for %s", name);
			}
			if(!load_port_layers("PortAgent", "income", APort[k].agentid, &APort[k].income_id)){
				fatal(1,"Failed to find production layer of  port-n-gast agent for %s", name);
			}
		}
		GetClassName(APort[k].agentid, &APort[k].classname, &APort[k].name);
        
	}
    
	num_transport = 0;
	if(temp) Free(temp);
	temp = FindAgentsByClass(CLASS_TRUCKCO, &num_transport);
    
	origcounter = num_transport;
	if(!num_transport) num_transport = 1;
    
	free_AgentInfo(ATransport, num_transport);
	ATransport = (AgentInfo *)Calloc(num_transport,sizeof(AgentInfo));
	if(!ATransport) abort();
    
	num_transport = origcounter;
    
	for(k=0; k<num_transport; k++){
		if(temp[k] < 0) abort();
		ATransport[k].agentid = temp[k];
		ATransport[k].region_id = load_transport_region(ATransport[k].agentid);
		if(!load_transport_layers("TransportAgent", "production", ATransport[k].agentid, &ATransport[k].production_id)){
			fatal(1,"Failed to find production layer of port-n-gas agent for %s", name);
		}
		if(!load_transport_layers("TransportAgent", "valueadded", ATransport[k].agentid, &ATransport[k].valueadded_id)){
			fatal(1,"Failed to find production layer of  port-n-gas agent for %s", name);
		}
		if(!load_transport_layers("TransportAgent", "employment", ATransport[k].agentid, &ATransport[k].employment_id)){
			fatal(1,"Failed to find production layer of  port-n-gas agent for %s", name);
		}
		if(!load_transport_layers("TransportAgent", "income", ATransport[k].agentid, &ATransport[k].income_id)){
			fatal(1,"Failed to find production layer of  port-n-gast agent for %s", name);
		}
        
		GetClassName(ATransport[k].agentid, &ATransport[k].classname, &ATransport[k].name);
        
	}
    
	if(temp) Free(temp);
	num_urban = 0;
	temp = FindAgentsByClass(CLASS_URBAN, &num_urban);
    
	origcounter = num_urban;
	if(!num_urban) num_urban = 1;
    
	if(AOther){
		for(k = 0; k < num_urban; k++){
			if(AOther[k].classname) Free(AOther[k].classname);
			if(AOther[k].name) Free(AOther[k].name);
			if(AOther[k].sector_id) Free(AOther[k].sector_id);
		}
	}
	AOther = (UAInfo *)Calloc(num_urban,sizeof(UAInfo));
	if(!AOther) abort();
    
	num_urban = origcounter;
    
	if (DetailNames){
		Free(DetailNames);
	}
	DetailNames = PGetNodes(taxon, classname, "UrbanAgent", NULL);
	if (!DetailNames)
		fatal(1, "no urban industries to evaluate for %s", name);
	for (ncount = 0; DetailNames[ncount]; ncount++);
	if(ncount != (num_Industries-construction_id))
		fatal(1,"Mismatch between needed sector list and what has been given in parameter file for %s",name);
    
	for(k=0; k<num_urban; k++){
		if(temp[k] < 0) abort();
		if(AOther[k].sector_id) Free(AOther[k].sector_id);
		AOther[k].sector_id = (int *)Calloc(ncount,sizeof(int));
		if(!AOther[k].sector_id) abort();
        
		AOther[k].agentid = temp[k]; // Just duplicate same agentid for all the industries covered in the urban agent
		AOther[k].region_id = load_urban_region(AOther[k].agentid);
        
		for(i=0; i<ncount; i++){
			if(!load_urban_details("UrbanAgent", DetailNames[i], "production", AOther[k].agentid, &AOther[k].sector_id[i], &AOther[k].production_id)){
				fatal(1,"Failed to find production layer of port-n-gas agent for %s", name);
			}
			if(!load_urban_details("UrbanAgent", DetailNames[i], "valueadded", AOther[k].agentid, &AOther[k].sector_id[i], &AOther[k].valueadded_id)){
				fatal(1,"Failed to find production layer of  port-n-gas agent for %s", name);
			}
			if(!load_urban_details("UrbanAgent", DetailNames[i], "employment", AOther[k].agentid, &AOther[k].sector_id[i], &AOther[k].employment_id)){
				fatal(1,"Failed to find production layer of  port-n-gas agent for %s", name);
			}
			if(!load_urban_details("UrbanAgent", DetailNames[i], "income", AOther[k].agentid, &AOther[k].sector_id[i], &AOther[k].income_id)){
				fatal(1,"Failed to find production layer of  port-n-gast agent for %s", name);
			}
		}
		GetClassName(AOther[k].agentid, &AOther[k].classname, &AOther[k].name);
        
	}
    
	if(using_blackboard){
		// Load blackboard names for other sectors
		if(AOtherNames) abort();   // was Free(AOtherNames);
		AOtherNames = (BNameInfo *)Calloc(num_Industries,sizeof(BNameInfo));
		if(!AOtherNames) abort();
        
		for(k=0; k<num_Industries; k++){
			AOtherNames[k].prodname = (char*)Malloc(strlen(IndustNames[k])+10);
			if (!AOtherNames[k].prodname) abort();
			sprintf(AOtherNames[k].prodname,"%sProduction", IndustNames[k]);
            
			AOtherNames[k].valname = (char*)Malloc(strlen(IndustNames[k])+10);
			if (!AOtherNames[k].valname) abort();
			sprintf(AOtherNames[k].valname,"%sValueAdd", IndustNames[k]);
            
			AOtherNames[k].employname = (char*)Malloc(strlen(IndustNames[k])+10);
			if (!AOtherNames[k].employname) abort();
			sprintf(AOtherNames[k].employname,"%sEmployment", IndustNames[k]);
            
			AOtherNames[k].incomename = (char*)Malloc(strlen(IndustNames[k])+10);
			if (!AOtherNames[k].incomename) abort();
			sprintf(AOtherNames[k].incomename,"%sIncome", IndustNames[k]);
		}
        
	}
	if(temp) Free(temp);
	return;
}

/*----   Routine to load inter agent dependency details */
int Economy::load_details(char *varagent ,char *var, char *det, int xid, int *layer)
{
	char key[256];
	snprintf(key,256,"%s_%s", det, var);
	char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, key, NULL);
	if (lstr) {
		*layer = VensimTourism::GetDetailNum(KID(xid), lstr);
		if (*layer < 0) fatal(1, "%s cannot find layer %s in agent %s", name, lstr, varagent);
		return 1;
	}
	else {
		double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, key, NULL);
		if ( (l < 0) || (l >= VensimTourism::GetNumDetails( KID( xid ) ) )){
			fatal( 1, "%s invalid layer in agent %s", name, varagent );
		}
		*layer = (int)l;
		return 1;
	}
	abort();
	return 0;
}

int Economy::load_farmer_details(char *varagent ,char *var, char *det, int xid, int *layer)
{
	char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, var, det, NULL);
	if (lstr) {
		*layer = Farmer::GetLayerNum(KID(xid), lstr);
		if (*layer < 0) fatal(1, "%s cannot find layer %s in agent %s", name, lstr, varagent);
		return 1;
	}
	else {
		double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, var, det, NULL);
		if ( (l < 0) || (l >= Farmer::GetNumLayers( KID( xid ) ) )){
			fatal( 1, "%s invalid layer in agent %s", name, varagent );
		}
		*layer = (int)l;
		return 1;
	}
	abort();
	return 0;
}

int Economy::load_tourist_layers(char *varagent ,char *var, char *det, int xid, int *layer)
{
	char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, var, det, NULL);
	if (lstr) {
		*layer = TouristManager::GetLayerNum(KID(xid), lstr);
		if (*layer < 0) fatal(1, "%s cannot find layer %s in agent %s", name, lstr, varagent);
		return 1;
	}
	else {
		double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, var, det, NULL);
		if ( (l < 0) || (l >= TouristManager::GetNumLayers( KID( xid ) ) )){
			fatal( 1, "%s invalid layer in agent %s", name, varagent );
		}
		*layer = (int)l;
		return 1;
	}
	abort();
	return 0;
}

int Economy::load_tour_layers(char *varagent ,char *var, int xid, int *layer)
{
	fatal(1,"The ngopdummy class does not yet have layers so must use blackbooks for now in %s\n", name);
	/*
     char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, var, NULL);
     if (lstr) {
     *layer = TourOperator::GetLayerNum(KID(xid), lstr);
     if (*layer < 0) fatal(1, "%s cannot find layer %s in agent %s", name, lstr, varagent);
     return 1;
     }
     else {
     double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, var, NULL);
     if ( (l < 0) || (l >= TourOperator::GetNumLayers( KID( xid ) ) )){
     fatal( 1, "%s invalid layer in agent %s", name, varagent );
     }
     *layer = (int)l;
     return 1;
     }
     */
	abort();
	return 0;
}

int Economy::load_broker_layers(char *varagent ,char *var, int xid, int *layer)
{
	fatal(1,"The ngbrokerdummy class does not yet have layers so must use blackbooks for now in %s\n", name);
	/*
     char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, var, NULL);
     if (lstr) {
     *layer = NGBrokerDummy::GetLayerNum(KID(xid), lstr);
     if (*layer < 0) fatal(1, "%s cannot find layer %s in agent %s", name, lstr, varagent);
     return 1;
     }
     else {
     double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, var, NULL);
     if ( (l < 0) || (l >= NGBrokerDummy::GetNumLayers( KID( xid ) ) )){
     fatal( 1, "%s invalid layer in agent %s", name, varagent );
     }
     *layer = (int)l;
     return 1;
     }
     */
	abort();
	return 0;
}

int Economy::load_oil_layers(char *varagent ,char *var, int xid, int *layer)
{
	char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, var, NULL);
	if (lstr) {
		*layer = OilNGas::GetLayerNum(KID(xid), lstr);
		if (*layer < 0) fatal(1, "%s cannot find layer %s in agent %s", name, lstr, varagent);
		return 1;
	}
	else {
		double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, var, NULL);
		if ( (l < 0) || (l >= OilNGas::GetNumLayers( KID( xid ) ) )){
			fatal( 1, "%s invalid layer in agent %s", name, varagent );
		}
		*layer = (int)l;
		return 1;
	}
	abort();
	return 0;
}

int Economy::load_port_layers(char *varagent ,char *var, int xid, int *layer)
{
#if 1
	abort();
#else
	char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, var, NULL);
	if (lstr) {
		*layer = Port::GetLayerNum(KID(xid), lstr);
		if (*layer < 0) fatal(1, "%s cannot find layer %s in agent %s", name, lstr, varagent);
		return 1;
	}
	else {
		double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, var, NULL);
		if ( (l < 0) || (l >= Port::GetLayerNum( KID( xid ), lstr) )){
			fatal( 1, "%s invalid layer in agent %s", name, varagent );
		}
		*layer = (int)l;
		return 1;
	}
	abort();
	return 0;
#endif
}

int Economy::load_transport_layers(char *varagent ,char *var, int xid, int *layer)
{
	char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, var, NULL);
	if (lstr) {
		*layer = TruckCo::GetLayerNum(KID(xid), lstr);
		if (*layer < 0) fatal(1, "%s cannot find layer %s in agent %s", name, lstr, varagent);
		return 1;
	}
	else {
		double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, var, NULL);
		if ( (l < 0) || (l >= TruckCo::GetNumLayers( KID( xid ) ) )){
			fatal( 1, "%s invalid layer in agent %s", name, varagent );
		}
		*layer = (int)l;
		return 1;
	}
	abort();
	return 0;
}

int Economy::load_urban_details(char *varagent ,char *var, char *det, int xid, int *layer, int *detid)
{
	// Find layer (e.g. sector)
	char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, var, "sectorlayer", NULL);
	if (lstr) {
		*layer = Urban::GetDetailLayerNum(KID(xid), lstr);
		if (*layer < 0) fatal(1, "%s cannot find sectorlayer %s in agent %s", name, lstr, varagent);
	}
	else {
		double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, var, "sectorlayer", NULL);
		if ( (l < 0) || (l >= Urban::GetNumDetailLayers( KID( xid ) ) )){
			fatal( 1, "%s invalid sectorlayer in agent %s", name, varagent );
		}
		*layer = (int)l;
	}
    
	// Find detail (e.g. production)
	char *dlstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, varagent, var, det, NULL);
	if (dlstr) {
		*detid = Urban::GetDetailNum(KID(xid), dlstr);
		if (*detid < 0) fatal(1, "%s cannot find layer %s in agent %s", name, dlstr, varagent);
		return 1;
	}
	else {
		double l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, varagent, var, det, NULL);
		if ( (l < 0) || (l >= Urban::GetNumDetails( KID( xid ) ) )){
			fatal( 1, "%s invalid layer in agent %s", name, varagent );
		}
		*detid = (int)l;
		return 1;
	}
    
	abort();
	return 0;
}

/* ------------------------------------------------------------- Get region details -----------------------------------------------------------------------------*/
int Economy::check_region(R3 checkloc)
{
	int x_fit = 0;
	int y_fit = 0;
    
	for(int i=0; i<num_regions; i++){
		x_fit = 0;
		y_fit = 0;
		if((region[i].llcorner.x < checkloc.x) && (region[i].urcorner.x > checkloc.x))
			x_fit = 1;
		if((region[i].llcorner.y < checkloc.y) && (region[i].urcorner.y > checkloc.y))
			y_fit = 1;
		if(x_fit && y_fit)
			return i;
	}
	return -1;
}

void Economy::load_vensim_regions(int xid, int k)
{
	int i = 0, j = 0;
	R3 loc;
	int n = VensimTourism::GetNumRegions( KID ( xid ));
    
	// Init
	for(j=0; j<num_regions; j++){
		AAcc[k].region_id[j] = -1;
	}
    
	// Find region ids
	for(i=0; i<n; i++){
		loc = VensimTourism::GetRegionLocation( KID ( xid ), i);
		j = check_region(loc);
        
		if(j > -1)
			AAcc[k].region_id[j] = i;
	}
}

int Economy::load_tourist_region(int xid, int ns)
{
	R3 loc = TouristManager::GetLocation( KID ( xid ), ns); // This is being passed agent id and nsub to check against
	return check_region(loc);
}

int Economy::load_tour_region(int xid)
{
    /*
     R3 loc = TourOp::GetLocation( KID ( xid ));
     return check_region(loc);
     */
	return -1;
}

int Economy::load_farm_region(int xid)
{
	R3 loc = Farmer::GetLocation( KID ( xid ));
	return check_region(loc);
}

int Economy::load_broker_region(int xid)
{
    /*
     R3 loc = FishBroker::GetLocation( KID ( xid ));
     return check_region(loc);
     */
	return -1;
}

int Economy::load_oil_region(int xid)
{
	R3 loc = OilNGas::GetLocation( KID ( xid ));
	return check_region(loc);
}

int Economy::load_port_region(int xid)
{
	R3 loc = Port::GetLocation( KID ( xid ));
	return check_region(loc);
}

int Economy::load_transport_region(int xid)
{
	R3 loc = TruckCo::GetLocation( KID ( xid ));
	return check_region(loc);
}

int Economy::load_urban_region(int xid)
{
	R3 loc = Urban::GetLocation( KID ( xid ));
	return check_region(loc);
}

/***************************************************** Attribute and query routines *****************************************************/
int Economy::Isa(int mask)
{
	if ((mask & CLASS_MASK) == CLASS_ECONOMY) return 1;
	else return (Collector::Isa(mask));
	//else return PrjAgent::Isa(mask);
}

int Economy::Compatibility()
{
	return Collector::Compatibility() & (ATTR);
}

int Economy::Shutdown()
{
	if ( !Collector::Shutdown()) return 0;
    
	//free_stuff();
	return 1;
}


#warning how do I add stuff to pack data structures using either gift or old SetState setup?

void *Economy::GetState( int *sz )
{
	assert(sz);
	void *v[2];
	int l[2];
    
	v[0] = Collector::GetState(&l[0]);
	v[1] = 0, l[1] = 0;
    
	void *d = pack_mem(v, l, 2, sz);
	if (v[0]) Free(v[0]);
	if (v[1]) Free(v[1]);
	return d;
    
    
}

void Economy::SetState( void *d, int sz )
{
	void **v;
	int *l;
    
	int n = unpack_mem(d, sz, &v, &l);
	if (n != 2) abort();
	Collector::SetState(v[0], l[0]);
    
	Free(v);
	Free(l);
}

void *Economy::Get(int attribute, void *args, int args_size, void *data, int *size)
{
    
	R3 r3;
	R3 *rp;
	double d;
    
	if (Collector::Isa(attribute))
		return Collector::Get(attribute, args, args_size, data, size);
    
	if (Collector::Isa(attribute))
		return Collector::Get(attribute, args, args_size, data, size);
    
	if (attribute & 0x01000) { // must be a getDetail... call
		double t;
		int detail, nprop, ilevel;
		assert(args_size == sizeof(R3) + 2 * sizeof(int));
		t = *(double *)args;
		rp = (R3 *)((double *)args + 1);
		detail = ((int *)(rp+1))[0];
		ilevel = ((int *)(rp+1))[1];
		nprop = ((int *)(rp+1))[2];
		d = getDetailValue(t, *rp, detail, ilevel, nprop);
		return GetReturn(data, size, &d, sizeof(double));
	}
	else {
		switch(attribute) {
			case ATTR_ECONOMY_PRODUCTION:
			case ATTR_ECONOMY_EMPLOYMENT:
			case ATTR_ECONOMY_VALUEADD:
			case ATTR_ECONOMY_INCOME:
				assert(args_size == sizeof(R3));
				d = subjective_time;
				d = getValue(d, *(R3 *)args, attribute);
				return GetReturn(data, size, &d, sizeof(double));
				assert(args_size == 2 * sizeof(int));
			default:
				/* As no extra attributes defined should be able
				 to pick up info needed from calls above
				 */
				fprintf(stderr, "Trying to call %s for attribute %d\n", name, attribute);
				abort();
		}
	}
	if (size) *size = 0;
	return 0;
}

int Economy::Set( int attribute, void *data, int size )
{
	if (Collector::Isa(attribute))
		return Collector::Set(attribute, data, size);
	else
		fatal(1,"Need to code in setting of farmer attributes");
}

void Economy::Reset()
{
	//PrjAgent::Reset();
	Collector::Reset();
    
#warning what else needs to get set here?
}

int Economy::ReInit( int attach )
{
	if(!Collector::ReInit( attach )) return 0;
	return 0;
    
}

/*---------------------------- Get Layer information --------------------------------------*/

int Economy::GetNumLayers(KID2 (xid))
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid)getNumLayers();
#else
	abort();
#endif
}

int Economy::getNumLayers(){ return 4; }

double Economy::getValue(double t, R3 loc, int layer)
{
	switch (layer) {
		case ATTR2LAYER(ATTR_ECONOMY_PRODUCTION):
			return ((double)(Total_Production));
		case ATTR2LAYER(ATTR_ECONOMY_EMPLOYMENT):
			return ((double)(Total_Employment));
		case ATTR2LAYER(ATTR_ECONOMY_VALUEADD):
			return ((double)(Total_ValueAdded));
		case ATTR2LAYER(ATTR_ECONOMY_INCOME):
			return ((double)(Total_Income));
		default:
			abort();
	}
}

double Economy::GetValue(KID2(xid), double t, R3 location, int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid) getValue(t, location, layer);
#else
	abort();
#endif
}

int Economy::setValue(double t, R3 loc, int layer, double d)
{
    
	switch (layer) {
		case ATTR2LAYER(ATTR_ECONOMY_PRODUCTION):
		case ATTR2LAYER(ATTR_ECONOMY_EMPLOYMENT):
		case ATTR2LAYER(ATTR_ECONOMY_VALUEADD):
		case ATTR2LAYER(ATTR_ECONOMY_INCOME):
			fatal(1,"Should not be setting gross exogenously for %s as dependent on state of agent", name);
			break;
		default:
			abort();
			break;
	}
    
	return 0;
}

int Economy::SetValue( KID2( xid ), double t, R3 loc,
                      int layer, double value )
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid) setValue( t, loc, layer, value );
#else
	abort();
#endif
}

char *Economy::getLayerName (int layer) {
    assert( layer >= 0 );
    assert( layer < getNumLayers());
	switch(layer) {
        case ATTR2LAYER(ATTR_ECONOMY_PRODUCTION): return Strdup("production");
        case ATTR2LAYER(ATTR_ECONOMY_EMPLOYMENT): return Strdup("employment");
        case ATTR2LAYER(ATTR_ECONOMY_VALUEADD): return Strdup("valueadded");
        case ATTR2LAYER(ATTR_ECONOMY_INCOME): return Strdup("income");
	}
	return 0;
}

char *Economy::GetLayerName(KID2(xid), int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid)getLayerName(layer);
#else
	abort();
#endif
}

int Economy::getLayerNum(char *layername) {
	if (!strcmp(layername, "production")) return ATTR2LAYER(ATTR_ECONOMY_PRODUCTION);
	else if (!strcmp(layername, "employment")) return ATTR2LAYER(ATTR_ECONOMY_EMPLOYMENT);
	else if (!strcmp(layername, "valueadded")) return ATTR2LAYER(ATTR_ECONOMY_VALUEADD);
	else if (!strcmp(layername, "income")) return ATTR2LAYER(ATTR_ECONOMY_INCOME);
	else return -1;
	abort();
}

int Economy::GetLayerNum(KID2(xid), char *layername)
{
	assert(layername);
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid)getLayerNum(layername);
#else
	abort();
#endif
}

double Economy::getTotValue(double t, R3 loc, int layer, int sec)
{
	double ans = 0.0;
    
	switch (layer) {
		case ATTR2LAYER(ATTR_ECONOMY_PRODUCTION):
			for(int i=0; i<num_regions; i++){
				ans += EconomicValues[i].Production[sec];
			}
			return ans;
		case ATTR2LAYER(ATTR_ECONOMY_EMPLOYMENT):
			for(int i=0; i<num_regions; i++){
				ans += EconomicValues[i].Employment[sec];
			}
			return ans;
		case ATTR2LAYER(ATTR_ECONOMY_VALUEADD):
			for(int i=0; i<num_regions; i++){
				ans += EconomicValues[i].ValueAdded[sec];
			}
			return ans;
		case ATTR2LAYER(ATTR_ECONOMY_INCOME):
			for(int i=0; i<num_regions; i++){
				ans += EconomicValues[i].Income[sec];
			}
			return ans;
		default:
			abort();
	}
}

double Economy::GetTotValue(KID2(xid), double t, R3 location, int layer, int sec)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid) getTotValue(t, location, layer, sec);
#else
	abort();
#endif
}

/*---------------------------- Get Sector information --------------------------------------*/

int Economy::GetNumSectors(KID2 (xid))
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid)getNumSectors();
#else
	abort();
#endif
}

int Economy::getNumSectors(){ return num_Industries; }

char *Economy::getSectorName (int sec)
{
	return IndustNames[sec];
}

char *Economy::GetSectorName(KID2(xid), int sec)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid)getLayerName(sec);
#else
	abort();
#endif
}

int Economy::getSectorNum(char *sname) {
	if (!strcmp(sname,"Accommodation")) return accomod_id;
	else if (!strcmp(sname,"Tourism")) return tourism_id;
	else if (!strcmp(sname,"Tours")) return tours_id;
	else if (!strcmp(sname,"Farmstay")) return farmstay_id;
	else if (!strcmp(sname,"Farms")) return farms_id;
	else if (!strcmp(sname,"Fisheries")) return fishery_id;
	else if (!strcmp(sname,"Oil-n-Gas")) return oil_n_gas_id;
	else if (!strcmp(sname,"Ports")) return ports_id;
	else if (!strcmp(sname,"Transport")) return transport_id;
	else if (!strcmp(sname,"Construction")) return construction_id;
	else if (!strcmp(sname,"Industrial")) return industrial_id;
	else if (!strcmp(sname,"Warehouse")) return warehouse_id;
	else if (!strcmp(sname,"Retail")) return retail_id;
	else if (!strcmp(sname,"Offices")) return office_id;
	else if (!strcmp(sname,"Services")) return service_id;
	else if (!strcmp(sname,"Hospital")) return hospital_id;
	else if (!strcmp(sname,"Police")) return police_id;
	else return -1;
	abort();
}

int Economy::GetSectorNum(KID2(xid), char *sname)
{
	assert(sname);
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid)getSectorNum(sname);
#else
	abort();
#endif
}

/*---------------------------- Get Layer details --------------------------------------*/
/*---    int Economy::getNumDetailLayers()   */

int Economy::getNumDetailLayers() { return 4; }

int Economy::GetNumDetailLayers(KID2 (xid))
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid)getNumDetailLayers();
#else
	abort();
#endif
}


/*---    int Economy::getNumDetails()   */

int Economy::getNumDetails() { return num_regions; }

int Economy::GetNumDetails(KID2 (xid))
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid)getNumDetails();
#else
	abort();
#endif
}

/*---	  double Economy::GetDetailValue(KID2(xid), double t,  R3 l, int detail, int layer)	*/

double Economy::GetDetailValue(KID2(xid), double t,  R3 l, int detail, int i, int n)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid) getDetailValue(t, l, detail, i, n);
#else
	abort();
#endif
}

/*---    double Economy::getDetailValue(double t, R3 loc, int detail, int nprop)   */

double Economy::getDetailValue(double t, R3 loc, int detail, int i, int n)
{
	int detail_check = detail - ATTR_ECONOMY_SECPROD;
	if (detail_check < 0 || detail_check >= getNumDetailLayers()) abort();
	if (i < 0 || i >= getNumDetails()) abort();
    
	switch(detail) {
        case ATTR_ECONOMY_SECPROD:
            return EconomicValues[i].Production[n];
        case ATTR_ECONOMY_SECEMPLOY:
            return EconomicValues[i].Employment[n];
        case ATTR_ECONOMY_SECVALADD:
            return EconomicValues[i].ValueAdded[n];
        case ATTR_ECONOMY_SECINCOME:
            return EconomicValues[i].Income[n];
        default:
            abort();
	}
}

/*---    int Economy::SetDetailValue(double t, R3 loc, int detail, int nprop, double d)   */

int Economy::SetDetailValue( KID2( xid ), double t, R3 loc, int detail, int i, int n, double value )
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid) setDetailValue( t, loc, detail, i, n, value );
#else
	abort();
#endif
}


/*---    int Economy::setDetailValue(double t, R3 loc, int detail, int nprop, double d)   */

int Economy::setDetailValue(double t, R3 loc, int detail, int i, int n, double d)
{
	int detail_check = detail - ATTR_ECONOMY_SECPROD;
	if (detail_check < 0 || detail_check >= getNumDetailLayers()) abort();
	if (i < 0 || i >= getNumDetails()) abort();
    
	switch(detail) {
        case ATTR_ECONOMY_SECPROD:
            EconomicValues[i].Production[n] = d;
            break;
        case ATTR_ECONOMY_SECEMPLOY:
            EconomicValues[i].Employment[n] = d;
            break;
        case ATTR_ECONOMY_SECVALADD:
            EconomicValues[i].ValueAdded[n] = d;
            break;
        case ATTR_ECONOMY_SECINCOME:
            EconomicValues[i].Income[n] = d;
            break;
        default:
            abort();
            break;
	}
    
	return 0;
}

/*---    char *Economy::getDetailName (int layer)   */

char *Economy::getDetailName (int layer)
{
	switch(layer) {
        case ATTR_ECONOMY_SECPROD: return Strdup("regional_prod");
        case ATTR_ECONOMY_SECEMPLOY: return Strdup("regional_employ");
        case ATTR_ECONOMY_SECVALADD: return Strdup("regional_valueadded");
        case ATTR_ECONOMY_SECINCOME: return Strdup("regional_income");
	}
	return 0;
}

char *Economy::GetDetailName(KID2(xid), int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid)getDetailName(layer);
#else
	abort();
#endif
}

/*---    int Economy::getDetailNum(char *layername)   */

int Economy::getDetailNum(char *layername)
{
	if (!strcmp(layername, "regional_prod")) return ATTR_ECONOMY_SECPROD;
	else if (!strcmp(layername, "regional_employ")) return ATTR_ECONOMY_SECEMPLOY;
	else if (!strcmp(layername, "regional_valuadded")) return ATTR_ECONOMY_SECVALADD;
	else if (!strcmp(layername, "regional_income")) return ATTR_ECONOMY_SECINCOME;
	else return -1;
	abort();
}

int Economy::GetDetailNum(KID2(xid), char *layername)
{
	assert(layername);
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid)getDetailNum(layername);
#else
	abort();
#endif
}


/*---    char *Economy::getDetailLayerName (int layer)   */

char *Economy::getDetailLayerName (int layer)
{
	return RegNames[layer];
}


/*---    char *Economy::GetLayerName(KID2(xid), int layer)   */

char *Economy::GetDetailLayerName(KID2(xid), int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid)getDetailLayerName(layer);
#else
	abort();
#endif
}


/*---    int Economy::getDetailLayerNum(char *layername)   */

int Economy::getDetailLayerNum(char *layername)
{
	for (int n = 0; n<num_regions; n++) {
		if (!strcmp(layername, RegNames[n]))
			return n;
	}
    
	abort();
	return 0;
}

/*---    int Economy::GetNumLayers(KID2 (xid), char *layername)   */

int Economy::GetDetailLayerNum(KID2 (xid), char *layername)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(Economy,xid)getDetailLayerNum(layername);
#else
	abort();
#endif
}

/*---     void Economy::GetClassName(int id, char* cname, char *aname)    */
void Economy::GetClassName(int agentid, char **cname, char **aname)
{
	*cname = KAgent::GetClassName(KID(agentid));
	*aname = Agent::GetPrimaryTaxon(KID(agentid));
    
	//printf("%s (id: %d) has cname %s and aname %s\n", name, id, *cname, *aname);
    
	return;
}
/***************************************************** Actual guts of the agent behaviour and dynamics *****************************************************/
double Economy::Behaviour(double t, double dt)
{
	int n, i = 0, j = 0;
    
	// Init all agent interdependencies
	if(dirty_cache_layer){
		init_agentlists();
		dirty_cache_layer = 0;
	}
    
	// Reinitialise totals
	for(i=0; i<num_regions; i++){
		for(j=0; j<num_Industries; j++){
			EconomicValues[i].Production[j] = 0.0; // Init
			EconomicValues[i].ValueAdded[j] = 0.0;
			EconomicValues[i].Employment[j] = 0.0;
			EconomicValues[i].Income[j] = 0.0;
		}
	}
    
	dt = Collector::Behaviour(t, dt);
    
	/* Calculate input-output table - which will then inform housing demand etc in Urban agent */
	Calculate_IO_Table(subjective_time);
    
	/* Write output */
	tblfile = dump2tbl(tblfile, name, subjective_time);
    
	printf("Leaving econ with dt: %f\n", dt);
    
	return dt;
    
}

/* As a Collector the "behaviour" is actually handled here - the Behaviour() call is really needed jsu to call the Collector instance
 * to make sure all Collector related stuff actually happens
 */
int Economy::DoSomething(int agent)
{
	/* Get values from the various industries in the model */
	Collect_Economic_Data(agent, subjective_time);
    
	return 1;
}

/** Collect economic information off other agents -
 * while using direct calls here, it is a spot where it may be possible
 * to use blackboard variables
 *
 * Production = gross return (output)
 * Value added = polishing product for many industries, for tourism it = ancillary activities like eating, souvenirs etc
 * Employment = numbers employed
 * Wages = wages (income) for people employed in that industry
 *
 **/
void Economy::Collect_Economic_Data(int agent, double t)
{
	// Reinit
	Total_Production = 0.0;
	Total_ValueAdded = 0.0;
	Total_Employment = 0.0;
	Total_Income = 0.0;
    
	// Collect economic data
	if(!using_blackboard) {
		Collect_Data_Directly(agent, t);
        
		// Port and broker data usually comes through blackboards - just the way it was written so allow for that even if broader blackboard not being used
		if(using_vesselblackboard)
			Collect_Vessel_Blackboard_data(agent);
		if(using_portblackboard)
			Collect_Port_Blackboard_data(agent);
        
	} else {
		Collect_Blackboard_data(agent);
	}
    
	Reset_Econ_Counters(agent);
    
	return;
}

/* Getting data from blackboard variables not directly from other agents */
void Economy::Collect_Blackboard_data(int agent)
{
	int k = -1;
	for(int i=0; i<num_regions; i++){
		for(int j=0; j<num_Industries; j++){
			CheckAgent(agent, j, &k);
			if(k < 0) continue;
			switch(j){
				case accomod_id: // Including recreational fishing
					EconomicValues[i].Production[j] = BBGetN("accomod_production", ATouristAcc[k].classname, ATouristAcc[k].name, NULL);
					EconomicValues[i].ValueAdded[j] = BBGetN("accomod_valueadded", ATouristAcc[k].classname, ATouristAcc[k].name, NULL);
					EconomicValues[i].Employment[j] = BBGetN("accomod_employment", ATouristAcc[k].classname, ATouristAcc[k].name, NULL);
					EconomicValues[i].Income[j] = BBGetN("accomod_income", ATouristAcc[k].classname, ATouristAcc[k].name, NULL);
					break;
				case tourism_id: // Including recreational fishing
					EconomicValues[i].Production[j] = BBGetN("tourism_production", ATourist[k].classname, ATourist[k].name, NULL);
					EconomicValues[i].ValueAdded[j] = BBGetN("tourism_valueadded", ATourist[k].classname, ATourist[k].name, NULL);
					EconomicValues[i].Employment[j] = BBGetN("tourism_employment", ATourist[k].classname, ATourist[k].name, NULL);
					EconomicValues[i].Income[j] = BBGetN("tourism_income", ATourist[k].classname, ATourist[k].name, NULL);
					break;
				case tours_id: // Whale shark and other wildlife tour operators
					EconomicValues[i].Production[j] = BBGetN("tourbroker_production", ATour[k].classname, ATour[k].name, NULL);
					EconomicValues[i].ValueAdded[j] = BBGetN("tourbroker_valueadded", ATour[k].classname, ATour[k].name, NULL);
					EconomicValues[i].Employment[j] = BBGetN("tourbroker_employment", ATour[k].classname, ATour[k].name, NULL);
					EconomicValues[i].Income[j] = BBGetN("tourbroker_income", ATour[k].classname, ATour[k].name, NULL);
					break;
				case farmstay_id: // Tourism on farms
					EconomicValues[i].Production[j] = BBGetN("farmstay_production", AFarmStay[k].classname, AFarmStay[k].name, NULL);
					EconomicValues[i].ValueAdded[j] = BBGetN("farmstay_valueadded", AFarmStay[k].classname, AFarmStay[k].name, NULL);
					EconomicValues[i].Employment[j] = BBGetN("farmstay_employment", AFarmStay[k].classname, AFarmStay[k].name, NULL);
					EconomicValues[i].Income[j] = BBGetN("farmstay_income", AFarmStay[k].classname, AFarmStay[k].name, NULL);
					break;
				case farms_id:  // Pastoral activities (livestock and crops) - can include national parks too
					EconomicValues[i].Production[j] = BBGetN("farm_production", AFarm[k].classname, AFarm[k].name, NULL);
					EconomicValues[i].ValueAdded[j] = BBGetN("farm_valueadded", AFarm[k].classname, AFarm[k].name, NULL);
					EconomicValues[i].Employment[j] = BBGetN("farm_employment", AFarm[k].classname, AFarm[k].name, NULL);
					EconomicValues[i].Income[j] = BBGetN("farm_income", AFarm[k].classname, AFarm[k].name, NULL);
					break;
				case fishery_id:  // Commercial fisheries
					EconomicValues[i].Production[j] = BBGetN("broker_production", ABroker[k].classname, ABroker[k].name, NULL);
					EconomicValues[i].ValueAdded[j] = BBGetN("broker_valueadded", ABroker[k].classname, ABroker[k].name, NULL);
					EconomicValues[i].Employment[j] = BBGetN("broker_employment", ABroker[k].classname, ABroker[k].name, NULL);
					EconomicValues[i].Income[j] = BBGetN("broker_income", ABroker[k].classname, ABroker[k].name, NULL);
					break;
				case oil_n_gas_id:
					EconomicValues[i].Production[j] = BBGetN("oil_production", AOil[k].classname, AOil[k].name, NULL);
					EconomicValues[i].ValueAdded[j] = BBGetN("oil_valueadded", AOil[k].classname, AOil[k].name, NULL);
					EconomicValues[i].Employment[j] = BBGetN("oil_employment", AOil[k].classname, AOil[k].name, NULL);
					EconomicValues[i].Income[j] = BBGetN("oil_income", AOil[k].classname, AOil[k].name, NULL);
					break;
				case ports_id:
					EconomicValues[i].Production[j] = BBGetN("port_production", APort[k].classname, APort[k].name, NULL);
					EconomicValues[i].ValueAdded[j] = BBGetN("port_valueadded", APort[k].classname, APort[k].name, NULL);
					EconomicValues[i].Employment[j] = BBGetN("port_employment", APort[k].classname, APort[k].name, NULL);
					EconomicValues[i].Income[j] = BBGetN("port_income", APort[k].classname, APort[k].name, NULL);
					break;
				case transport_id:
					EconomicValues[i].Production[j] = BBGetN("transport_production", ATransport[k].classname, ATransport[k].name, NULL);
					EconomicValues[i].ValueAdded[j] = BBGetN("transport_valueadded", ATransport[k].classname, ATransport[k].name, NULL);
					EconomicValues[i].Employment[j] = BBGetN("transport_employment", ATransport[k].classname, ATransport[k].name, NULL);
					EconomicValues[i].Income[j] = BBGetN("transport_income", ATransport[k].classname, ATransport[k].name, NULL);
					break;
				case construction_id:  // Urban related industries - more price takers than setters for now
				case industrial_id:
				case warehouse_id:
				case retail_id:
				case office_id:
				case service_id:
				case hospital_id:
				case police_id:
					EconomicValues[i].Production[j] = BBGetN(AOtherNames[j].prodname, AOther[k].classname, AOther[k].name, NULL);
					EconomicValues[i].ValueAdded[j] = BBGetN(AOtherNames[j].valname, AOther[k].classname, AOther[k].name, NULL);
					EconomicValues[i].Employment[j] = BBGetN(AOtherNames[j].employname, AOther[k].classname, AOther[k].name, NULL);
					EconomicValues[i].Income[j] = BBGetN(AOtherNames[j].incomename, AOther[k].classname, AOther[k].name, NULL);
					break;
				default:
					fatal(1, "No default option for economic summations");
					break;
			}
			Total_Production += EconomicValues[i].Production[j];
			Total_ValueAdded += EconomicValues[i].ValueAdded[j];
			Total_Employment += EconomicValues[i].Employment[j];
			Total_Income += EconomicValues[i].Income[j];
		}
	}
	return;
}

/* Getting data from blackboard variables not directly from other agents */
void Economy::Collect_Port_Blackboard_data(int agent)
{
	int k = -1;
    
	for(int i=0; i<num_regions; i++){
		CheckAgent(agent, ports_id, &k);
		if(k < 0) continue;
		EconomicValues[i].Production[ports_id] = BBGetN("port_production", APort[k].classname, APort[k].name, NULL);
		EconomicValues[i].ValueAdded[ports_id] = BBGetN("port_valueadded", APort[k].classname, APort[k].name, NULL);
		EconomicValues[i].Employment[ports_id] = BBGetN("port_employment", APort[k].classname, APort[k].name, NULL);
		EconomicValues[i].Income[ports_id] = BBGetN("port_income", APort[k].classname, APort[k].name, NULL);
	}
	return;
}

void Economy::Collect_Vessel_Blackboard_data(int agent)
{
	int k = -1;
    
	for(int i=0; i<num_regions; i++){
        
		/* Tourism operators */
		CheckAgent(agent, tours_id, &k);
		if(k >= 0){
			EconomicValues[i].Production[tours_id] = BBGetN(ATour[k].classname, ATour[k].name, "tourbroker_production", NULL);
			EconomicValues[i].ValueAdded[tours_id] = BBGetN(ATour[k].classname, ATour[k].name, "tourbroker_valueadded", NULL);
			EconomicValues[i].Employment[tours_id] = BBGetN(ATour[k].classname, ATour[k].name, "tourbroker_employment", NULL);
			EconomicValues[i].Income[tours_id] = BBGetN(ATour[k].classname, ATour[k].name, "tourbroker_income", NULL);
		}
        
		/* Fisheries */
		CheckAgent(agent, fishery_id, &k);
		if(k >= 0){
			EconomicValues[i].Production[fishery_id] = BBGetN(ABroker[k].classname, ABroker[k].name, "broker_production", NULL);
			EconomicValues[i].ValueAdded[fishery_id] = BBGetN(ABroker[k].classname, ABroker[k].name, "broker_valueadded", NULL);
			EconomicValues[i].Employment[fishery_id] = BBGetN(ABroker[k].classname, ABroker[k].name, "broker_employment", NULL);
			EconomicValues[i].Income[fishery_id] = BBGetN(ABroker[k].classname, ABroker[k].name, "broker_income", NULL);
		}
	}
    
	return;
}

void Economy::Collect_Data_Directly(int agent, double t)
{
	int i = 0, k = 0, j = 0;
	int ii = 0, jj = 0;
    
	for(j=0; j<num_Industries; j++){
		CheckAgent(agent, j, &k);
		if(k < 0) continue;  // No matrch so skip ahead
		switch(j){
			case accomod_id: // Including recreational fishing
				if(using_vensim) {
					for(i=0; i<num_regions; i++){
						ii = AAcc[k].region_id[i];
						if(ii < 0) {
                            // if not a real region skip ahead
						} else {
                            // Using vensim agent as clearing house for accommodation stats
							EconomicValues[i].Production[j] += VensimTourism::GetDetailValue(KID(AAcc[k].agentid), t, region[i].location, ii, AAcc[k].production_id);
							EconomicValues[i].ValueAdded[j] += VensimTourism::GetDetailValue(KID(AAcc[k].agentid), t, region[i].location, ii, AAcc[k].valueadded_id);
							EconomicValues[i].Employment[j] += VensimTourism::GetDetailValue(KID(AAcc[k].agentid), t, region[i].location, ii, AAcc[k].employment_id);
							EconomicValues[i].Income[j] += VensimTourism::GetDetailValue(KID(AAcc[k].agentid), t, region[i].location, ii, AAcc[k].income_id);
						}
					}
				} else if(k >-1){
					EconomicValues[i].Production[j] += TouristManager::GetValue(KID(ATouristAcc[k].agentid), t, region[i].location, ATouristAcc[k].production_id);
					EconomicValues[i].ValueAdded[j] += TouristManager::GetValue(KID(ATouristAcc[k].agentid), t, region[i].location, ATouristAcc[k].valueadded_id);
					EconomicValues[i].Employment[j] += TouristManager::GetValue(KID(ATouristAcc[k].agentid), t, region[i].location, ATouristAcc[k].employment_id);
					EconomicValues[i].Income[j] += TouristManager::GetValue(KID(ATouristAcc[k].agentid), t, region[i].location, ATouristAcc[k].income_id);
				}
				break;
			case tourism_id: // Including recreational fishing
				if(using_vensim) {
					for(i=0; i<num_regions; i++){
						ii = AAcc[k].region_id[i];
						if(ii < 0) {
                            // if not a real region skip ahead
						} else {
                            // Using vensim agent as clearing house for gross tourism operator stats
							EconomicValues[i].Production[j] += VensimTourism::GetDetailValue(KID(AVen[k].agentid), t, region[i].location, ii, AVen[k].production_id);
							EconomicValues[i].ValueAdded[j] += VensimTourism::GetDetailValue(KID(AVen[k].agentid), t, region[i].location, ii, AVen[k].valueadded_id);
							EconomicValues[i].Employment[j] += VensimTourism::GetDetailValue(KID(AVen[k].agentid), t, region[i].location, ii, AVen[k].employment_id);
							EconomicValues[i].Income[j] += VensimTourism::GetDetailValue(KID(AVen[k].agentid), t, region[i].location, ii, AVen[k].income_id);
						}
					}
				} else if(k >-1){
					EconomicValues[i].Production[j] += TouristManager::GetValue(KID(ATourist[k].agentid), t, region[i].location, ATourist[k].production_id);
					EconomicValues[i].ValueAdded[j] += TouristManager::GetValue(KID(ATourist[k].agentid), t, region[i].location, ATourist[k].valueadded_id);
					EconomicValues[i].Employment[j] += TouristManager::GetValue(KID(ATourist[k].agentid), t, region[i].location, ATourist[k].employment_id);
					EconomicValues[i].Income[j] += TouristManager::GetValue(KID(ATourist[k].agentid), t, region[i].location, ATourist[k].income_id);
				}
                
                
				break;
			case tours_id: // Whale shark and other wildlife tour operators
				if(!using_vesselblackboard){
					EconomicValues[i].Production[j] += NGBrokerDummy::GetValue(KID(ATour[k].agentid), t, region[i].location, ATour[k].production_id);
					EconomicValues[i].ValueAdded[j] += NGBrokerDummy::GetValue(KID(ATour[k].agentid), t, region[i].location, ATour[k].valueadded_id);
					EconomicValues[i].Employment[j] += NGBrokerDummy::GetValue(KID(ATour[k].agentid), t, region[i].location, ATour[k].employment_id);
					EconomicValues[i].Income[j] += NGBrokerDummy::GetValue(KID(ATour[k].agentid), t, region[i].location, ATour[k].income_id);
				}
				break;
			case farmstay_id: // Tourism on farms
				EconomicValues[i].Production[j] += Farmer::GetValue(KID(AFarmStay[k].agentid), t, region[i].location, AFarmStay[k].production_id);
				EconomicValues[i].ValueAdded[j] += Farmer::GetValue(KID(AFarmStay[k].agentid), t, region[i].location, AFarmStay[k].valueadded_id);
				EconomicValues[i].Employment[j] += Farmer::GetValue(KID(AFarmStay[k].agentid), t, region[i].location, AFarmStay[k].employment_id);
				EconomicValues[i].Income[j] += Farmer::GetValue(KID(AFarmStay[k].agentid), t, region[i].location, AFarmStay[k].income_id);
				break;
			case farms_id:  // Pastoral activities (livestock and crops) - can include national parks too
				EconomicValues[i].Production[j] += Farmer::GetValue(KID(AFarm[k].agentid), t, region[i].location, AFarm[k].production_id);
				EconomicValues[i].ValueAdded[j] += Farmer::GetValue(KID(AFarm[k].agentid), t, region[i].location, AFarm[k].valueadded_id);
				EconomicValues[i].Employment[j] += Farmer::GetValue(KID(AFarm[k].agentid), t, region[i].location, AFarm[k].employment_id);
				EconomicValues[i].Income[j] += Farmer::GetValue(KID(AFarm[k].agentid), t, region[i].location, AFarm[k].income_id);
				break;
			case fishery_id:  // Commercial fisheries
				if(!using_vesselblackboard){
					EconomicValues[i].Production[j] += NGBrokerDummy::GetValue(KID(ABroker[k].agentid), t, region[i].location, ABroker[k].production_id);
					EconomicValues[i].ValueAdded[j] += NGBrokerDummy::GetValue(KID(ABroker[k].agentid), t, region[i].location, ABroker[k].valueadded_id);
					EconomicValues[i].Employment[j] += NGBrokerDummy::GetValue(KID(ABroker[k].agentid), t, region[i].location, ABroker[k].employment_id);
					EconomicValues[i].Income[j] += NGBrokerDummy::GetValue(KID(ABroker[k].agentid), t, region[i].location, ABroker[k].income_id);
				}
				break;
			case oil_n_gas_id:
				EconomicValues[i].Production[j] += OilNGas::GetValue(KID(AOil[k].agentid), t, region[i].location, AOil[k].production_id);
				EconomicValues[i].ValueAdded[j] += OilNGas::GetValue(KID(AOil[k].agentid), t, region[i].location, AOil[k].valueadded_id);
				EconomicValues[i].Employment[j] += OilNGas::GetValue(KID(AOil[k].agentid), t, region[i].location, AOil[k].employment_id);
				EconomicValues[i].Income[j] += OilNGas::GetValue(KID(AOil[k].agentid), t, region[i].location, AOil[k].income_id);
				break;
			case ports_id:
				if(!using_portblackboard){
					// Sorry extra sanity check required here given the way it was coded
					EconomicValues[i].Production[j] += Port::GetValue(KID(APort[k].agentid), t, region[i].location, APort[k].production_id);
					EconomicValues[i].ValueAdded[j] += Port::GetValue(KID(APort[k].agentid), t, region[i].location, APort[k].valueadded_id);
					EconomicValues[i].Employment[j] += Port::GetValue(KID(APort[k].agentid), t, region[i].location, APort[k].employment_id);
					EconomicValues[i].Income[j] += Port::GetValue(KID(APort[k].agentid), t, region[i].location, APort[k].income_id);
				}
				break;
			case transport_id:
				EconomicValues[i].Production[j] += TruckCo::GetValue(KID(ATransport[k].agentid), t, region[i].location, ATransport[k].production_id);
				EconomicValues[i].ValueAdded[j] += TruckCo::GetValue(KID(ATransport[k].agentid), t, region[i].location, ATransport[k].valueadded_id);
				EconomicValues[i].Employment[j] += TruckCo::GetValue(KID(ATransport[k].agentid), t, region[i].location, ATransport[k].employment_id);
				EconomicValues[i].Income[j] += TruckCo::GetValue(KID(ATransport[k].agentid), t, region[i].location, ATransport[k].income_id);
				break;
			case construction_id:  // Urban related industries - more price takers than setters for now
			case industrial_id:
			case warehouse_id:
			case retail_id:
			case office_id:
			case service_id:
			case hospital_id:
			case police_id:
				jj = j - construction_id;
				EconomicValues[i].Production[j] += Urban::GetDetailValue(KID(AOther[k].agentid), t, region[i].location, AOther[k].sector_id[jj], AOther[k].production_id);
				EconomicValues[i].ValueAdded[j] += Urban::GetDetailValue(KID(AOther[k].agentid), t, region[i].location, AOther[k].sector_id[jj], AOther[k].valueadded_id);
				EconomicValues[i].Employment[j] += Urban::GetDetailValue(KID(AOther[k].agentid), t, region[i].location, AOther[k].sector_id[jj], AOther[k].employment_id);
				EconomicValues[i].Income[j] += Urban::GetDetailValue(KID(AOther[k].agentid), t, region[i].location, AOther[k].sector_id[jj], AOther[k].income_id);
				break;
			default:
				fatal(1, "No default option for economic summations");
				break;
		}
	}
    
	return;
}
/** Calculates input-output economics table based on dynamic activity in the model
 * and coefficients from regional level IO data table (e.g. from ABARE or Treasury
 * in Australia). Where possible even the coefficients on employment are to be played
 * out explicitly, but this is not universally possible as not all industries
 * are captured with sufficient detail. This is where a CGE or other macroeconomic
 * model could come in handy.
 */
void Economy::Calculate_IO_Table(double t)
{
	int i = 0, j = 0, k = 0;
    
	// Get overall totals
	for(i=0; i<num_regions; i++){
		for(j=0; j<num_Industries; j++){
			Total_Production += EconomicValues[i].Production[j];
			Total_ValueAdded += EconomicValues[i].ValueAdded[j];
			Total_Employment += EconomicValues[i].Employment[j];
			Total_Income += EconomicValues[i].Income[j];
		}
	}
    
	// Init final state
	for(i=0; i<num_regions; i++){
		for(j=0; j<num_Industries; j++){
			Final[i].Production[j] = 0.0;
			Final[i].ValueAdded[j] = 0.0;
			Final[i].Employment[j] = 0.0;
			Final[i].Income[j] = 0.0;
		}
	}
    
	// Calculate outcomes based on multipliers
	for(i=0; i<num_regions; i++){
		for(j=0; j<num_Industries; j++){
			Differences[i].Production[j] = EconomicValues[i].Production[j] - LastValues[i].Production[j];
			Differences[i].ValueAdded[j] = EconomicValues[i].ValueAdded[j] - LastValues[i].ValueAdded[j];
			Differences[i].Employment[j] = EconomicValues[i].Employment[j] - LastValues[i].Employment[j];
			Differences[i].Income[j] = EconomicValues[i].Income[j] - LastValues[i].Income[j];
			Outcome[i].Production[j] = Differences[i].Production[j] * (Multipliers[i].Production[j] - 1.0); // Flow on to other industries
			Outcome[i].ValueAdded[j] = Differences[i].ValueAdded[j] * (Multipliers[i].ValueAdded[j] - 1.0); // FLow on to other industries
			Outcome[i].Employment[j] = Differences[i].Employment[j] * (Multipliers[i].Employment[j] - 1.0);  // Extra jobs created by extra value in industry j
			Outcome[i].Income[j] = Differences[i].Income[j] * (Multipliers[i].Income[j] - 1.0); // Flow on to other industry wages
			Extra[i].ValueAdded[j] = (Differences[i].Production[j] * MultiplierII[i].ValueAdded[j] / 1000.0) - (Differences[i].ValueAdded[j] * (Multipliers[i].ValueAdded[j] - 1.0));  // Extra jobs in industry j created by extra value in industry j
			Extra[i].Employment[j] = (Differences[i].Production[j] * MultiplierII[i].Employment[j] / 1000.0) - (Differences[i].Employment[j] * (Multipliers[i].Employment[j] - 1.0));  // Extra jobs in industry j created by extra value in industry j
			Extra[i].Income[j] = (Differences[i].Production[j] * MultiplierII[i].Income[j]) - (Differences[i].Income[j] * (Multipliers[i].Income[j] - 1.0));  // Extra wages in industry j created by extra value in industry j
            
            // Store current values for use next time
			LastValues[i].Production[j] = EconomicValues[i].Production[j];
			LastValues[i].ValueAdded[j] = EconomicValues[i].ValueAdded[j];
			LastValues[i].Employment[j] = EconomicValues[i].Employment[j];
			LastValues[i].Income[j] = EconomicValues[i].Income[j];
            
            // Redistribute extra employment, value added (prices charged) and wages
			// TODO: should probably prioritise redisribution
			Final[i].ValueAdded[j] += Extra[i].ValueAdded[j];
			Final[i].Employment[j] += Extra[i].Employment[j];
			Final[i].Income[j] += Extra[i].Income[j];
            
			// TODO: The ValueAdded substitution as price increase - is that appropriate and do I need to do it per extra job?
			for(k=0; k<num_Industries; k++){
				Final[i].ValueAdded[j] += Outcome[i].ValueAdded[j] * ReDistrib[i][j][k];
				Final[i].Employment[j] +=  Outcome[i].Employment[j] * ReDistrib[i][j][k];
				Final[i].Income[j] +=  Outcome[i].Income[j] * ReDistrib[i][j][k];
			}
		}
	}
    
	return;
}

/** Reset the economic counters in other agents **/
void Economy::Reset_Econ_Counters(int agent)
{
	int job_done = 0;
	int k = -1;
    
	for(int j=0; j<num_Industries; j++){
		CheckAgent(agent, j, &k);
		if(k < 0) continue;  // No matrch so skip ahead
		switch(j){
			case accomod_id: // Including recreational fishing
			case tourism_id: // Including recreational fishing
				if(using_vensim) {
					VensimTourism::ResetEconCounters(KID(agent));
				} else if(k >-1){
					TouristManager::ResetEconCounters(KID(agent));
				}
				job_done = 1;
				break;
			case tours_id: // Whale shark and other wildlife tour operators
				NGOpDummy::ResetEconCounters(KID(agent));
				job_done = 1;
				break;
			case farmstay_id: // Tourism on farms
			case farms_id:  // Pastoral activities (livestock and crops) - can include national parks too
				Farmer::ResetEconCounters(KID(agent));
				job_done = 1;
				break;
			case fishery_id:  // Commercial fisheries
				NGBrokerDummy::ResetEconCounters(KID(agent));
				job_done = 1;
				break;
			case oil_n_gas_id:
				OilNGas::ResetEconCounters(KID(agent));
				job_done = 1;
				break;
			case ports_id:
				Port::ResetEconCounters(KID(agent));
				job_done = 1;
				break;
			case transport_id:
				TruckCo::ResetEconCounters(KID(agent));
				job_done = 1;
				break;
			case construction_id:  // Urban related industries - more price takers than setters for now
			case industrial_id:
			case warehouse_id:
			case retail_id:
			case office_id:
			case service_id:
			case hospital_id:
			case police_id:
				Urban::ResetEconCounters(KID(agent));
				job_done = 1;
				break;
			default:
				fatal(1, "No default option for economic summations");
				break;
		}
		if(job_done) break;  // Done the job so needn't go further
	}
    
}
/****************************************************** Output  status ********************************************************************************/
/*--    void Economy::dump2tbl(FILE *fp, char *name, double t)  */

FILE *Economy::dump2tbl(FILE *fp, char *name, double t)
{
	int i = 0, j = 0;
	//char filename[2048];
	char *tstr = Times::Time2StrF(t);
	char *filename = (char*)Malloc(strlen(name)+5);
	sprintf(filename, "%s.tbl", name);
    
	if (!fp) {
		fp = fopen(filename, "w");
		if (!fp) {
			fprintf(stderr, "No file for tbl dump\n");
			abort();
		}
        
		fprintf(fp, "TBL\n");
		fprintf(fp, "time date region ");
		for(i=0; i<num_Industries; i++){
			fprintf(fp, "Production-%s ", IndustNames[i]);
			fprintf(fp, "ValueAdded-%s ", IndustNames[i]);
			fprintf(fp, "Employment-%s ", IndustNames[i]);
			fprintf(fp, "Income-%s ", IndustNames[i]);
		}
		for(i=0; i<num_Industries; i++){
			fprintf(fp, "ExtraProd-%s ", IndustNames[i]);
			fprintf(fp, "ExtraValue-%s ", IndustNames[i]);
			fprintf(fp, "ExtraEmploy-%s ", IndustNames[i]);
			fprintf(fp, "ExtraIncome-%s ", IndustNames[i]);
		}
		fprintf(fp, "T C F ");
		for(i=0; i<num_Industries; i++){
			fprintf(fp, "F F F F F F F F ");
		}
		fprintf(fp, "\n");
	}
    
	for(i=0; i<num_regions; i++){
		fprintf(fp, "\%lld ", Times::Time2LL(t)); // Time
		fprintf(fp, "%s ", tstr); // Date
		fprintf(fp, "%d ", i);
		for(j=0; j<num_Industries; j++){
			fprintf(fp,"%f ", EconomicValues[i].Production[j]);
			fprintf(fp,"%f ", EconomicValues[i].ValueAdded[j]);
			fprintf(fp,"%f ", EconomicValues[i].Employment[j]);
			fprintf(fp,"%f ", EconomicValues[i].Income[j]);
		}
		for(j=0; j<num_Industries; j++){
			fprintf(fp,"%f ", Outcome[i].Production[j]);
			fprintf(fp,"%f ", Outcome[i].ValueAdded[j]);
			fprintf(fp,"%f ", Outcome[i].Employment[j]);
			fprintf(fp,"%f ", Outcome[i].Income[j]);
		}
		fprintf(fp,"\n");
	}
	fprintf(fp,"\n");
    
	// Clean up
	Free(tstr);
	Free(filename);
	//fclose(fp);
	return fp;
}

/***************************************************** Helper routines ****************************************************************************************/
// Returns 1 if this Collector is interested in the given agent at this time
int Economy::InterestedIn(int agent) {
	return (KISA( agent, CLASS_VENSIMTOURISM ) || KISA( agent, CLASS_TOURISTMANAGER )
			|| KISA( agent, CLASS_FARMER ) || KISA( agent, CLASS_OILNGAS )
			|| KISA( agent, CLASS_PORT ) || KISA( agent, CLASS_TRUCKCO )
			|| KISA( agent, CLASS_URBAN ) || KISA( agent, CLASS_NGBROKERDUMMY )
			|| KISA( agent, CLASS_NGOPDUMMY ) || KISA( agent, CLASS_NGTROPHYDUMMY ));
}

void Economy::CheckAgent(int agent, int j, int *k)
{
	int nk = 0;
    
	int ans = -1; // Default answer is I can't find a match
	*k = ans;
	switch(j){
		case accomod_id: // Including recreational fishing
			if(using_vensim) {
				for(nk=0; nk<num_vensim; nk++){
					if(AAcc[nk].agentid == agent){
						*k = nk;
						break;
					}
				}
			} else {
				for(nk=0; nk<num_tourism_ops; nk++){
					if(ATouristAcc[nk].agentid == agent){
						*k = nk;
						break;
					}
				}
			}
			break;
		case tourism_id: // Including recreational fishing
			if(using_vensim) {
				for(nk=0; nk<num_vensim; nk++){
					if(AVen[nk].agentid == agent){
						*k = nk;
						break;
					}
				}
			} else {
				for(nk=0; nk<num_tourism_ops; nk++){
					if(ATourist[nk].agentid == agent){
						*k = nk;
						break;
					}
				}
			}
			break;
		case tours_id: // Whale shark and other wildlife tour operators
			for(nk=0; nk<num_tourboats; nk++){
				if(ATour[nk].agentid == agent){
					*k = nk;
					break;
				}
			}
			break;
		case farmstay_id: // Tourism on farms
			for(nk=0; nk<num_farmstay; nk++){
				if(AFarmStay[nk].agentid == agent){
					*k = nk;
					break;
				}
			}
			break;
		case farms_id:  // Pastoral activities (livestock and crops) - can include national parks too
			for(nk=0; nk<num_farms; nk++){
				if(AFarm[nk].agentid == agent){
					*k = nk;
					break;
				}
			}
			break;
		case fishery_id:  // Commercial fisheries
			for(nk=0; nk<num_brokers; nk++){
				if(ABroker[nk].agentid == agent){
					*k = nk;
					break;
				}
			}
			break;
		case oil_n_gas_id:
			for(nk=0; nk<num_oilplatforms; nk++){
				if(AOil[nk].agentid == agent){
					*k = nk;
					break;
				}
			}
			break;
		case ports_id:
			for(nk=0; nk<num_ports; nk++){
				if(APort[nk].agentid == agent){
					*k = nk;
					break;
				}
			}
			break;
		case transport_id:
			for(nk=0; nk<num_transport; nk++){
				if(ATransport[nk].agentid == agent){
					*k = nk;
					break;
				}
			}
			break;
		case construction_id:  // Urban related industries - more price takers than setters for now
		case industrial_id:
		case warehouse_id:
		case retail_id:
		case office_id:
		case service_id:
		case hospital_id:
		case police_id:
			for(nk=0; nk<num_urban; nk++){
				if(AOther[nk].agentid == agent){
					*k = nk;
					break;
				}
			}
			break;
		default:
			fatal(1, "No default option for economic summations");
			break;
	}
    
	return;
}

int Economy::ExtendEndTime(double new_end_time)
{
	if ( !Collector::ExtendEndTime( new_end_time )) return 0;
    
	return 1;
}

/**
 * \brief Get the index of the given name in the list of rowHeadings given.
 *
 * This is used to find a row in a TBL file.
 * Code adopted from the touristmanager class (in touristmanager.cxx in tourism directory)
 *
 */
int Economy::GetEconRowIndex(int n, char *sname, char **rowHeadings) {
	for (int i = 0; i < n; i++) {
		if (strcmp(sname, rowHeadings[i]) == 0)
			return i;
	}
	fatal(1, "Economy::GetRowIndex. Failed to find %s in the given headings", name);
}
