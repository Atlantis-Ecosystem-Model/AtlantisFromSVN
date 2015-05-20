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

/***************************************************** Initialisation routines ******************************************************/

void TruckCo::zero()
{
	/* Zero arrays and parameters here */
    
	// parameters
	dirty_cache_layer = 0;
    
	num_Routes = 0;
	num_RoadKill_sp = 0;
	max_num_mechanics = 0;
    
	Reset_Econ = 0;
	Land = 0;
    
	tot_trucks = 0.0;
	tot_repair = 0.0;
	tot_prod = 0.0;
	tot_costs = 0.0;
	tot_jobs = 0.0;
	tot_wages = 0.0;
	last_prod = 0.0;
	last_costs = 0.0;
	last_jobs = 0.0;
	last_wages = 0.0;
	repair_period = 0.0;
	cargo_per_truck = 0.0;
	cargo_value_per_kg = 0.0;
	road_width = 0.0;
	crew_per_truck = 0.0;
	costs_per_truck = 0.0;
	wage_rate = 0.0;
	road_clearing_period = 0.0;
	probab_crash = 0.0;
	valueadd_coefft = 0.0;
	tot_valueadd = 0.0;
    
	econ_id = -1;
	region_id = 0;
	prod_layer = 0;
	wages_layer = 0;
	sector_id = 0;
    
	use_global = 0;
    
	// data structures
	RoadKill = 0;
	Routes = 0;
    
	// Node names
	StockNames = 0;
	RouteNames = 0;
    
	Outfile = NULL;
    
	last_dayt = -1.0; // So can accumulate a year of information before calling in economic update
	landid = 0;
	return;
}

/* Begin initialisation by identifying the class */
TruckCo::TruckCo(char *txn, double st, double et, char *prj,
                 double xmin, double ymin, double xmax, double ymax) : PrjAgent( txn, txn, st, et, 0, prj )
{
	zero();
	class_id = CLASS_TRUCKCO;
	classname = GetCName(class_id);
	default_dt = Times::WEEK;
    
	llcorner.x = xmin;
	llcorner.y = ymin;
	urcorner.x = xmax;
	urcorner.y = ymax;
	mid_point.x =(xmin + xmax) / 2.0;
	mid_point.y =(ymin + ymax) / 2.0;
    
}

TruckCo::~TruckCo()
{
	//int i = 0;
	int i, j;
    
#if defined(This_should_never_be_freed_if_initialised_by_parameter)
	if (filename)
		Free(filename);
#endif
	if (Outfile)
		fclose(Outfile);
    
    
	for(i=0; i<num_land; i++){
		if(Land[i].on_route) Free(Land[i].on_route);
	}
	if(Land) Free(Land);
    
	if (StockNames)	Free(StockNames);
	if (RouteNames) Free(RouteNames);
	// data structures
	if(RoadKill){
		for(i=0; i<num_RoadKill_sp; i++){
			if(RoadKill[i].on_route) Free(RoadKill[i].on_route);
			if(RoadKill[i].area) Free(RoadKill[i].area);
			if(RoadKill[i].radius) Free(RoadKill[i].radius);
            
			for(j=0; j<RoadKill[i].num_herds; j++){
				if(RoadKill[i].on_route[j]) Free(RoadKill[i].on_route[j]);
			}
		}
		Free(RoadKill);
	}
	if(Routes){
		for(i=0; i<num_Routes; i++){
			if(Routes[i].probab_collision) Free(Routes[i].probab_collision);
			if(Routes[i].in_shop) Free(Routes[i].in_shop);
		}
        
		Free(Routes);
	}
	if(landid) Free(landid);
}

