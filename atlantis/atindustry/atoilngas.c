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
/* Oil production is Model IV (best fitting model) from Moroney & Berg 1999
 *
 * Price, demand and complicated production model is from Chyong Chi et al 2009
 */
/***************************************************** Initialisation routines ******************************************************/

void OilNGas::zero()
{
	/* Zero arrays and parameters here */
    
	// files
	exporttbl = 0;
    
	// arrays
	reserve_demand_ratio = 0;
	production_ratio = 0;
	resident_pop = 0;
	prop_bed_per_region = 0;
    
	TownIDs = 0;
    
	// parameters
	done_first_step = 0;
	num_Companies = 0;
	num_exports = 0;
	num_new_dev = 0;
	memory_period = 0;
	max_num_dev = 0;
	num_towns = 0;
	dirty_cache_layer = 1;
    
	simple_prod_model = 0;
	rnd_type = 0;
	use_global = 0;
	resident_layer = 0;
    
	thresh_undiscovered = 0.0;
	explore_const = 0.0;
	prod_scalar = 0.0;
	memory_length = 0.0;
	reserve_coefft = 0.0;
	operational_coefft = 0.0;
	price_coefft = 0.0;
	short_run_coefft = 0.0;
	ROI_coefft = 0.0;
	ROI_reg_coefft = 0.0;
	prodROI_coefft = 0.0;
	PROI_reg_coefft = 0.0;
	reserve_demand_coefft = 0.0;
	reserve_explore_coefft = 0.0;
	cost_coefft = 0.0;
	prod_coefft = 0.0;
	prod_ratio_coefft = 0.0;
	reserve_prod_delay_coefft = 0.0;
	market_coefft = 0.0;
	consumption_econ_coefft = 0.0;
	national_demand = 0.0;
	tot_exports = 0.0;
	adjust_speed = 0.0;
	crew_per_barrel = 0.0;
	explore_cost_scalar = 0.0;
	init_cost_exploration = 0.0;
	drilling_anal_delay = 0.0;
	demand_growth_rate = 0.0;
	intital_total_demand = 0.0;
	default_reserve_demand_ratio = 0.0;
	default_production_ratio = 0.0;
	radius = 0.0;
	damage_rate_a = 0.0;
	damage_rate_b = 0.0;
	days_lost = 0.0;
	repair_cost_rate = 0.0;
	valueadd_coefficient = 0.0;
    
	// variables
	cost_per_vol = 0.0;
	well_head_price = 0.0;
	proved_reserves = 0.0;
	tot_demand = 0.0;
	tot_production = 0.0;
	tot_valueadded = 0.0;
	tot_current_reserve = 0.0;
	tot_wages = 0.0;
	long_run_reserve_demand_ratio = 0.0;
	long_run_production_ratio = 0.0;
	prop_undiscovered = 0.0;
	tot_reserve = 0.0;
	tot_employment = 0.0;
	tot_resident = 0.0;
	avg_annual_salary = 0.0;
    
	// data structures
	development_pipeline = 0;
	OilCo = 0;
	Exports = 0;
    
	// Node names
	TownNames = 0;
	CoNames = 0;
    
	Outfile = NULL;
    
	return;
}

OilNGas::OilNGas(char *txn, double st, double et, R3 loc, char *prj) :
PrjAgent( txn, txn, st, et, 0, prj )
{
	zero();
	class_id = CLASS_OILNGAS;
	classname = GetCName(class_id);
	default_dt = Times::YEAR; // Could potentially be monthly in concept but the models in literature are annual
    
	mid_point = loc;
}

OilNGas::~OilNGas()
{
#if defined(This_should_never_be_freed_if_initialised_by_parameter)
	if (filename)
		Free(filename);
#endif
	if (Outfile)
		fclose(Outfile);
    
	if(TownIDs) Free(TownIDs);
	// check arrays
	if(reserve_demand_ratio)
		Free(reserve_demand_ratio);
	if(production_ratio)
		Free(production_ratio);
    
	// data structures
	if(resident_pop) Free(resident_pop);
	if(prop_bed_per_region) Free(prop_bed_per_region);
	if(development_pipeline) Free(development_pipeline);
    
	if(OilCo) Free(OilCo);
    
	if (TownNames) Free(TownNames);
	if (CoNames) Free(CoNames);
	if (Exports) Free(Exports);
    
	// exports time series file
	if(exporttbl) delete exporttbl;
}

