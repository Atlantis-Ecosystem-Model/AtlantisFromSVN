/************************************************************************//**
 *	\file
 *	\brief This file contains function associated with loading the industry information.
 *	\brief \ingroup atUtil
 *
 * Revisions:
 3-12-2015 Beth Fulton
 Created the industry input file.

 */
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>
#include <atIndustryLib.h>
#include <convertXML.h>

/**
 * /brief This function reads in the industry definition input file.
 *
 *	The data from the industry definition file is read into the Industry array.
 *	This is an array of bm->K_max_num_occupations length of IndustryStruct structures. *
 *
 */
int Util_Read_Industries_XML(MSEBoxModel *bm, char *fileName, FILE *llogfp) {
	xmlDocPtr inputDoc;
	xmlXPathObjectPtr industryList;
	int njobs, numIndustries;
	xmlNodePtr industryNode;
	char convertedXMLFileName[STRLEN];
    int nhitclass, dummyID;

	if(strlen(fileName) == 0){
		fprintf( stderr, "\n\nERROR. Util_Read_Industries_XML: Trying to read in the industry definition file, but no file was provided.\n\n See the -u option below.\n\n");
			Util_Usage();
			exit(-1);
	}

	if (strstr(fileName, ".csv") != NULL) {

		/* Convert the file to XML. */
		/* Build the converted filename */
		sprintf(convertedXMLFileName, "%s", fileName);
		*(strstr(convertedXMLFileName, ".csv")) = '\0';
		strcat(convertedXMLFileName, ".xml");

		/* Convert the input file to XML - the XML file will be stored in the destination folder if present.*/
		Convert_Industries_To_XML(bm, fileName, convertedXMLFileName);
		inputDoc = xmlReadFileDestFolder(bm->destFolder, convertedXMLFileName, NULL, 0);

	} else {
		sprintf(convertedXMLFileName, "%s", fileName);
		inputDoc = xmlReadFileDestFolder("", convertedXMLFileName, NULL, 0);


	}

	if (!inputDoc) {
		fprintf(stderr, "\n\nERROR. Util_Read_Industries_XML: Failed to open industry input file %s\nThis may be because the file does not exist or it may not be valid XML.\n", fileName);
		exit(-1);

	}

	/* Read in each of the functional groups */
	industryList = Util_XML_Get_Node_List(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "Industry");

	if (industryList && industryList->nodesetval->nodeNr > 0) {

		/* Check the number of groups match the values in the run input file */
		numIndustries = industryList->nodesetval->nodeNr;
		if (numIndustries != bm->K_max_num_occupations) {
			quit("Util_Read_Industries_XML: Number of industries specified (%d) in your industry defintion file %s does not match the K_max_num_occupations value in your run file\n", numIndustries, fileName, bm->K_max_num_occupations);
		}

		IndustryArray = (IndustryStruct *) malloc(sizeof(IndustryStruct) * (size_t)(bm->K_max_num_occupations + 1));
        
		/* Now read in the groups. */
        bm->K_max_num_hitclass = 0;
		for (njobs = 0; njobs < numIndustries; njobs++) {

			industryNode = industryList->nodesetval->nodeTab[njobs];

			Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, industryNode, "Code", IndustryArray[njobs].industryCode);
            
			if (verbose > 0)
				printf("Reading in definition of %s\n",  IndustryArray[njobs].industryCode);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "Index", &IndustryArray[njobs].index);
			Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, industryNode, "Name", IndustryArray[njobs].name);
            
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "NumHitClass", &IndustryArray[njobs].K_num_hitclass);
            
            if(!IndustryArray[njobs].K_num_hitclass) {
                nhitclass = 1;
            } else {
                nhitclass = IndustryArray[njobs].K_num_hitclass;
                if(bm->K_max_num_hitclass < IndustryArray[njobs].K_num_hitclass)
                    bm->K_max_num_hitclass = IndustryArray[njobs].K_num_hitclass;
            }
            
            // Initialise the arrays inside the structure
            IndustryArray[njobs].num_operators = Util_Alloc_Init_1D_Int(bm->K_max_active_cities, 0);
            IndustryArray[njobs].indust_type = Util_Alloc_Init_1D_Int(tot_num_job_types, 0);
            IndustryArray[njobs].params = Util_Alloc_Init_1D_Double(tot_industry_prms, 0.0);
            IndustryArray[njobs].orig_params = Util_Alloc_Init_1D_Double(tot_industry_prms, 0.0);
            IndustryArray[njobs].prop_bed_per_region = Util_Alloc_Init_1D_Double(bm->K_max_active_cities, 0.0);
            IndustryArray[njobs].reserve_demand_ratio = Util_Alloc_Init_1D_Double(bm->land_memory_period, 0.0);
            IndustryArray[njobs].production_ratio = Util_Alloc_Init_1D_Double(bm->land_memory_period, 0.0);
            IndustryArray[njobs].transport_emissions = Util_Alloc_Init_1D_Double(bm->K_num_vessel_sizes, 0.0);
            IndustryArray[njobs].hitclass_thresh = Util_Alloc_Init_1D_Double(nhitclass, 0.0);
            IndustryArray[njobs].demand_coefft = Util_Alloc_Init_1D_Double(bm->K_max_num_occupations, 0.0);
            IndustryArray[njobs].consump_coefft = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
            IndustryArray[njobs].dorm_beds = Util_Alloc_Init_1D_Double(bm->K_max_active_cities, 0.0);
            IndustryArray[njobs].rent_beds = Util_Alloc_Init_1D_Double(bm->K_max_active_cities, 0.0);
            
            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isTourism", &dummyID);
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_tourism_id] > -1)
                    quit("You already have a tourism sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_tourism_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_tourism_id] = IndustryArray[njobs].index;
            }
            
            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isFishery", &dummyID);  // Proxy aggregate for all dynamic fisheries
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_fisheries_id] > -1)
                    quit("You already have a fisheries sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_fisheries_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_fisheries_id] = IndustryArray[njobs].index;
            }
            
            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isFarm", &dummyID);
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_agricult_id] > -1)
                    quit("You already have a agricultural sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_agricult_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_agricult_id] = IndustryArray[njobs].index;
            }
            
            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isAquaculture", &dummyID); // Proxy aggregate for all dynamic aquaculture
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_aquacult_id] > -1)
                    quit("You already have an aquaculture sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_aquacult_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_aquacult_id] = IndustryArray[njobs].index;
            }

            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isForestry", &dummyID);
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_forestry_id] > -1)
                    quit("You already have a forestry sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_forestry_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_forestry_id] = IndustryArray[njobs].index;
            }
            
            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isPlantation", &dummyID);
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_plantation_id] > -1)
                    quit("You already have a plantation sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_plantation_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_plantation_id] = IndustryArray[njobs].index;
            }

            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isMine", &dummyID);
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_mining_id] > -1)
                    quit("You already have a mining sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_mining_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_mining_id] = IndustryArray[njobs].index;
            }

            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isOilnGas", &dummyID);
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_oil_id] > -1)
                    quit("You already have a oil and gas sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_oil_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_oil_id] = IndustryArray[njobs].index;
            }
            
            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isEnergy", &dummyID);
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_energy_id] > -1)
                    quit("You already have a renewable energy sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_energy_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_energy_id] = IndustryArray[njobs].index;
            }

            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isHeavyIndustry", &dummyID);
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_heavyindustry_id] > -1)
                    quit("You already have a heavy industry sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_heavyindustry_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_heavyindustry_id] = IndustryArray[njobs].index;
            }

            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isShipping", &dummyID);
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_shipping_id] > -1)
                    quit("You already have a shipping sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_shipping_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_shipping_id] = IndustryArray[njobs].index;
            }

            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isService", &dummyID);
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_services_id] > -1)
                    quit("You already have a services sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_services_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_services_id] = IndustryArray[njobs].index;
            }

            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isGovernment", &dummyID);
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_govt_id] > -1)
                    quit("You already have a government sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_govt_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_govt_id] = IndustryArray[njobs].index;
            }

            dummyID = 0;
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, industryNode, integer_check, "isCommunity", &dummyID);
            if (dummyID) {
                if(TerrestrialPrms.IndustryIds[job_gen_commmunity_id] > -1)
                    quit("You already have a general community sector - index %d, but trying to add another one at index %d\n", TerrestrialPrms.IndustryIds[job_gen_commmunity_id], IndustryArray[njobs].index);
                else
                    TerrestrialPrms.IndustryIds[job_gen_commmunity_id] = IndustryArray[njobs].index;
            }
            
        }
		xmlXPathFreeObject(industryList);
	}else{
		quit("ERROR: Error in the industry XML input file %s\n", fileName);
	}

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();
	return TRUE;
}