int TruckCo::PostInit(int pass, double start_time, double end_time)
{
	//int ncount = 0;
	int i = 0, k = 0;
    
	printf("loading %s\n", name);
    
	if (!Agent::PostInit(pass, start_time, end_time))
		return 0;
    
	/** Initialise parameters **/
	repair_period = PGetN(PARAM_REQ, taxon, classname, "TruckRepairPeriod", NULL);
	max_num_mechanics = 2.0 * ceil(repair_period / default_dt);
	service_rate = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "PropFleetServicePerMonth", NULL);
    
	cargo_per_truck = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "CargoKGPerTruck", NULL);
	cargo_value_per_kg = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "CargoValuePerKG", NULL);
	road_width = PGetN(PARAM_REQ, taxon, classname, "RoadWidth", NULL);
	crew_per_truck = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "CrewPerTruck", NULL);
	costs_per_truck = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "CostPerTruck", NULL);
	wage_rate = PGetN(PARAM_REQ, taxon, classname, "BaseWageRate", NULL);
    
	use_global = (int(PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "UseGlobalEcon", NULL)));
    
	valueadd_coefft = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "ValueAddCoefficient", NULL);;
    
	road_clearing_period = PGetN(PARAM_REQ, taxon, classname, "RoadClearancePeriod", NULL);
	probab_crash = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "CrashProbability", NULL);
    
	if (StockNames)
		Free(StockNames);
	StockNames = PGetNodes(taxon, classname, "RoadKillSpecies", NULL);
	if (!StockNames)
		fatal(1, "no roadkill classes to evaluate for %s", name);
	for (num_RoadKill_sp = 0; StockNames[num_RoadKill_sp]; num_RoadKill_sp++);
    
	if (RouteNames)
		Free(RouteNames);
	RouteNames = PGetNodes(taxon, classname, "Routes", NULL);
	if (!RouteNames)
		fatal(1, "no routes to evaluate for %s", name);
	for (num_Routes = 0; RouteNames[num_Routes]; num_Routes++);
    
	if(Routes) Free(Routes);
	Routes = (RouteInfo *)Calloc(num_Routes,sizeof(RouteInfo));
	if(!Routes) abort();
    
	double radius_min = 0.0;
	double radius_max = 0.0;
	for(i=0; i<num_Routes; i++){
		Routes[i].crew = 0.0;
		Routes[i].costs = 0.0;
		Routes[i].cargo_value = 0.0;
		Routes[i].cargo_delivered = 0.0;
		Routes[i].cargo_demand = 0.0;
		Routes[i].tot_in_repair = 0.0;
		Routes[i].num_trucks = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Routes", RouteNames[i], "NumTruck", NULL);
		Routes[i].startloc.x = PGetN(PARAM_REQ|PARAM_NOU|PARAM_NOR, taxon, classname, "Routes", RouteNames[i], "minbound_x", NULL);
		Routes[i].startloc.y = PGetN(PARAM_REQ|PARAM_NOU|PARAM_NOR, taxon, classname, "Routes", RouteNames[i], "minbound_y", NULL);
		Routes[i].endloc.x = PGetN(PARAM_REQ|PARAM_NOU|PARAM_NOR, taxon, classname, "Routes", RouteNames[i], "maxbound_x", NULL);
		Routes[i].endloc.y = PGetN(PARAM_REQ|PARAM_NOU|PARAM_NOR, taxon, classname, "Routes", RouteNames[i], "maxbound_y", NULL);
        
		if(Routes[i].probab_collision) Free(Routes[i].probab_collision);
		Routes[i].probab_collision = (double *)Calloc(num_RoadKill_sp,sizeof(double));
		if(!Routes[i].probab_collision) abort();
        
		for(k=0; k<num_RoadKill_sp; k++){
			Routes[i].probab_collision[k] = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Routes", RouteNames[i], "RoadKillProbability", StockNames[k], NULL);
		}
		Routes[i].num_mechanics = 0;
		if(Routes[i].in_shop) Free(Routes[i].in_shop);
		Routes[i].in_shop = (MechanicShop *)Calloc(max_num_mechanics,sizeof(MechanicShop));
		if(!Routes[i].in_shop) abort();
        
		Routes[i].in_shop[k].time = start_time + repair_period;
		Routes[i].in_shop[k].num_in_repair = PGetN(PARAM_REQ|PARAM_NOU, taxon, classname, "Routes", RouteNames[i], "NumInShop", NULL);
		for(k=1; k<max_num_mechanics; k++){
			Routes[i].in_shop[k].time = 0.0;
			Routes[i].in_shop[k].num_in_repair = 0.0;
		}
        
		Routes[i].road_open = 0;
		Routes[i].mid_point.x = (Routes[i].startloc.x + Routes[i].endloc.x) / 2.0;
		Routes[i].mid_point.y = (Routes[i].startloc.y + Routes[i].endloc.y) / 2.0;
        
		radius_min = sqrt((Routes[i].mid_point.x - Routes[i].startloc.x)*(Routes[i].mid_point.x - Routes[i].startloc.x)
                          + (Routes[i].mid_point.y - Routes[i].startloc.y)*(Routes[i].mid_point.y - Routes[i].startloc.y));
		radius_max = sqrt((Routes[i].mid_point.x - Routes[i].endloc.x)*(Routes[i].mid_point.x - Routes[i].endloc.y)
                          + (Routes[i].mid_point.y - Routes[i].endloc.x)*(Routes[i].mid_point.y - Routes[i].endloc.y));
		Routes[i].radius = (radius_min>radius_max)?radius_min:radius_max;
        
	}
    
	/* Get interdependencies - now done in first time step */
	dirty_cache_layer = 1;
	//init_RoadKill();
    
	/* Create output file */
	filename = PGetS(PARAM_REQ, taxon, classname, "output_filename", NULL);
	Outfile = OutputStatus(Outfile, filename, start_time);
    
	ReInsertTick(1); // insert first tick into queue
    
	return 1;
}