int OilNGas::PostInit(int pass, double start_time, double end_time)
{
	int i = 0;
    
	printf("loading %s\n", name);
    
	if (!Agent::PostInit(pass, start_time, end_time))
		return 0;
    
	/** Initialise parameters **/
	// int parameters
	if (CoNames)
		Free(CoNames);
	CoNames = PGetNodes(taxon, classname, "Companies", NULL);
	if (!CoNames)
		fatal(1, "no towns to evaluate for %s", name);
	for (num_Companies = 0; CoNames[num_Companies]; num_Companies++);
    
	max_num_dev = PGetI(PARAM_REQ, taxon, classname, "Developments", "MaxPossible", NULL);
	num_new_dev = 0;
    
	simple_prod_model = PGetI(PARAM_REQ, taxon, classname, "ProductionModel", NULL);
	use_global = PGetI(PARAM_REQ, taxon, classname, "GlobalProductionRatio", NULL);
	rnd_type = PGetI(PARAM_REQ, taxon, classname, "RandomModel", NULL);
    
	// doubles
	radius = PGetN(PARAM_REQ, taxon, classname, "Radius", NULL);
    
	damage_rate_a = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "DamagePerStormLevel_A", NULL);
	damage_rate_b = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "DamagePerStormLevel_B", NULL);
	days_lost = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "DaysLostPerStormLevel", NULL);
	repair_cost_rate = PGetN(PARAM_REQ, taxon, classname, "DamageRepairCostRate", NULL);
    
	operational_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "Operational", NULL);
	price_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "Price", NULL);
	short_run_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "ShortRun", NULL);
	ROI_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "ReturnOnInvestment", NULL);
	ROI_reg_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "RegressionReturnOnInvestment", NULL);
	prodROI_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "ProductionReturnOnInvestment", NULL);
	PROI_reg_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "RegProdReturnOnInvestment", NULL);
	reserve_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "Reserve", NULL);
	reserve_demand_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "ReserveDemand", NULL);
	reserve_explore_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "ReserveExplore", NULL);
	cost_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "Cost", NULL);
	prod_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "Production", NULL);
	prod_ratio_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "ProductionRatio", NULL);
	reserve_prod_delay_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "ProductionDelay", NULL);
	market_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "Market", NULL);
	consumption_econ_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "Consumption", NULL);
    
	prod_scalar = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "ProductionScalar", NULL);
	valueadd_coefficient = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Coefficient", "ValueAdd", NULL);
    
	intital_total_demand = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "TotalDemand", NULL);
	national_demand = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "NationalDemand", NULL);
	tot_exports = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "Exports", NULL);
	demand_growth_rate = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "DemandGrowthrate", NULL);
	crew_per_barrel = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "CrewPerBarrel", NULL);
	avg_annual_salary = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "AvgAnnualSalary", NULL);
	init_cost_exploration = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "CostExploration", NULL);
	drilling_anal_delay = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "DrillingDelay", NULL);
	adjust_speed = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "BaseRates", "AdjustmentSpeed", NULL);
	explore_cost_scalar = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "BaseRates", "ExploreScalar", NULL);
	explore_const = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "BaseRates", "ExploreConst", NULL);
	thresh_undiscovered = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "BaseRates", "ExploreUndiscoveredThreshold", NULL);
	cost_per_vol = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "CostPerVolume", NULL);
	well_head_price = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "WellHeadPrice", NULL);
	proved_reserves = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "ProvedReserves", NULL);
	tot_reserve = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "TotalReserves", NULL);
	prop_undiscovered = 1 - (proved_reserves / tot_reserve);
    
	printf("Time: %f starting prop_undiscovered: %f proved_reserves: %f, tot_reserve: %f\n", subjective_time, prop_undiscovered, proved_reserves, tot_reserve);
    
	double base_price = PGetN(PARAM_REQ, taxon, classname, "BaseRates", "WholesalePrice", NULL);
    
	memory_period = PGetI(PARAM_REQ|PARAM_NOU, taxon, classname, "BlackBook", "MemoryLength", NULL);
	memory_length = (double)(memory_period);
    
	if(reserve_demand_ratio) Free(reserve_demand_ratio);
	reserve_demand_ratio = (double *)Calloc(memory_period+1,sizeof(double));
	if(!reserve_demand_ratio) abort();
    
	if(production_ratio) Free(production_ratio);
	production_ratio = (double *)Calloc(memory_period+1,sizeof(double));
	if(!production_ratio) abort();
    
	default_reserve_demand_ratio = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "BaseRates", "ReserveDemandRatio", NULL);
	default_production_ratio = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "BaseRates", "ProductionRatio", NULL);
    
	for(i=0; i<memory_period+1; i++){
		reserve_demand_ratio[i] = default_reserve_demand_ratio;
		production_ratio[i] = default_production_ratio;
	}
    
	// init towns
	if (TownNames)
		Free(TownNames);
	TownNames = PGetNodes(taxon, classname, "Towns", NULL);
	if (!TownNames)
		fatal(1, "no towns to evaluate for %s", name);
	for (num_towns = 0; TownNames[num_towns]; num_towns++);
    
	if(resident_pop) Free(resident_pop);
	resident_pop = (double *)Calloc(num_towns, sizeof(double));
	if(!resident_pop) abort();
    
	if(prop_bed_per_region) Free(prop_bed_per_region);
	prop_bed_per_region = (double *)Calloc(num_towns, sizeof(double));
	if(!prop_bed_per_region) abort();
    
	// data structures
	if(development_pipeline) Free(development_pipeline);
	development_pipeline = (DevInfo *)Calloc(max_num_dev,sizeof(DevInfo));
	if(!development_pipeline) abort();
    
	for (i=0; i<max_num_dev; i++) {
		development_pipeline[i].amt = 0.0;
		development_pipeline[i].time_open = DBL_MAX;
		development_pipeline[i].company = -1;
		development_pipeline[i].done = 0;
	}
    
	if(OilCo) Free(OilCo);
	OilCo = (CompanyInfo *)Calloc(num_Companies,sizeof(CompanyInfo));
	if(!OilCo) abort();
    
	for(i=0; i<num_Companies; i++) {
		OilCo[i].reserve = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Companies", CoNames[i], "Reserve", NULL);
		OilCo[i].last_production = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Companies", CoNames[i], "StartingProduction", NULL);
		OilCo[i].desire_production = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Companies", CoNames[i], "StartingDesiredProduction", NULL);
		OilCo[i].days_operational = PGetN(PARAM_REQ, taxon, classname, "Companies", CoNames[i], "DaysOperational", NULL);
		OilCo[i].bias = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Companies", CoNames[i], "ProductionBias", NULL);
		OilCo[i].cv = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Companies", CoNames[i], "ProductionVariance", NULL);
		OilCo[i].prop_localhousing = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Companies", CoNames[i], "PropCrewLiveLocal", NULL);
		OilCo[i].base_invest_rate = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Companies", CoNames[i], "BaseInvestmentRate", NULL);
		OilCo[i].base_prod_cost = PGetN(PARAM_REQ, taxon, classname, "Companies", CoNames[i], "BaseProductionCost", NULL);
		OilCo[i].prop_national_demand = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Companies", CoNames[i], "ProportionOfMarket", NULL);
        
		// Follow are set dynamically below
		OilCo[i].rel_prod_ratio = 0.0;
		OilCo[i].live_local = 0.0;
		OilCo[i].return_on_invest = 0.0;
		OilCo[i].prop_rev_invest_in_exploration = 0.0;
		OilCo[i].investment_in_exploration = 0.0;
		OilCo[i].prop_rev_invest_in_prod = 0.0;
		OilCo[i].desire_production_invest = 0.0;
		OilCo[i].prod_cost = 0.0;
		OilCo[i].act_prod_cost = 0.0;
		OilCo[i].prod_unit_cost = 0.0;
		OilCo[i].cost_of_exploration = 0.0;
		OilCo[i].tot_unit_cost = 0.0;
		OilCo[i].demand = 0.0;
        
		// Initialise starting values for consumption and demand
		OilCo[i].rel_reserve_demand = default_reserve_demand_ratio;
		OilCo[i].whole_sale_price = base_price;
		OilCo[i].revenue = OilCo[i].whole_sale_price * OilCo[i].last_production;
		OilCo[i].market_consumption_of_product = market_coefft * pow(OilCo[i].whole_sale_price, consumption_econ_coefft)
        * OilCo[i].prop_national_demand * (national_demand + tot_exports);
		OilCo[i].base_prod_cost *= OilCo[i].last_production;
		OilCo[i].jobs = OilCo[i].last_production * crew_per_barrel;
		OilCo[i].wages = OilCo[i].jobs * avg_annual_salary;
		OilCo[i].tot_cost = OilCo[i].base_prod_cost + OilCo[i].wages ;
		OilCo[i].production = OilCo[i].last_production;
		tot_production += OilCo[i].production;
		tot_demand += OilCo[i].market_consumption_of_product;
		tot_resident += OilCo[i].prop_localhousing * OilCo[i].jobs;
	}
    
	double n_region = (double)(num_towns);
	for(i=0; i<num_towns; i++){
		prop_bed_per_region[i] = 1.0 / num_towns;
	}
    
	/* Load exports time series */
	load_exports();
    
	/* Load interagency dependencies at start of the first time step */
	dirty_cache_layer = 1;
    
	/* Create output file */
	filename = PGetS(PARAM_REQ, taxon, classname, "output_filename", NULL);
	Outfile = OutputStatus(Outfile, filename, start_time);
    
	ReInsertTick(1); // insert first tick into queue
    
	printf("%s loaded\n", name);
    
	return 1;
}