/**
 *\brief Free up the IndustryArray memory.
 *
 *	Frees up each of the tracer arrays and then the IndustryArray array.
 */
void Free_Industry_Def_Memory(MSEBoxModel *bm) {
    int njobs;
    
    for (njobs = 0; njobs < bm->K_max_num_occupations; njobs++) {
        i_free1d(IndustryArray[njobs].num_operators);
        i_free1d(IndustryArray[njobs].indust_type);
        free1d(IndustryArray[njobs].params);
        free1d(IndustryArray[njobs].orig_params);
        free1d(IndustryArray[njobs].prop_bed_per_region);
        free1d(IndustryArray[njobs].reserve_demand_ratio);
        free1d(IndustryArray[njobs].production_ratio);
        free1d(IndustryArray[njobs].transport_emissions);
        free1d(IndustryArray[njobs].hitclass_thresh);
        free1d(IndustryArray[njobs].demand_coefft);
        free1d(IndustryArray[njobs].consump_coefft);
        free1d(IndustryArray[njobs].dorm_beds);
        free1d(IndustryArray[njobs].rent_beds);
        
        free(IndustryArray[njobs].operations);

    }
	free(IndustryArray);
}

/**
 * /brief This function reads in the settlements definition input file.
 *
 *	The data from the settlement definition file is read into the Settlements array.
 *	This is an array of bm->K_max_num_occupations length of SettlementStruct structures. *
 *
 */