/* Initialise roadkill layers */
void TruckCo::init_RoadKill()
{
	int i = 0, j = 0, k = 0;
	int x_in = 0;
	int y_in = 0;
	int layid = -1;
	R3 rkloc;
	R3 mloc;
    
	// Intialise the RoadKill
	if(RoadKill) Free(RoadKill);
	RoadKill = (RoadkillInfo *)Calloc(num_RoadKill_sp,sizeof(RoadkillInfo));
	if(!RoadKill) abort();
    
	for(i=0; i<num_RoadKill_sp; i++){
		RoadKill[i].ids = FindAgentsByTaxon(CLASS_LIVESTOCK, StockNames[i], &RoadKill[i].num_herds);
		if(RoadKill[i].on_route) Free(RoadKill[i].on_route);
		RoadKill[i].on_route = (int **)Calloc(RoadKill[i].num_herds,sizeof(int *));
		if(!RoadKill[i].on_route) abort();
        
		if(RoadKill[i].area) Free(RoadKill[i].area);
		RoadKill[i].area = (double *)Calloc(RoadKill[i].num_herds,sizeof(double));
		if(!RoadKill[i].area) abort();
        
		if(RoadKill[i].radius) Free(RoadKill[i].radius);
		RoadKill[i].radius = (double *)Calloc(RoadKill[i].num_herds,sizeof(double));
		if(!RoadKill[i].radius) abort();
        
		for(j=0; j<RoadKill[i].num_herds; j++){
			if(RoadKill[i].on_route[j]) Free(RoadKill[i].on_route[j]);
			RoadKill[i].on_route[j] = (int *)Calloc(num_Routes,sizeof(int));
			if(!RoadKill[i].on_route[j]) abort();
            
			if (!load_layer(StockNames[i], RoadKill[i].ids[j], &layid)) {
				VERBOSE("init_env", "Unable to find roadkill agent");
				fatal(1, "TruckCo %s missing roadkill agent", name);
			} else
				RoadKill[i].layerid = layid;
            
			// Get their location to see whether on the route or not
			RoadKill[i].area[j] = Livestock::GetArea(KID(RoadKill[i].ids[j]));
			RoadKill[i].radius[j] = Livestock::GetRadius(KID(RoadKill[i].ids[j]));
			rkloc = Livestock::GetLocation(KID(RoadKill[i].ids[j]));
			for(k=0; k<num_Routes; k++){
				x_in = 0;
				if((rkloc.x >= Routes[k].startloc.x) && (rkloc.x <= Routes[k].endloc.x)){
					x_in = 1;
				}
				y_in = 0;
				if((rkloc.y >= Routes[k].startloc.y) && (rkloc.y <= Routes[k].endloc.y)){
					y_in = 1;
				}
				if(x_in && y_in)
					RoadKill[i].on_route[j][k] = 1;
			}
		}
	}
    
	// Also initialise the land along the edge of the routes
	landid = FindAgentsByClass(CLASS_PASTURE, &num_land);
    
	if(Land) Free(Land);
	Land = (StationInfo *)Calloc(num_land, sizeof(StationInfo));
	if(!Land) abort();
    
	for(i=0; i<num_land; i++){
		Land[i].ids = landid[i];
		Land[i].on_fire = 0;
        
		rkloc = Pasture::GetMinLocation(KID(Land[i].ids));
		mloc = Pasture::GetMaxLocation(KID(Land[i].ids));
        
		if(Land[i].on_route) Free(Land[i].on_route);
		Land[i].on_route = (int *)Calloc(num_Routes, sizeof(int));
		if(!Land[i].on_route) abort();
        
		for(k=0; k<num_Routes; k++){
			x_in = 0;
			y_in = 0;
			// Check if starting point of land in the route
			if((rkloc.x >= Routes[k].startloc.x) && (rkloc.x <= Routes[k].endloc.x)){
				x_in = 1;
			}
			if((rkloc.y >= Routes[k].startloc.y) && (rkloc.y <= Routes[k].endloc.y)){
				y_in = 1;
			}
			// Check if ending point of land in the route
			if((mloc.x >= Routes[k].startloc.x) && (mloc.x <= Routes[k].endloc.x)){
				x_in = 1;
			}
			if((mloc.y >= Routes[k].startloc.y) && (mloc.y <= Routes[k].endloc.y)){
				y_in = 1;
			}
			if(x_in && y_in)
				Land[i].on_route[k] = 1;
            
		}
	}
	return;
    
}