/* Load exports time series, buffering would make more sense, but it will be a short time series
 * with one value per year so loading it all is not a big overhead
 */
void OilNGas::load_exports()
{
	char *tsfile = PGetS( PARAM_NOR|PARAM_OPT, name, classname, "Exports", "file", NULL );
	if ( tsfile ) {
		exporttbl = new MTBL( tsfile );
		if ( !exporttbl ) abort();
		if ( !exporttbl->GetNumColumns()) fatal( 1, "Missing export data - no columns present" );
		num_exports = exporttbl->GetNumRecords();
		if(!num_exports) fatal( 1, "Missing export data - no rows" );
        
		process_parameters( exporttbl, name, classname, "Exports", NULL );
		char *time = PGetS( PARAM_NOR|PARAM_REQ, name, classname, "Exports", "default_time", NULL );
		int extime_col = exporttbl->GetColumnNum( time );
		if ( extime_col < 0 ) fatal( 1, "exports time not found for %s", name );
		if ( exporttbl->GetColumnType( extime_col ) != Table::TIME )
			fatal( 1, "Time column is not a time type" );
        
		char *strexports = PGetS( PARAM_NOR|PARAM_REQ, name, classname, "Exports", "default_exports", NULL );
		int export_col = exporttbl->GetColumnNum( strexports );
		if ( export_col < 0 ) fatal( 1, "exports not found for %s", name );
		if ( exporttbl->GetColumnType( export_col ) != Table::NUMBER )
			fatal( 1, "Export volume column is not a numeric (F) type" );
        
		if ( !exporttbl ) abort();
		double *exval = exporttbl->GetFColumn( export_col );
		double *tval = exporttbl->GetTColumn( extime_col );
        
		/* Create Exports array */
		if(Exports) Free(Exports);
		Exports = (DevInfo *)Calloc(num_exports,sizeof(DevInfo));
		if(!Exports) abort();
        
		for(int n=0; n<num_exports; n++){
			Exports[n].time_open = tval[n];
			Exports[n].amt = exval[n];
		}
        
		if ( exporttbl ) delete exporttbl;
		exporttbl = 0;
        
	} else {
		if ( exporttbl ) delete exporttbl;
		exporttbl = 0;
	}
    
	return;
}


/* Load town agents */
void OilNGas::load_towns()
{
	resident_layer = -1; // Initialise
    
	if(TownIDs) Free(TownIDs);
	TownIDs = (int *)Calloc(num_towns,sizeof(int));
	if(!TownIDs) abort();
    
	int any_towns = 0;
	for(int i=0; i<num_towns; i++){
		if (!load_town_layer(TownNames[i], &TownIDs[i])) {
			VERBOSE("init_env", "Unable to find town agent");
			warning("oil-n-gas missing town agent");
		}
		if(TownIDs[i] >= 0){
			any_towns++;
		}
	}
	if(any_towns < 1)
		fatal(1,"%s failed to find any valid towns (any_towns: %d)", name, any_towns);
    
	return;
}

int OilNGas::load_town_layer(char *var, int *xid)
{
    
	char *ename = PGetS(PARAM_REQ|PARAM_NOR|PARAM_NOU, taxon, classname, "Towns", var, "agent", NULL);
	*xid = SearchAgent::FindAgentByName(CLASS_URBAN, ename);
    
	if (*xid < 0)
		return 0;
	char *lstr = "swingshift";  // these are residents who work in oil and gas sector
	if(resident_layer < 0){
		if (lstr) {
			resident_layer = Urban::GetLayerNum(KID(*xid), lstr);
			if (resident_layer < 0)
				fatal(1, "%s cannot find layer %s in agent %s", name, lstr, ename);
			return 1;
		}
		// string should be non zero given its specifically set above
		abort();
		return 0;
	} else
		return 1;
}