int Util_Read_Settlements_XML(MSEBoxModel *bm, char *fileName, FILE *llogfp) {
    xmlDocPtr inputDoc;
    xmlXPathObjectPtr cityList;
    int numSettlements, ncity;
    xmlNodePtr cityNode;
    char convertedXMLFileName[STRLEN];
    
    if(strlen(fileName) == 0){
        fprintf( stderr, "\n\nERROR. Util_Read_Settlements_XML: Trying to read in the settlements definition file, but no file was provided.\n\n See the -n option below.\n\n");
        Util_Usage();
        exit(-1);
    }
    
    if (strstr(fileName, ".csv") != NULL) {
        
        /* Convert the file to XML. */
        /* Build the converted filename */
        sprintf(convertedXMLFileName, "%s", fileName);
        *(strstr(convertedXMLFileName, ".csv")) = '\0';
        strcat(convertedXMLFileName, ".xml");
        
        /* Convert the input file to XML - the XML file will be stored in the destination folder if present.*/
        Convert_Settlements_To_XML(bm, fileName, convertedXMLFileName);
        inputDoc = xmlReadFileDestFolder(bm->destFolder, convertedXMLFileName, NULL, 0);
        
    } else {
        sprintf(convertedXMLFileName, "%s", fileName);
        inputDoc = xmlReadFileDestFolder("", convertedXMLFileName, NULL, 0);
        
        
    }
    
    if (!inputDoc) {
        fprintf(stderr, "\n\nERROR. Util_Read_Settlements_XML: Failed to open settlements input file %s\nThis may be because the file does not exist or it may not be valid XML.\n", fileName);
        exit(-1);
        
    }
    
    /* Read in each of the functional groups */
    cityList = Util_XML_Get_Node_List(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "Settlements");
    
    if (cityList && cityList->nodesetval->nodeNr > 0) {
        
        /* Check the number of groups match the values in the run input file */
        numSettlements = cityList->nodesetval->nodeNr;
        if (numSettlements != bm->K_max_active_cities) {
            quit("Util_Read_Settlements_XML: Number of settlements specified (%d) in your settlements defintion file %s does not match the K_max_active_cities value in your run file\n", numSettlements, fileName, bm->K_max_active_cities);
        }
        
        Settlements = (SettlementStruct *) malloc(sizeof(SettlementStruct) * (size_t)(bm->K_max_active_cities + 1));
        
        /* Now read in the groups. */
        for (ncity = 0; ncity < numSettlements; ncity++) {
            
            cityNode = cityList->nodesetval->nodeTab[ncity];
            
            Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, cityNode, "Code", Settlements[ncity].cityCode);
            if (verbose > 0)
                printf("Reading in definition of %s\n",  Settlements[ncity].cityCode);
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, cityNode, integer_check, "Index", &Settlements[ncity].index);
            Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, cityNode, "Name", Settlements[ncity].name);
            
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, cityNode, integer_check, "BoxLocation", &Settlements[ncity].box_id);
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, cityNode, integer_check, "isMineTown", &Settlements[ncity].mining_town);
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, cityNode, integer_check, "isFishingTown", &Settlements[ncity].fishing_village);
            
            // Initialise the arrays inside the structure
            Settlements[ncity].transfer_pop = Util_Alloc_Init_2D_Double(num_ops_id, bm->K_max_num_occupations, 0.0);
            Settlements[ncity].pop_prop = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
            Settlements[ncity].ethnic_pop = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
            Settlements[ncity].pop_segments = Util_Alloc_Init_2D_Double(bm->K_max_num_human_ages, bm->K_max_num_ethnic_groups, 0.0);
            Settlements[ncity].tot_GDP = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
            Settlements[ncity].trade_GDP = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
            Settlements[ncity].service_GDP = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
            Settlements[ncity].ecoserv_GDP = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
            Settlements[ncity].blue_GDP = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
            Settlements[ncity].gdp_per_cap = Util_Alloc_Init_1D_Double(bm->K_max_num_ethnic_groups, 0.0);
            Settlements[ncity].job_adds = Util_Alloc_Init_1D_Int(bm->K_max_num_occupations, 0.0);

        }
        xmlXPathFreeObject(cityList);
    }else{
        quit("ERROR: Error in the settlements XML input file %s\n", fileName);
    }
    
    xmlFreeDoc(inputDoc);
    /* Shutdown libxml */
    xmlCleanupParser();
    return TRUE;
}