int TruckCo::load_layer(char *var, int xid, int *layer)
{
	char *lstr = PGetS(PARAM_NOR | PARAM_OPT, taxon, classname, var, "layer", NULL);
	if (lstr) {
		*layer = Livestock::GetLayerNum(KID(xid), lstr);
		if (*layer < 0)
			fatal(1, "%s cannot find layer %s in agents of taxon %s", name, lstr, var);
		return 1;
	} else {
		double l = PGetN(PARAM_NOR | PARAM_REQ | PARAM_NOU, taxon, classname, var, "layer", NULL);
		if (l < 0 || l >= Livestock::GetNumLayers(KID(xid))) {
			fatal(1, "%s invalid layer in agent of taxon %s", name, var);
		}
		*layer = (int) l;
		return 1;
	}
	abort();
	return 0;
}

void TruckCo::init_Econ()
{
	char *ename = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, "Economy", "agent", NULL);
	// If don't have an agentid find one and pass it back
	econ_id = SearchAgent::FindAgentByName(CLASS_ECONOMY, ename);
	if (econ_id < 0) using_econ_agent = 0;
	else using_econ_agent = 1;
    
	if(using_econ_agent){
		prod_layer = get_econ_layer("production", econ_id, use_global);
		wages_layer = get_econ_layer("wages", econ_id, use_global);
        
		sector_id = get_econ_sectorlayer(econ_id);
        
		char *rname = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, "Economy", "region", NULL);
		region_id = get_region_id(rname, econ_id);
	}
    
	printf("%s has prod_layer: %d, wages_layer: %d, region_id: %d, sector_id: %d\n", name, prod_layer, wages_layer, region_id, sector_id);
    
	return;
}

int TruckCo::get_econ_layer(char *var, int xid, int isglobal)
{
	int ilayer;
    
	char *ename = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, "Economy", "agent", NULL);
	char *lstr = PGetS(PARAM_NOR|PARAM_OPT, taxon, classname, "Economy", var, NULL);
    
	printf("%s trying to find %s layer for econ\n", name, lstr);
    
	if (lstr) {
		if(isglobal){
			ilayer = Economy::GetLayerNum(KID(xid), lstr);
		} else {
			ilayer = Economy::GetDetailNum(KID(xid), lstr);
		}
		if (ilayer < 0) fatal(1, "%s cannot find layer %s in agent %s", name, lstr, ename);
		return ilayer;
	}
	else {
		double l = -1;
		if(isglobal){
			l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, "Economy", var, NULL);
			if ( (l < 0) || (l >= Economy::GetNumLayers( KID( xid )) )){
				fatal( 1, "%s invalid layer in agent %s", var, ename );
			}
		} else {
			l = PGetN(PARAM_NOR|PARAM_REQ|PARAM_NOU, taxon, classname, "Economy", var, NULL);
			if ( (l < 0) || (l >= Economy::GetNumDetailLayers( KID( xid )) )){
				fatal( 1, "%s invalid layer in agent %s", var, ename );
			}
            
		}
		ilayer = (int)l;
		return ilayer;
	}
	abort();
}


int TruckCo::get_region_id(char *var, int xid)
{
	int ilayer = -1;
    
	if (var) {
		ilayer = Economy::GetDetailLayerNum(KID(xid), var);
		if (ilayer < 0) fatal(1, "%s cannot find region %s in economy agent", name, var);
		return ilayer;
	}
	abort();
    
	return ilayer;
}