/***************************************************** Attribute and query routines *****************************************************/
int OilNGas::Isa(int mask)
{
	if ((mask & CLASS_MASK) == CLASS_OILNGAS) return 1;
	else if (Influence::Isa(mask)) return 1;
	else return PrjAgent::Isa(mask);
}

int OilNGas::Compatibility()
{
	return PrjAgent::Compatibility() & (ATTR);
}

#warning how do I add stuff to pack data structures using either gift or old SetState setup?

void *OilNGas::GetState( int *sz )
{
	assert(sz);
	void *v[2];
	int l[2];
    
	v[0] = PrjAgent::GetState(&l[0]);
	if(exporttbl) v[1] = exporttbl->GetState( &l[1] );
	else v[1] = 0, l[1] = 0;
    
	void *d = pack_mem(v, l, 2, sz);
	if (v[0]) Free(v[0]);
	if (v[1]) Free(v[1]);
	return d;
    
    
}

void OilNGas::SetState( void *d, int sz )
{
	void **v;
	int *l;
    
	abort();
#if 0
	int n = unpack_mem(d, sz, &v, &l);
	if (n != 2) abort();
	PrjAgent::SetState(v[0], l[0]);
	if (exporttbl) delete exporttbl;
	if(v[1]) exporttbl = new MBTL( v[1], l[1] );
#endif
    
	Free(v);
	Free(l);
}

void *OilNGas::Get(int attribute, void *args, int args_size, void *data, int *size)
{
    
	R3 r3;
	double d;
    
	if (Influence::Isa(attribute))
		return Influence::Get(attribute, args, args_size, data, size);
    
	if (PrjAgent::Isa(attribute))
		return PrjAgent::Get(attribute, args, args_size, data, size);
    
	switch(attribute) {
		case ATTR_OILNGAS_PRODUCTION:
		case ATTR_OILNGAS_EMPLOYMENT:
		case ATTR_OILNGAS_WAGES:
		case ATTR_OILNGAS_RESIDENTS:
		case ATTR_OILNGAS_VALUEADD:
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
    
	if (size) *size = 0;
	return 0;
}

int OilNGas::Set( int attribute, void *data, int size )
{
	if (PrjAgent::Isa(attribute))
		return PrjAgent::Set(attribute, data, size);
	else
		fatal(1,"Need to code in setting of oilngas attributes");
}

void OilNGas::Reset()
{
	PrjAgent::Reset();
	Influence::Reset();
	exporttbl = 0;
    
#warning what else needs to get set here?
}

int OilNGas::ReInit( int attach )
{
	if(!PrjAgent::ReInit( attach )) return 0;
    
#ifdef USE_NEW_INFLUENCE
	if (!Influence::Init2(taxon))
		return 0;
#else
	if (!Influence::Init(taxon)) return 0;
#endif
	return 0;
    
}

int OilNGas::setInfluence(double time, double duration, Polygon *parea, double intensity, char *category, int culprit)
{
	int i = 0;
	double new_damage = 0.0;
    
	// Get size of impact
	int cid = Influence::GetCategoryID(category);
	if (cid < 0) {
		return 1;  // category is legitimately ignored
	}
    
	// Check hits the farm
	Polygon *p = new Polygon(mid_point, radius, 25);
	PolygonList *rc = p->Intersect2D(parea);
	if (!rc) {
		// not in area of interest
		delete p;
		return 1;
	}
    
	// Damage infrastructure
	for(i=0; i<num_Companies; i++) {
		new_damage = damage_rate_a * exp(intensity * damage_rate_b);
		OilCo[i].damage_cost += (new_damage * repair_cost_rate * duration);
		if(new_damage > 0.0)
			OilCo[i].period_closed += (intensity * days_lost * new_damage);
	}
    
	delete rc;
	delete p;
	return 1;
}

/*---------------------------- Get Layer information --------------------------------------*/

int OilNGas::GetNumLayers(KID2 (xid))
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(OilNGas,xid)getNumLayers();
#else
	abort();
#endif
}

int OilNGas::getNumLayers(){ return 4; }

double OilNGas::getValue(double t, R3 loc, int layer)
{
	switch (layer) {
		case ATTR_OILNGAS_PRODUCTION:
			return tot_production;
		case ATTR_OILNGAS_EMPLOYMENT:
			return tot_employment;
		case ATTR_OILNGAS_WAGES:
			return tot_wages;
		case ATTR_OILNGAS_RESIDENTS:
			return tot_resident;
		case ATTR_OILNGAS_VALUEADD:
			return tot_valueadded;
		default:
			abort();
	}
}

double OilNGas::GetValue(KID2(xid), double t, R3 location, int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(OilNGas,xid) getValue(t, location, layer);
#else
	abort();
#endif
}

int OilNGas::setValue(double t, R3 loc, int layer, double d)
{
	switch (layer) {
		case ATTR_OILNGAS_PRODUCTION:
		case ATTR_OILNGAS_EMPLOYMENT:
		case ATTR_OILNGAS_WAGES:
		case ATTR_OILNGAS_RESIDENTS:
		case ATTR_OILNGAS_VALUEADD:
			fatal(1,"It doesn't make sense with code as written to try and modified disgnostics dependent on variables - if want to modify production this way recode for oilngas");
			//tot_production = d; // as could be the way of applying a forced update, but may be more sensible to do that via demand modification
			break;
		default:
			abort();
			break;
	}
    
	return 0;
}