/**
 *\brief Free up the Settlements memory.
 *
 *	Frees up each of the tracer arrays and then the Settlements array.
 */
void Free_Settlements_Def_Memory(MSEBoxModel *bm) {
    int ncity;
    
    for (ncity = 0; ncity < bm->K_max_active_cities; ncity++) {
        free2d(Settlements[ncity].transfer_pop);
        free1d(Settlements[ncity].pop_prop);
        free1d(Settlements[ncity].ethnic_pop);
        free2d(Settlements[ncity].pop_segments);
        free1d(Settlements[ncity].tot_GDP);
        free1d(Settlements[ncity].trade_GDP);
        free1d(Settlements[ncity].service_GDP);
        free1d(Settlements[ncity].ecoserv_GDP);
        free1d(Settlements[ncity].blue_GDP);
        free1d(Settlements[ncity].gdp_per_cap);
        
        i_free1d(Settlements[ncity].job_adds);
    
        free(Settlements[ncity].job);
        
        i_free1d(Settlements[ncity].construct);
        free(Settlements[ncity].construct_start);
    }
    
    free(Settlements);
}

/**
 * /brief This function reads in the human group definition input file.
 *
 *	The data from the human ethnic group definition file is read into the HumanPopPrms array.
 *	This is an array of bm->K_max_num_ethnic_groups length of HumanPopStruct structures. *
 *
 */