int TruckCo::get_econ_sectorlayer(int xid)
{
	int ilayer = -1;
    
	ilayer = Economy::GetSectorNum(KID(xid), "Transport");
	if (ilayer < 0) fatal(1, "%s cannot find transport sector in economy agent", name);
    
	return ilayer;
    
}

/***************************************************** Attribute and query routines *****************************************************/
int TruckCo::Isa(int mask)
{
	if ((mask & CLASS_MASK) == CLASS_TRUCKCO) return 1;
	else if (Influence::Isa(mask)) return 1;
	else return PrjAgent::Isa(mask);
}

int TruckCo::Compatibility()
{
	return PrjAgent::Compatibility() & (ATTR);
}

#warning how do I add stuff to pack data structures using either gift or old SetState setup?

void *TruckCo::GetState( int *sz )
{
	assert(sz);
	void *v[2];
	int l[2];
    
	v[0] = PrjAgent::GetState(&l[0]);
	v[1] = 0, l[1] = 0;
    
	void *d = pack_mem(v, l, 2, sz);
	if (v[0]) Free(v[0]);
	if (v[1]) Free(v[1]);
	return d;
    
    
}

void TruckCo::SetState( void *d, int sz )
{
	void **v;
	int *l;
    
	int n = unpack_mem(d, sz, &v, &l);
	if (n != 2) abort();
	PrjAgent::SetState(v[0], l[0]);
    
	Free(v);
	Free(l);
}

void *TruckCo::Get(int attribute, void *args, int args_size, void *data, int *size)
{
    
	R3 r3;
	//R3 *rp;
	double d;
    
	if (Influence::Isa(attribute))
		return Influence::Get(attribute, args, args_size, data, size);
    
	if (PrjAgent::Isa(attribute))
		return PrjAgent::Get(attribute, args, args_size, data, size);
    
	switch(attribute) {
		case ATTR_TRUCKCO_PRODUCTION:
		case ATTR_TRUCKCO_EMPLOYMENT:
		case ATTR_TRUCKCO_COSTS:
		case ATTR_TRUCKCO_WAGES:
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

int TruckCo::Set( int attribute, void *data, int size )
{
	if (PrjAgent::Isa(attribute))
		return PrjAgent::Set(attribute, data, size);
	else
		fatal(1,"Need to code in setting of farmer attributes");
}

void TruckCo::Reset()
{
	PrjAgent::Reset();
	Influence::Reset();
    
#warning what else needs to get set here?
}

int TruckCo::ReInit( int attach )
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

int TruckCo::setInfluence(double time, double duration, Polygon *parea, double intensity, char *category, int culprit)
{
	int i = 0;
	int hit_something = 0;
	int ncount = 0;
	double check_value = 0.0;
	double definite_strike = 0.0;
	double num_on_road = 0.0;
    
	// Get size of impact
	int cid = Influence::GetCategoryID(category);
	if (cid < 0) {
		return 1;  // category is legitimately ignored
	}
    
	// Damage infrastructure - buildings and fences
	for(i=0; i<num_Routes; i++){
        /* Find if rge catastrophe hits the route */
		Polygon *p = new Polygon(Routes[i].mid_point, Routes[i].radius, 25);
		PolygonList *rc = p->Intersect2D(parea);
		if (!rc) {
			// not in area of interest
			delete p;
			continue;
		}
        
        /* Any caught in the chaos */
		hit_something = 0;
		check_value = kernel->urnd();
		num_on_road = (Routes[i].num_trucks - Routes[i].tot_in_repair) / Routes[i].num_trucks;
		if(check_value < (intensity * probab_crash * num_on_road))
			definite_strike += ceil(intensity * probab_crash * num_on_road);
		if(definite_strike > 0.0){
			// Hit something
			hit_something = 1;
			ncount = Routes[i].num_mechanics;
			Routes[i].in_shop[ncount].num_in_repair += definite_strike;
			Routes[i].in_shop[ncount].time = (subjective_time + repair_period);
			Routes[i].tot_in_repair += definite_strike;
			tot_repair += definite_strike;
		}
		if(hit_something && (Routes[i].num_mechanics < (max_num_mechanics-1))) Routes[i].num_mechanics++;
        
		Routes[i].road_open = subjective_time + (intensity * road_clearing_period);
        
		// Clean up
		delete rc;
		delete p;
	}
    
	return 1;
}

/*---------------------------- Get Layer information --------------------------------------*/

int TruckCo::GetNumLayers(KID2 (xid))
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(TruckCo,xid)getNumLayers();
#else
	abort();
#endif
}

int TruckCo::getNumLayers(){ return 5; }

double TruckCo::getValue(double t, R3 loc, int layer)
{
	switch (layer) {
		case ATTR_TRUCKCO_PRODUCTION:
			return tot_prod;
		case ATTR_TRUCKCO_EMPLOYMENT:
			return tot_jobs;
		case ATTR_TRUCKCO_COSTS:
			return tot_costs;
		case ATTR_TRUCKCO_WAGES:
			return tot_wages;
		case ATTR_TRUCKCO_VALUEADD:
			return tot_valueadd;
		default:
			abort();
	}
}

double TruckCo::GetValue(KID2(xid), double t, R3 location, int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(TruckCo,xid) getValue(t, location, layer);
#else
	abort();
#endif
}

int TruckCo::setValue(double t, R3 loc, int layer, double d)
{
	//int ans = (int)(d);
    
	switch (layer) {
		case ATTR_TRUCKCO_PRODUCTION:
		case ATTR_TRUCKCO_EMPLOYMENT:
		case ATTR_TRUCKCO_COSTS:
		case ATTR_TRUCKCO_WAGES:
		case ATTR_TRUCKCO_VALUEADD:
			// As directly call economy and do stuff with the info at that point don't allow for simple updating here
			fatal(1,"For now it is probably not appropriate to set aggregate values in TruckCo, recode if needed");
			break;
		default:
			abort();
			break;
	}
    
	return 0;
}

int TruckCo::SetValue( KID2( xid ), double t, R3 loc,
                      int layer, double value )
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(TruckCo,xid) setValue( t, loc, layer, value );
#else
	abort();
#endif
}