int OilNGas::SetValue( KID2( xid ), double t, R3 loc,
                      int layer, double value )
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(OilNGas,xid) setValue( t, loc, layer, value );
#else
	abort();
#endif
}

char *OilNGas::getLayerName (int layer) {
    assert( layer >= 0 );
    assert( layer < getNumLayers());
	switch(layer) {
        case ATTR_OILNGAS_PRODUCTION: return Strdup("production");
        case ATTR_OILNGAS_EMPLOYMENT: return Strdup("employment");
        case ATTR_OILNGAS_WAGES: return Strdup("wages");
        case ATTR_OILNGAS_RESIDENTS: return Strdup("residents");
        case ATTR_OILNGAS_VALUEADD: return Strdup("valueadded");
	}
	return 0;
}

char *OilNGas::GetLayerName(KID2(xid), int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(OilNGas,xid)getLayerName(layer);
#else
	abort();
#endif
}

int OilNGas::getLayerNum(char *layername) {
	if (!strcmp(layername, "production")) return ATTR_OILNGAS_PRODUCTION;
	else if (!strcmp(layername, "employment")) return ATTR_OILNGAS_EMPLOYMENT;
	else if (!strcmp(layername, "wages")) return ATTR_OILNGAS_WAGES;
	else if (!strcmp(layername, "residents")) return ATTR_OILNGAS_RESIDENTS;
	else if (!strcmp(layername, "valueadded")) return ATTR_OILNGAS_VALUEADD;
	else return -1;
	abort();
}

int OilNGas::GetLayerNum(KID2(xid), char *layername)
{
	assert(layername);
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(OilNGas,xid)getLayerNum(layername);
#else
	abort();
#endif
}

int OilNGas::getNumDetails(int i) { return num_Companies; }

int OilNGas::GetNumDetailLayers(KID2 (xid), int i)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(OilNGas,xid)getNumDetails(i);
#else
	abort();
#endif
}

/*------------------------ Indicative location -------------------------------------*/

R3 OilNGas::GetLocation( KID2( xid ) )
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(OilNGas,xid)getLocation();
#else
	abort();
#endif
}

R3 OilNGas::getLocation()
{
	return mid_point;
}

int OilNGas::ResetEconCounters(KID2( xid ))
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(OilNGas,xid)resetEconCounters();
#else
	abort();
#endif
}

int OilNGas::resetEconCounters()
{
	// Nothing to do here
	return 0;
}