int Util_Read_EthnicGroup_XML(MSEBoxModel *bm, char *fileName, FILE *llogfp) {
    xmlDocPtr inputDoc;
    xmlXPathObjectPtr ethnicList;
    int ngroups, numEthnicGroups;
    xmlNodePtr groupNode;
    char convertedXMLFileName[STRLEN];
    
    if(strlen(fileName) == 0){
        fprintf( stderr, "\n\nERROR. Util_Read_EthnicGroup_XML: Trying to read in the ethnic groups definition file, but no file was provided.\n\n See the -x option below.\n\n");
        Util_Usage();
        exit(-1);
    }
    
    if (strstr(fileName, ".csv") != NULL) {
        
        /* Convert the file to XML. */
        /* Build the converted filename */
        sprintf(convertedXMLFileName, "%s", fileName);
        *(strstr(convertedXMLFileName, ".csv")) = '\0';
        strcat(convertedXMLFileName, ".xml");
        
        /* Convert the input file to XML - the XML file will be stored in the destination folder if present.*/
        Convert_Settlements_To_XML(bm, fileName, convertedXMLFileName);
        inputDoc = xmlReadFileDestFolder(bm->destFolder, convertedXMLFileName, NULL, 0);
        
    } else {
        sprintf(convertedXMLFileName, "%s", fileName);
        inputDoc = xmlReadFileDestFolder("", convertedXMLFileName, NULL, 0);
        
        
    }
    
    if (!inputDoc) {
        fprintf(stderr, "\n\nERROR. Util_Read_EthnicGroup_XML: Failed to open ethnic groups input file %s\nThis may be because the file does not exist or it may not be valid XML.\n", fileName);
        exit(-1);
        
    }
    
    /* Read in each of the functional groups */
    ethnicList = Util_XML_Get_Node_List(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "Groups");
    
    if (ethnicList && ethnicList->nodesetval->nodeNr > 0) {
        
        /* Check the number of groups match the values in the run input file */
        numEthnicGroups = ethnicList->nodesetval->nodeNr;
        if (numEthnicGroups != bm->K_max_num_ethnic_groups) {
            quit("Util_Read_Settlements_XML: Number of ethnic or human groups specified (%d) in your human groups defintion file %s does not match the K_max_num_ethnic_groups value in your run file\n", numEthnicGroups, fileName, bm->K_max_num_ethnic_groups);
        }
        
        /* Now read in the groups. */
        for (ngroups = 0; ngroups < numEthnicGroups; ngroups++) {
            groupNode = ethnicList->nodesetval->nodeTab[ngroups];
            
            Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, groupNode, "Name", HumanPopPrms->name[ngroups]);
            if (verbose > 0)
                printf("Reading in definition of %s\n",  HumanPopPrms->name[ngroups]);
            Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, integer_check, "Index", &HumanPopPrms->index[ngroups]);
            Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, groupNode, "Code", HumanPopPrms->groupCode[ngroups]);
        }
        
        // Initialise the arrays inside the structure
        
        xmlXPathFreeObject(ethnicList);
    }else{
        quit("ERROR: Error in the ethnic groups XML input file %s\n", fileName);
    }
    
    xmlFreeDoc(inputDoc);
    /* Shutdown libxml */
    xmlCleanupParser();
    return TRUE;
}

/**
 *\brief Free up the Settlements memory.
 *
 *	Frees up each of the tracer arrays and then the Settlements array.
 */
void Free_EthnicGroup_Def_Memory(MSEBoxModel *bm) {
    
    free2d(HumanPopPrms->PopToMove);
    free2d(HumanPopPrms->AgeStruct);
    free1d(HumanPopPrms->C_payout);
    free1d(HumanPopPrms->tot_population);
    free1d(HumanPopPrms->max_unemployed_mig_rate);
    free1d(HumanPopPrms->gdp_per_cap);
    free1d(HumanPopPrms->gdp_per_cap_orig);
    free1d(HumanPopPrms->estab_pop);
    free1d(HumanPopPrms->max_death_rate);
    free1d(HumanPopPrms->min_death_rate);
    free1d(HumanPopPrms->birthrate);
    free2d(HumanPopPrms->in_migration);
    free1d(HumanPopPrms->min_mig_age);
    free1d(HumanPopPrms->AgeMigScalar);
    free2d(HumanPopPrms->leslie_death_rate);
    free2d(HumanPopPrms->leslie_fecund_rate);

    c_free2d(HumanPopPrms->name);
    c_free2d(HumanPopPrms->groupCode);
    
    free1d(HumanPopPrms->rel_employed);
    free1d(HumanPopPrms->employed);
    free1d(HumanPopPrms->unemployed);

    //free(HumanPopPrms);
}