char *TruckCo::getLayerName (int layer) {
    assert( layer >= 0 );
    assert( layer < getNumLayers());
	switch(layer) {
        case ATTR_TRUCKCO_PRODUCTION: return Strdup("production");
        case ATTR_TRUCKCO_EMPLOYMENT: return Strdup("employment");
        case ATTR_TRUCKCO_COSTS: return Strdup("costs");
        case ATTR_TRUCKCO_WAGES: return Strdup("wages");
        case ATTR_TRUCKCO_VALUEADD: return Strdup("valueadded");
	}
	return 0;
}

char *TruckCo::GetLayerName(KID2(xid), int layer)
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(TruckCo,xid)getLayerName(layer);
#else
	abort();
#endif
}

int TruckCo::getLayerNum(char *layername) {
	if (!strcmp(layername, "production")) return ATTR_TRUCKCO_PRODUCTION;
	else if (!strcmp(layername, "employment")) return ATTR_TRUCKCO_EMPLOYMENT;
	else if (!strcmp(layername, "costs")) return ATTR_TRUCKCO_COSTS;
	else if (!strcmp(layername, "wages")) return ATTR_TRUCKCO_WAGES;
	else if (!strcmp(layername, "valueadded")) return ATTR_TRUCKCO_VALUEADD;
	else return -1;
	abort();
}

int TruckCo::GetLayerNum(KID2(xid), char *layername)
{
	assert(layername);
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(TruckCo,xid)getLayerNum(layername);
#else
	abort();
#endif
}

/*------------------------ Indicative location -------------------------------------*/

R3 TruckCo::GetLocation( KID2( xid ) )
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(TruckCo,xid)getLocation();
#else
	abort();
#endif
}

R3 TruckCo::getLocation()
{
	return mid_point;
}

int TruckCo::ResetEconCounters(KID2( xid ))
{
#ifdef PRODUCTION_KERNEL
	return PKDACCESS(TruckCo,xid)resetEconCounters();
#else
	abort();
#endif
}

int TruckCo::resetEconCounters()
{
	Reset_Econ = 1;
	// So economic counters reset
	return 1;
}