/***************************************************** Actual guts of the agent behaviour and dynamics *****************************************************/
double OilNGas::Behaviour(double t, double dt)
{
	int doneit = 0;
	int i = 0;
	double step1 = 0.0;
	double found_homes = 0.0;
	double tot_settled = 0.0;
	double 	reserve_contrib = 0.0;
	double value = 0.0;
	double prop_yr_producing = 0.0;
	double inertia = 0.0;
	double potential_prod = 0.0;
	double new_prod = 0.0;
	double new_demand = 0.0;
	double new_reserve = 0.0;
	double new_jobs = 0.0;
	double new_beds = 0.0;
	double new_wages = 0.0;
	double days_operating = 0.0;
	double num_years = (t - start_at) / (Times::YEAR);
    
	//printf("Starting %s\n", name);
    
	/* Load interagent dependencies in first time step */
	if(dirty_cache_layer){
		load_towns();
		dirty_cache_layer = 0;
	}
    
	/* Get local resident numbers from the relevant urban agents */
	if(done_first_step){ // Don't update these until the cities have executed the first time round
		for(i=0; i<num_towns; i++){
			if(TownIDs[i] > -1){
				found_homes = Urban::GetResidents(KID(TownIDs[i]), t);
				tot_settled += found_homes;
				if(tot_resident)
					prop_bed_per_region[i] = found_homes / tot_resident;
				if(prop_bed_per_region[i] > 1.0)
					prop_bed_per_region[i] = 1.0;
				else if(found_homes)
					prop_bed_per_region[i] = 1.0;
				else
					prop_bed_per_region[i] = 0.0;
			}
		}
		if(tot_settled > tot_employment) // Sanity check as can't settle more workers than actually employing
			tot_settled = tot_employment;
        
		/* Update proportions resident */
		for(i=0; i<num_Companies; i++) {
			if(tot_resident && OilCo[i].prop_localhousing)
				OilCo[i].prop_localhousing *= tot_settled / tot_resident;  // Pro-rata scaling for now
			else if(tot_settled && tot_resident)
				OilCo[i].prop_localhousing = tot_settled / tot_resident;
			else if(tot_settled)
				OilCo[i].prop_localhousing = 1.0;
			else
				OilCo[i].prop_localhousing = 0.0;
            
			if(OilCo[i].prop_localhousing > 1.0)
				OilCo[i].prop_localhousing = 1.0;
		}
	}
    
	/* Update reserve status - ratio reserves to demand */
	Update_Reserve_Demand();
    
	/* Update production ratio */
	Update_Production_Ratio();
    
	for(i=0; i<num_Companies; i++) {
		if(!simple_prod_model){
            /* Exploration model */
			Do_Exploration(t,dt,i);
            
            /* Production model */
			Find_Production(t,dt,i);
		} else {
            /* Get production (being aware of depletion possibly cutting this short) */
			reserve_contrib = pow(OilCo[i].reserve,reserve_coefft);
			value = pow(well_head_price,price_coefft);
			days_operating = OilCo[i].days_operational - OilCo[i].period_closed;
			if(days_operating < 0.0)
				days_operating = 0.0;
			prop_yr_producing = pow(days_operating,operational_coefft);
			inertia = pow(OilCo[i].last_production,adjust_speed);
			potential_prod = exp(short_run_coefft) * reserve_contrib * value * prop_yr_producing * inertia;
			OilCo[i].production = Random_Variance(rnd_type, potential_prod, OilCo[i].bias, OilCo[i].cv);
            
            /* Deplete the reserve */
			OilCo[i].reserve -= OilCo[i].production;
            
            /* Production costs - done in Find_Production() for complex model */
			if(OilCo[i].production)
				OilCo[i].prod_unit_cost = OilCo[i].base_prod_cost * prod_coefft / OilCo[i].production;
			else
				OilCo[i].prod_unit_cost = OilCo[i].base_prod_cost;
			step1 = Max(prop_undiscovered,thresh_undiscovered);
			explore_cost_scalar = pow(step1,reserve_explore_coefft);
			OilCo[i].cost_of_exploration = explore_cost_scalar * init_cost_exploration;
		}
		/* Calculate workers involved and how many live in region */
		OilCo[i].jobs = OilCo[i].production * crew_per_barrel;
		OilCo[i].wages = OilCo[i].jobs * avg_annual_salary;
		OilCo[i].live_local = OilCo[i].jobs * OilCo[i].prop_localhousing;
        
		/* Update costs */
		OilCo[i].tot_cost = (OilCo[i].cost_of_exploration + OilCo[i].prod_unit_cost) * OilCo[i].production + OilCo[i].wages + OilCo[i].damage_cost;
		OilCo[i].damage_cost = 0.0;
        
		/* New prices */
		OilCo[i].tot_unit_cost = OilCo[i].cost_of_exploration + OilCo[i].prod_unit_cost;
		OilCo[i].whole_sale_price = price_coefft * OilCo[i].tot_unit_cost * pow(OilCo[i].rel_reserve_demand, reserve_prod_delay_coefft);
        
		//printf("Time: %f %s price: %f, coefft: %f, unit_cost: %f, demand: %f, delay: %f\n", subjective_time, name, OilCo[i].whole_sale_price, price_coefft, OilCo[i].tot_unit_cost, OilCo[i].rel_reserve_demand, reserve_prod_delay_coefft);
        
		/* Look at demand - in future could also introduce substitution (where as one resource
		 * gets expensive it gets swapped out for alternative energy sources or markets)
		 * This is in the Chi et al 2010 paper.
		 * At present the substitution isn't included - when include it then will need an equation
		 * dealing with the substitution.
		 */
		tot_exports = getExports(t);  // time series read
		national_demand = intital_total_demand * exp(num_years * demand_growth_rate);  // could also do a time series read here too
		OilCo[i].market_consumption_of_product = market_coefft * pow(OilCo[i].whole_sale_price, consumption_econ_coefft)
        * OilCo[i].prop_national_demand * (national_demand + tot_exports);
		OilCo[i].demand = OilCo[i].market_consumption_of_product; // Use this for now until corrected by a different model
        
		/* Update total revenue to the company from sales */
		OilCo[i].revenue = OilCo[i].whole_sale_price * Min(OilCo[i].market_consumption_of_product, OilCo[i].production);
        
		/* Update totals */
		new_prod += OilCo[i].production;
		new_demand += OilCo[i].demand;
		new_reserve += OilCo[i].reserve;
		new_jobs += OilCo[i].jobs;
		new_beds += OilCo[i].live_local;
		new_wages += OilCo[i].wages;
        
		//printf("Time: %f %s revenue: %f, price: %f, consumption: %f, production: %f (new_prod: %f, new_demand: %f, tot_prod: %f, tot_demand: %f)\n", subjective_time, name, OilCo[i].revenue, OilCo[i].whole_sale_price, OilCo[i].market_consumption_of_product, OilCo[i].production, new_prod, new_demand, tot_production, tot_demand);
		//printf("Time: %f %s consumption: %f, coefft: %f, price: %f, econ: %f, demand: %f, nat_dem: %f, exports: %f\n", subjective_time, name, OilCo[i].market_consumption_of_product, market_coefft, OilCo[i].whole_sale_price, consumption_econ_coefft, OilCo[i].prop_national_demand, national_demand, exports);
        
        // Emission rates
        bm->boxes[b].land.atm_emissions[job_heavyindustry_id] = bm->boxes[b].land.indust_prod[job_heavyindustry_id] * IndustryArray[job_heavyindustry_id].params[emission_rate_id];
        bm->boxes[b].land.solid_waste[job_heavyindustry_id] = bm->boxes[b].land.indust_prod[job_heavyindustry_id] * IndustryArray[job_heavyindustry_id].params[solidwaste_rate_id];
        bm->boxes[b].land.liquid_waste[job_heavyindustry_id] = bm->boxes[b].land.indust_prod[job_heavyindustry_id] * IndustryArray[job_heavyindustry_id].params[liquidwaste_rate_id];

	}
    
	/* Update reserve demand ratio records */
	reserve_demand_ratio[memory_period] = proved_reserves / (tot_demand + small_num);
	production_ratio[memory_period] = proved_reserves / (tot_production + small_num);
    
	/* Update overall totals */
	tot_production = new_prod;
	tot_demand = new_demand;
	tot_employment = new_jobs;
	tot_current_reserve = new_reserve;
	tot_wages = new_wages;
	tot_valueadded = new_prod * valueadd_coefficient;
    
	if(done_first_step) // Don't update this for the first timestep as the cities may not have executed as yet (so may zero tot_residents)
		tot_resident = new_beds;
    
	/* Allocate those who are resident in the system to the relevant urban agents */
	for(i=0; i<num_towns; i++){
		resident_pop[i] = prop_bed_per_region[i] * tot_resident;
		doneit = Urban::SetResidents(KID(TownIDs[i]), t, resident_pop[i],i);
	}
    
	// Write output
	Outfile = OutputStatus(Outfile, filename, t);
    
	//printf("Ending %s\n", name);
    
	done_first_step = 1;
    
	return dt;
    
}

/** Updating ratio of remaining known reserves to demand **/
void OilNGas::Update_Reserve_Demand()
{
	/* Update values in long term record */
	long_run_reserve_demand_ratio = 0.0;
	for(int i=0; i<memory_period; i++){ // remembering most recent is stored in spot memory_period in vector of size memory_period+1
		reserve_demand_ratio[i] = reserve_demand_ratio[i+1];
		long_run_reserve_demand_ratio += reserve_demand_ratio[i];
	}
	long_run_reserve_demand_ratio /= memory_length; // memory_length is double form of memory_period
    
	// Value for this new time step will be applied at the end of Behaviour();
    
	return;
}

/** Updating ratio of production **/
void OilNGas:: Update_Production_Ratio()
{
	/* Update values in long term record */
	long_run_production_ratio = 0.0;
	for(int i=0; i<memory_period; i++){ // remembering most recent is stored in spot memory_period in vector of size memory_period+1
		production_ratio[i] = production_ratio[i+1];
		long_run_production_ratio += production_ratio[i];
	}
	long_run_production_ratio /= memory_length; // memory_length is double form of memory_period
    
	// Value for this new time step will be applied at the end of Behaviour();
    
	return;
}

/** Exploration model - for use in more complex production model version **/
void OilNGas::Do_Exploration(double t, double dt, int i)
{
	double discovery_rate = 0.0;
	double new_reserve = 0.0;
	double step1 = 0.0;
	double num_comp = (double)(num_Companies);
	double even_discovery = 1.0 / num_comp;
	int orign = 0;
	int j = 0;
    
	/* Do new exploration */
	if(long_run_reserve_demand_ratio)
		OilCo[i].rel_reserve_demand = reserve_demand_ratio[memory_period] / long_run_reserve_demand_ratio;  // most recent demand ratio vs long term average
	else
		OilCo[i].rel_reserve_demand = reserve_demand_ratio[memory_period];
    
	if(OilCo[i].tot_cost)
		OilCo[i].return_on_invest = (OilCo[i].whole_sale_price * OilCo[i].production) / OilCo[i].tot_cost;  // prices vs costs (i.e. return on investment (ROI))
	else
		OilCo[i].whole_sale_price / small_num;		// As a proxy, should never actually get here
	OilCo[i].prop_rev_invest_in_exploration = pow(OilCo[i].return_on_invest, ROI_coefft); // investment related to demand and ROI
	OilCo[i].prop_rev_invest_in_exploration *= pow(OilCo[i].rel_reserve_demand, reserve_demand_coefft) * OilCo[i].base_invest_rate;
	OilCo[i].prop_rev_invest_in_exploration *= exp(ROI_reg_coefft); // From Chi et al 2010 paper equations 6 and 7
	OilCo[i].investment_in_exploration = OilCo[i].prop_rev_invest_in_exploration * OilCo[i].revenue;
	step1 = Max(prop_undiscovered,thresh_undiscovered);		// From Figure 2 there is a bound at ~0.7
	explore_cost_scalar = pow(step1,reserve_explore_coefft) - explore_const;
	OilCo[i].cost_of_exploration = explore_cost_scalar * init_cost_exploration;
	discovery_rate = Min(even_discovery,(OilCo[i].investment_in_exploration / OilCo[i].cost_of_exploration)); // Otherwise can discover more than is there
	new_reserve = discovery_rate * prop_undiscovered * tot_reserve; // new discoveries
	proved_reserves += new_reserve;
	if(tot_reserve)
		prop_undiscovered -= new_reserve / tot_reserve; // update fraction undiscovered as effects costs and ease of exploration
	else
		prop_undiscovered = 0.0;
    
	//printf("Time: %f %s co: %d has new_reserve amt: %f (discovery_rate: %f, prop_undiscovered: %f, tot_reserve: %f) \n", subjective_time, name, i, new_reserve, discovery_rate, prop_undiscovered, tot_reserve);
    
	if(new_reserve > 0.0){
		development_pipeline[num_new_dev].amt = new_reserve;
		development_pipeline[num_new_dev].time_open = t + drilling_anal_delay; // when will come on line
		development_pipeline[num_new_dev].company = i;
		development_pipeline[num_new_dev].done = 0;
        
		if((num_new_dev+2) > max_num_dev){ // +2 as have to leave space for the upcoming ++
			// Realloc to provide space
			orign = max_num_dev;
			max_num_dev = num_new_dev+2;
			development_pipeline = (DevInfo *)Realloc(development_pipeline, max_num_dev*sizeof(DevInfo));
			for (j=orign; j<max_num_dev; j++) {
				development_pipeline[j].amt = 0.0;
				development_pipeline[j].time_open = DBL_MAX;
				development_pipeline[j].company = -1;
				development_pipeline[j].done = 0;
			}
		}
		num_new_dev++;
	}
    
	/* Bring new reserves on line */
	for(j=0; j<num_new_dev; j++){
		if(t >= development_pipeline[j].time_open){
			if((development_pipeline[j].company == i) && (!development_pipeline[j].done)){
				// This company has new platforms coming on line
				OilCo[i].reserve += development_pipeline[j].amt;
				development_pipeline[j].done = 1;
                
				//printf("Time: %f %s co: %d has reserve: %f pipeline: %d amt: %f\n", subjective_time, name, i, OilCo[i].reserve, j, development_pipeline[j].amt);
                
			}
		}
	}
    
	// Now tidy up old pipelines
	for(j=0; j<num_new_dev-1; j++){
		if(development_pipeline[j].done){
			// Shuffle everything along
			development_pipeline[i].amt = development_pipeline[i+1].amt ;
			development_pipeline[i].time_open = development_pipeline[i+1].time_open;
			development_pipeline[i].company = development_pipeline[i+1].company;
			development_pipeline[i].done = development_pipeline[i+1].done;
			num_new_dev--;
		}
	}
    
	for(j=num_new_dev; j<max_num_dev; j++){
		development_pipeline[j].amt = 0.0;
		development_pipeline[j].time_open = DBL_MAX;
		development_pipeline[j].company = -1;
		development_pipeline[j].done = 0;
	}
    
	return;
}