/***************************************************** Actual guts of the agent behaviour and dynamics *****************************************************/
double TruckCo::Behaviour(double t, double dt)
{
	double num_on_road = 0.0;
	double deficit = 0.0;
	double buy_trucks = 0.0;
	double livestock_area = 0.0;
	double livestock_radius = 0.0;
	double livestock_num = 0.0;
	double num_service = 0.0;
	double area_road = 0.0;
	double probab_strike;
	double definite_strike;
	double extra_strike;
	double check_value = 0.0;
	double num_offroad = 0.0;
	int hit_something;
	int i = 0, j = 0, k = 0;
	int ncount = 0;
    
	//printf("Starting %s\n", name);
    
	// Load any interagent dependencies
	if(dirty_cache_layer){
		init_RoadKill();
		init_Econ();
		dirty_cache_layer = 0;
	}
    
	Check_Season(t);
	Check_For_Fires(t);
    
	tot_trucks = 0.0;
	tot_repair = 0.0;
	for(i=0; i<num_Routes; i++){
        /* Trucks in mechanics shops */
		// First find those in the shop and get them out
		for(j=0; j<Routes[i].num_mechanics; j++){
			if(t > Routes[i].in_shop[j].time){
				Routes[i].in_shop[j].num_in_repair = 0.0;
			}
		}
		// Now consolidate the mechanic's books
		Routes[i].tot_in_repair = 0.0;
		for(j=0; j<Routes[i].num_mechanics; j++){
			// Check if any in the mechanics shop
			if(Routes[i].in_shop[j].num_in_repair < 1.0){
				for(k=j+1; k<Routes[i].num_mechanics; k++){
					Routes[i].in_shop[k-1].time = Routes[i].in_shop[k].time;
					Routes[i].in_shop[k-1].num_in_repair = Routes[i].in_shop[k].num_in_repair;
				}
				// Zero out last entry
				k = Routes[i].num_mechanics - 1;
				Routes[i].in_shop[k].time = 0.0;
				Routes[i].in_shop[k].num_in_repair = 0.0;
				j--;  // So check the one just moved into slot j
				Routes[i].num_mechanics--; // as shortened the list
			} else {
                // If not add it to the list of those in repair
				Routes[i].tot_in_repair += Routes[i].in_shop[j].num_in_repair;
			}
		}
        
        /* Trucks move around */
		if(Routes[i].road_open >= t)
			num_on_road = Routes[i].num_trucks - Routes[i].tot_in_repair;
		else
			num_on_road = 0.0;
        
        /* Amount of cargo delivered */
		Routes[i].cargo_delivered = num_on_road * cargo_per_truck;
		Routes[i].cargo_value = Routes[i].cargo_delivered * cargo_value_per_kg;
		Routes[i].crew = num_on_road * crew_per_truck;
		Routes[i].costs = num_on_road * costs_per_truck * dt / Times::DAY;
		tot_costs += Routes[i].costs;
		tot_wages += Routes[i].crew * wage_rate * dt / Times::DAY;
		tot_jobs += Routes[i].crew;
        
        /* Normal maintenance */
		num_service = service_rate * num_on_road;
		if(num_service > 0.0){
			ncount = Routes[i].num_mechanics;
			Routes[i].in_shop[ncount].num_in_repair += num_service;
			Routes[i].in_shop[ncount].time = (t + repair_period);
		}
        
        /* Road kill */
		hit_something = 0;
		if(num_on_road > 0){
			for(j=0; j<num_RoadKill_sp; j++){
				for(k=0; k<RoadKill[j].num_herds; k++){
					if(!RoadKill[j].on_route[k][i]) {
						// They're miles away and safe
					} else {
						// Not so safe
						livestock_area = RoadKill[j].area[k];
						livestock_radius = RoadKill[j].radius[k];
						area_road = 2*livestock_radius * road_width;
						livestock_num = Livestock::GetNum(KID(RoadKill[j].ids[k]));
						probab_strike = Routes[i].probab_collision[j] * livestock_num * area_road / livestock_area;
						definite_strike = floor(probab_strike);
						extra_strike = probab_strike - definite_strike;
						check_value = kernel->urnd();
						if(check_value < extra_strike)
							definite_strike += 1.0;
						livestock_num -= definite_strike;
						Livestock::SetNum(KID(RoadKill[j].ids[k]), livestock_num);
                        
						if(definite_strike > 0.0){
							// Hit something
							hit_something = 1;
							ncount = Routes[i].num_mechanics;
							Routes[i].in_shop[ncount].num_in_repair += definite_strike;
							Routes[i].in_shop[ncount].time = (t + repair_period);
							num_offroad += definite_strike;
						}
					}
				}
			}
            
            /* Check for fires */
			for(j=0; j<num_land; j++){
				if(Land[j].on_fire && Land[j].on_route[i]){
					Routes[i].road_open = subjective_time + road_clearing_period;
                    
					check_value = kernel->urnd();
					if(check_value < (probab_crash * (num_on_road - num_offroad)))
						definite_strike += ceil(probab_crash * (num_on_road - num_offroad));
					if(definite_strike > 0.0){
						// Hit something
						hit_something = 1;
						ncount = Routes[i].num_mechanics;
						Routes[i].in_shop[ncount].num_in_repair += definite_strike;
						Routes[i].in_shop[ncount].time = (subjective_time + repair_period);
						Routes[i].tot_in_repair += definite_strike;
						tot_repair += definite_strike;
						num_offroad += definite_strike;
					}
                    
				}
			}
            
			if(((num_service > 0.0) || hit_something) && (Routes[i].num_mechanics < (max_num_mechanics-1))) Routes[i].num_mechanics++;
            
            /* Buy new trucks */
			deficit = Routes[i].cargo_demand - Routes[i].cargo_delivered;
			buy_trucks = floor(deficit / cargo_per_truck) - Routes[i].tot_in_repair;
			if(buy_trucks < 0.0)
				buy_trucks = 0.0;
			Routes[i].num_trucks += buy_trucks;
		}
		tot_trucks += Routes[i].num_trucks;
        
        /* Update count of number in the mechanics shops */
		// First find those in the shop
		for(j=0; j<Routes[i].num_mechanics; j++){
			tot_repair += Routes[i].in_shop[j].num_in_repair;
		}
	}
    
	//printf("Ending %s\n", name);
    
	return dt;
    
}