/** Production model - for complex model version **/
void OilNGas::Find_Production(double t, double dt, int i)
{
	double days_operating = (OilCo[i].days_operational - OilCo[i].period_closed) / Times::YEAR;
	if(days_operating < 0.0)
		days_operating = 0.0;
	if(days_operating > 1.0)
		days_operating = 1.0;
    
	/* Update production */
	OilCo[i].production = Min(OilCo[i].desire_production, OilCo[i].market_consumption_of_product);
	if(OilCo[i].production > OilCo[i].reserve)
		OilCo[i].production = OilCo[i].reserve;
	if(OilCo[i].production < 0.0)
		OilCo[i].production = 0.0;
	OilCo[i].production *= days_operating;
    
	/* Determine costs */
	if(use_global)
		OilCo[i].rel_prod_ratio = production_ratio[memory_period] / long_run_production_ratio;
	else
		OilCo[i].rel_prod_ratio = (OilCo[i].production / OilCo[i].reserve) / long_run_production_ratio;
    
	OilCo[i].prod_cost = exp(cost_coefft) * pow(prod_scalar * OilCo[i].rel_prod_ratio,prod_ratio_coefft);
	OilCo[i].act_prod_cost = cost_per_vol * OilCo[i].production;
	if(OilCo[i].production) {
		OilCo[i].prod_unit_cost = OilCo[i].base_prod_cost * OilCo[i].prod_cost / OilCo[i].production;
	} else
		OilCo[i].prod_unit_cost = 0.0;
	OilCo[i].prop_rev_invest_in_prod = pow(OilCo[i].return_on_invest, prodROI_coefft);
	OilCo[i].prop_rev_invest_in_prod *= exp(PROI_reg_coefft); // From Chi et al 2010 paper equations 15
	OilCo[i].desire_production_invest = OilCo[i].prop_rev_invest_in_prod * (OilCo[i].revenue - OilCo[i].investment_in_exploration);
	OilCo[i].desire_production = OilCo[i].desire_production_invest / (OilCo[i].prod_unit_cost + small_num);
    
	if(OilCo[i].desire_production < 0.0){
		if(OilCo[i].reserve > 0.0){
			OilCo[i].desire_production = OilCo[i].reserve / default_production_ratio;
		} else
			OilCo[i].desire_production = 0.0;
	}
    
	return;
}

/** Load export time series latest value **/
double OilNGas::getExports( double t )
{
	//char *tstr = Times::Time2StrF(t);
    
	for(int n=0; n<num_exports; n++){
		//char *tstr2 = Times::Time2StrF(Exports[n].time_open);
		//printf("Time: %f exports time: %f amt: %f (current %s vs file  val %s) \n", subjective_time, Exports[n].time_open, Exports[n].amt, tstr, tstr2);
        
		if ( Exports[n].time_open >= t ){
			//Free(tstr);
			return Exports[n].amt;
		}
		//Free(tstr2);
	}
	//Free(tstr);
	return 0.0;
}


/****************************************************** Output  status ********************************************************************************/
FILE *OilNGas::OutputStatus(FILE *fp, char *name, double t)
{
	int j = 0;
	//char fname[2048];
	char *fname = (char*)Malloc(strlen(name)+5);
	sprintf(fname, "%s.tbl", name);
    
	if (!fp) {
		fp = fopen(fname, "w");
		if (!fp) {
			fprintf(stderr, "No file for tbl dump\n");
			abort();
		}
        
		fprintf(fp, "TBL\n");
		fprintf(fp, "Time Date company reserves production costs revenue employment wages residents\n");
		fprintf(fp, "T C C F F F F F F\n");
        
	}
    
	char *tstr = Times::Time2StrF(t);
	for(int i=0; i<num_Companies; i++){
		fprintf(fp, "\%lld ", Times::Time2LL(t)); // Time
		fprintf(fp, "%s ", tstr); // Date
		fprintf(fp,"%s ", CoNames[i]);
		fprintf(fp,"%f %f %f %f %f %f %f\n", OilCo[i].reserve, OilCo[i].production, OilCo[i].tot_cost, OilCo[i].revenue, OilCo[i].jobs, OilCo[i].wages, (OilCo[i].prop_localhousing * OilCo[i].jobs));
	}
    
	Free(tstr);
	Free(fname);
    
	return fp;
}

/***************************************************** Helper routines ****************************************************************************************/

// Put in any routines like Monod functions etc that are needed by the main routines

double OilNGas::Random_Variance(int rnd_type, double true_val, double a, double v)
{
	double ans = 0.0;
	double rndnum = 0.0;
	double step1 = 0.0;
	double step2 = 0.0;
	double step3 = 0.0;
    
	switch(rnd_type) {
		case uniform_err: /* Uniform */
			step1 = - a * true_val;
			step2 = a * true_val;
			rndnum = step1 + kernel->urnd() * step2;
			ans = true_val + rndnum;
			break;
		case normal_err:              /* Normal */
			step1 = kernel->urnd();
			step2 = kernel->urnd();
			step3 = sqrt(-2.0 * log(step1)) * cos(2.0 * 3.1415926 * step2);
			ans = step3 * sqrt(v) + true_val * a;
			break;
		case lognorm_err:             /* Lognormal - note - v/2 is the bias correction term
                                       needed when generating lognorml by exponentiating a standard normal */
			step1 = kernel->urnd();
			step2 = kernel->urnd();
			step3 = sqrt(-2.0 * log(step1)) * cos(2.0 * 3.1415926 * step2);
			ans = exp(step3 * sqrt(v) - v / 2.0) * (true_val * a);
			break;
		default:
			fatal(1,"No such error case defined - how did it get here for %s?",name);
			break;
	}
    
	return ans;
}