void TruckCo::Check_Season(double t)
{
	double wages_growth = 0.0;
	double demand_growth = 0.0;
	double dayt = (double) (Times::DayOfYear(t));
	int NewYear = 0;
    
	if(dayt < last_dayt)
		NewYear = 1;
	last_dayt = dayt;
    
	if(NewYear) {
		Outfile = OutputStatus(Outfile, filename, t);
        
		last_prod = tot_prod;
		last_jobs = tot_jobs;
		last_wages = tot_wages;
        
		// Get current state from broader economy if appropriate
		if(using_econ_agent){
			if(use_global){
				tot_prod = Economy::GetTotValue(KID(econ_id),t,mid_point,prod_layer,sector_id);
				tot_wages = Economy::GetTotValue(KID(econ_id),t,mid_point,wages_layer,sector_id);
			} else {
				tot_prod = Economy::GetDetailValue(KID(econ_id),t,mid_point,prod_layer,region_id,sector_id);
				tot_wages = Economy::GetDetailValue(KID(econ_id),t,mid_point,wages_layer,region_id,sector_id);
			}
		}
		tot_prod *= valueadd_coefft;
        
		// Spread extra bodies and wages over all routes for
		// now, may want more spatialisation in future
		wages_growth = tot_wages / last_wages;
		demand_growth = tot_jobs / last_jobs;
        
		wage_rate *= wages_growth;
		for(int i = 0; i<num_Routes; i++){
			Routes[i].cargo_demand *= demand_growth; // Changes in demand from broader economy
		}
	}
    
	// Reinit for next round
	if(Reset_Econ){
		tot_jobs = 0.0;
		tot_wages = 0.0;
		tot_costs = 0.0;
		Reset_Econ = 0;
	}
    
	return;
}

void TruckCo::Check_For_Fires(double t)
{
	for(int i=0; i<num_land; i++){
		Land[i].on_fire = Pasture::GetFire(KID(Land[i].ids));
	}
	return;
}
/****************************************************** Output  status ********************************************************************************/
FILE *TruckCo::OutputStatus(FILE *fp, char *name, double t)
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
		fprintf(fp, "Time Date tot_prod tot_jobs tot_wages tot_costs tot_trucks tot_repair\n");
		fprintf(fp, "T C F F F F F F\n");
	}
    
	fprintf(fp, "\%lld ", Times::Time2LL(t)); // Time
	char *tstr = Times::Time2StrF(t);
	fprintf(fp, "%s ", tstr); // Date
	fprintf(fp,"%f %f %f %f %f %f\n", tot_prod, tot_jobs, tot_wages, tot_costs, tot_trucks, tot_repair);
    
	Free(tstr);
	Free(fname);
    
	return fp;
    
}

/***************************************************** Helper routines ****************************************************************************************/

// Put in any routines like Monod functions etc that are needed by the main routines
