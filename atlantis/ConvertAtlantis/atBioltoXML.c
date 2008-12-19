
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <assert.h>
#include <netcdf.h>
#include <sjwlib.h>
#include <atecology.h>
#include "atbiology.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

static regmatch_t pmatch[32];
char *cohortStrings[] = {"juv", "adult"};


/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	int guild;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(parent, groupnode);
		}
	}
}


/**
	Want the XML for these parameter to be:
	<StockStructure>
		<FPL>
		</FPL>
	</StockStructure>
*/
void SpeciesXMLFunction(xmlDocPtr doc, char *str, char *valueStr, char *prefix){

    char speciesStr[50];
	char xpath[100];
	char *strPtr;

	strcpy(speciesStr, str);
    strPtr = strchr(speciesStr, '_');
    *strPtr = '\0';

	/* Find the parent node in the tree*/
	sprintf(xpath, "%s%s", prefix, speciesStr);

	/* Now find the node and set the value */
	setNodeValue(doc, xpath, valueStr);
}


/**
*/
void SpeciesLastXMLFunction(xmlDocPtr doc, char *str, char *valueStr, char *prefix){

    char *speciesStr;
	char xpath[100];

	speciesStr = strchr(str, '_');
    speciesStr++;

	/* Find the parent node in the tree*/
	sprintf(xpath, "%s%s", prefix, speciesStr);

	/* Now find the node and set the value */
	setNodeValue(doc, xpath, valueStr);
}



/**
 */
void createSpeciesParamXML (FILE *inputFP, xmlNodePtr cur, int paramID, char *tag, char *regEx, char *comment) {
    char    *speciesStr = NULL;
    int	    buflen = 500;
    char    ch,  buf[500], seps[] = " ,\t\n";
    char    *varStr, *valuestr;
    char	strPtr[50];
	char	tempBuf[500];
    xmlNodePtr newnode;
	regex_t regBuffer;

	at_compileRegExpression ( &regBuffer, regEx);

	fseek ( inputFP, 0L, 0 );

	/* Create the new node */
	newnode = xmlNewNode( NULL, (unsigned char *)tag);
	xmlAddChild(cur, newnode);
	xmlSetProp(newnode, (unsigned char *) "comment", (unsigned char *)comment);

	while ( fgets ( buf, buflen, inputFP ) != NULL )
    {

        strcpy ( tempBuf, buf );
        ch = tempBuf[0];

		if(ch == '#')
		{
			continue;
		}

		if(!isalpha(ch)){
			continue;
		}

		if ( (
					ch != '#' ) && ( ch != ' ' ) &&
				( ch != '\n' ) && ( ch != '\t' )
		){
			/* it's a parameter line */

			//printf("buf = %s\n", tempBuf);
			// Get the first token in the line.
			varStr = strtok ( tempBuf, seps );

			//printf("varStr  = %s\n", varStr);
			if ( regexec ( & ( regBuffer ), varStr, elementsof ( pmatch ), pmatch, 0 ) == 0 ){


				/* Get the speciesName. */
				switch ( paramID ) {

					case flag_id:
					case flagdem_id:
					case flagplankfish_id:
					case isbird_id:
					case isshark_id:
					case ismammal_id:
					case flagbearlive_id:
					case feed_while_spawn_id:
					case flagtempsensitive_id:
					case flagmother_id:
					case flagrecruit_id:
					case flagrecpeak_id:
					case flaglocalrecruit_id:
					case flagq10eff_id:
					case predcase_id:
					case recover_start_id:
					case Recruit_Period_id:
					case flagseperate_id:
					case Kcov_juv_id:
					case Bcov_juv_id:
					case Kcov_ad_id:
					case Bcov_ad_id:
					case KL_id:
					case KU_id:
					case KUP_id:
					case KLP_id:
					case KDEP_id:
					case KWSR_id:
					case KWRR_id:
					case recover_mult_id:
					case BHbeta_id:
					case BHalpha_id:
					case Rbeta_id:
					case Ralpha_id:
					case PP_id:
					case hta_id:
					case htb_id:
					case pR_id:
					case li_a_id:
					case li_b_id:
					case KA_id:
					case KB_id:
					case KSPA_id:
					case FSP_id:
					case vlb_id:
					case E1_id:
					case E2_id:
					case E3_id:
					case E4_id:
					case FDMort_id:
					case FDG_id:
					case FDGDL_id:
					case FDGDR_id:
						speciesStr = varStr + strlen ( paramStrings[paramID] );
						break;

					case habitat_dependent_id:
						/* Note the different order of the sprintf - this is intentional. These
						 * parameters have the format "FPS_habdepend"
						 */

						strcpy(strPtr, varStr);
						(*strchr(strPtr, '_')) = '\0';
						speciesStr = strPtr;
						break;

					case ddepend_move_id:
					case Recruit_Time_id:
					case spawn_period_id:
					case age_mat_id:
					case catcheater_id:
						strcpy(strPtr, varStr);
						(*strchr(strPtr, '_')) = '\0';
						speciesStr = strPtr;
						break;

					case flagactive_id:
						strcpy(strPtr, varStr);
						speciesStr = strPtr + strlen ("flag");
						(*strstr(speciesStr, "day")) = '\0';
						break;

					case vla_T15_id:
						strcpy(strPtr, varStr);
						speciesStr = strPtr + strlen ("vla_");
						(*strstr(speciesStr, "_T15")) = '\0';
						break;


					case min_move_temp_id:
					case max_move_temp_id:
					case log_mult_id:
					case min_spawn_temp_id:
					case max_spawn_temp_id:
					case AgeClassSize_id:
						strcpy(strPtr, varStr);
						(*strchr(strPtr, '_')) = '\0';
						speciesStr = strPtr;
						break;


					case Speed_id:
						speciesStr = varStr + strlen ("Speed_");
						break;

					default:
						quit("paramID not found = %d\n", paramID);

				}

				/* Get the next token. */
				valuestr = strtok ( NULL, seps );
				xmlNewTextChild(newnode, NULL, speciesStr, valuestr);

			}
		}
    }
}


/**
 */
void createSpeciesCohortParamXML (MSEBoxModel *bm, FILE *inputFP, xmlNodePtr cur, int paramID, char *tag, char *regEx, char *comment) {
    char    *speciesStr = NULL;
    int	    buflen = 500;
    char    ch,  buf[500], seps[] = " ,\t\n";
    char    *varStr, *valuestr;
    char	strPtr[50];
	char	tempBuf[500];
    xmlNodePtr newnode;
	regex_t regBuffer;
	int cohort, speciesIndex;

	at_compileRegExpression ( &regBuffer, regEx);

	fseek ( inputFP, 0L, 0 );

	/* Create the new node */
	newnode = xmlNewNode( NULL, (unsigned char *)tag);
	xmlAddChild(cur, newnode);
	xmlSetProp(newnode, (unsigned char *)"comment",(unsigned char *) comment);

	while ( fgets ( buf, buflen, inputFP ) != NULL )
    {

        strcpy ( tempBuf, buf );
        ch = tempBuf[0];

		if(ch == '#')
		{
			continue;
		}

		if(!isalpha(ch)){
			continue;
		}

		if ( (
					ch != '#' ) && ( ch != ' ' ) &&
				( ch != '\n' ) && ( ch != '\t' )
		){
			/* it's a parameter line */

			// Get the first token in the line.
			varStr = strtok ( tempBuf, seps );

			//printf("varStr  = %s\n", varStr);
			if ( regexec ( & ( regBuffer ), varStr, elementsof ( pmatch ), pmatch, 0 ) == 0 ){


				/* Assume all the values are adult unless a 'j' is found*/
				cohort = -1;

				/* Get the speciesName. */
				switch ( paramID ) {

				 case Time_Spawn_id:

					strcpy(strPtr, varStr);
					(*strchr(strPtr, '_')) = '\0';
					speciesStr = strPtr;
					break;

				case num_migrate_id:
					strcpy(strPtr, varStr);
					speciesStr = strPtr + strlen ("flag");

					if(speciesStr[0] == 'j'){
						cohort = juv_id;
						speciesStr++;
					}

					(*strstr(speciesStr, "Migrate")) = '\0';
					break;

				case vla_T15_id:
					strcpy(strPtr, varStr);
					speciesStr = strPtr + strlen ("vla_");
					 if(speciesStr[0] == 'j'){
						cohort = juv_id;
						speciesStr++;
					 }
					(*strstr(speciesStr, "_T15")) = '\0';

					break;

				case mL_T15_id:
				case mQ_T15_id:
					speciesStr = varStr +  strlen("mL_");

					 if(speciesStr[0] == 'j'){
						cohort = juv_id;
						speciesStr++;
					 }

					strcpy(strPtr, speciesStr);
					(*strstr(strPtr, "_T15")) = '\0';
					speciesStr = strPtr;
					break;

				case jmL_T15_id:
				case jmQ_T15_id:
					speciesStr = varStr +  strlen("jmL_");
					if(speciesStr[0] == 'j'){
						cohort = juv_id;
						speciesStr++;
					 }
					strcpy(strPtr, speciesStr);
					(*strstr(strPtr, "_T15")) = '\0';
					speciesStr = strPtr;
					break;

				default:
					quit("paramID not found = %d\n", paramID);

				}

				// Get the speciesIndex;
				speciesIndex = getSpeciesIndex ( bm, speciesStr );
				if ( speciesIndex == -1 )
					speciesIndex = getGuildSpeciesIndex ( bm, speciesStr );

				/* Now we know what type of group it is. Check to see if a cohort should have been found */
				if(FunctGroupArray[speciesIndex].groupType == AGE_STRUCTURED_BIOMASS){
					if(cohort == -1)
						cohort = adult_id;
				}
				else
				{
					cohort = 0;
				}
				if(speciesIndex == -1)
					quit("ecol_readSpeciesParam - species not found '%s', original parameter = %s, tag = %s\n", speciesStr, varStr, tag);

				/* Get the next token. */
				valuestr = strtok ( NULL, seps );
				xmlNewTextChild(newnode, NULL, speciesStr, valuestr);

			}
		}
    }
}



/**
 *	\brief Create the XML structure to hold the invert food avail data.
 */
void InitspInvertEatXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	xmlNodePtr newnode;
	int guild;
	char xpath[100];

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isGrazer){
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(parent, groupnode);
			if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS){
				newnode = xmlNewNode( NULL, "juv");
				xmlAddChild(groupnode, newnode);
				newnode = xmlNewNode( NULL, "adult");
				xmlAddChild(groupnode, newnode);
			}
		}
	}
}


/**
	Want the XML for these parameter to be:
	<InvertebrateFoodAvail>
		<ZM>
		</ZM>
	</VertebrateFoodAvail>
*/
void spInvertEatXMLFunction(xmlDocPtr doc, char *str, char *valueStr){

    char speciesStr[20];
	char xpath[100];
	int cohort = -1;

	sscanf(str, "pPREY%s", speciesStr);

	/* See if there is a cohort value on the end */
	if(isdigit(speciesStr[strlen(speciesStr) - 1])){
		cohort = atoi(speciesStr + strlen(speciesStr) - 1) - 1;
		speciesStr[strlen(speciesStr) - 1] = '\0';
	}

	/* Find the parent node in the tree*/
	if(cohort != -1)
		sprintf(xpath, "/AtlantisBiology/InvertebrateFoodAvail/%s/%s", speciesStr, cohortStrings[cohort]);
	else
		sprintf(xpath, "/AtlantisBiology/InvertebrateFoodAvail/%s", speciesStr);

	/* Now find the node and set the value */
	setNodeValue(doc, xpath, valueStr);
}


/**
	Want the XML for these parameter to be:
	<VertebrateFoodAvail>
		<FPL>
			<juv>
				<juvprey>
				</juvprey>
				<adultprey>
				</adultprey>
			</juv>
		</FPL>
	</VertebrateFoodAvail>
*/
void spVERTEatXMLFunction(xmlDocPtr doc, char *str, char *valueStr){

    char speciesStr[20];
	char xpath[100];
	int i, j;

	sscanf(str, "pPREY%d%s", &j, speciesStr);

	i = atoi(speciesStr + strlen(speciesStr) - 1);
	*(speciesStr + strlen(speciesStr) - 1) = '\0';
	j--;
	i--;

	/* Find the parent node in the tree*/
	sprintf(xpath, "/AtlantisBiology/VertebrateFoodAvail/%s/%s/%sprey", speciesStr, cohortStrings[i], cohortStrings[j]);

	/* Now find the node and set the value */
	setNodeValue(doc, xpath, valueStr);
}

/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitspVertEatXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	xmlNodePtr newnode;
	xmlNodePtr eatnode;
	int guild;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_vert_sp; guild++){

		groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
		xmlAddChild(parent, groupnode);

		newnode = xmlNewNode( NULL, "juv");
		xmlAddChild(groupnode, newnode);
		eatnode = xmlNewNode( NULL, "juvprey");
		xmlAddChild(newnode, eatnode);
		eatnode = xmlNewNode( NULL, "adultprey");
		xmlAddChild(newnode, eatnode);

		newnode = xmlNewNode( NULL, "adult");
		xmlAddChild(groupnode, newnode);
		eatnode = xmlNewNode( NULL, "juvprey");
		xmlAddChild(newnode, eatnode);
		eatnode = xmlNewNode( NULL, "adultprey");
		xmlAddChild(newnode, eatnode);
	}
}

/**
	Want the XML for these parameter to be:
	<VerticalDistribution>
		<FPL>
			<day>
				<adult>0.0 0.0 0.0 0.2 0.8</adult>
				<juv>0.0 0.0 0.0 0.2 0.8</juv>
			</day>
			<night>
				<adult>0.0 0.0 0.0 0.2 0.8</adult>
				<juv>0.0 0.0 0.0 0.2 0.8</juv>
			</night>
		</FPL>
	</VerticalDistribution>


*/
void VERTXMLFunction(xmlDocPtr doc, char *str, char *valueStr){
	char tempStr[50];
    char *speciesStr;
	int juvIndex = -1;
    char *lastLetter;
    int day_part = 0;
	xmlNodePtr newnode;
	char xpath[100];
	char dayStr[10];

	strcpy(tempStr, str);
    // Find out if this is day or night.
    if (strstr(tempStr, "day")) {
        day_part = 1;
		sprintf(dayStr, "day");
    }
	else{
		sprintf(dayStr, "night");
	}

    speciesStr = strchr(tempStr, '_') + 1;

    lastLetter = speciesStr + strlen(speciesStr)-1;
    if (*lastLetter == '1') {
        juvIndex = 1;
        *lastLetter = '\0';
    } else if (*lastLetter == '2') {
        juvIndex = 2;
        *lastLetter = '\0';
    }

	/* Find the parent node in the tree*/
	switch(juvIndex){
		case -1:
			sprintf(xpath, "/AtlantisBiology/VerticalDistribution/%s/%s", speciesStr, dayStr);
			break;
		case 1:
			sprintf(xpath, "/AtlantisBiology/VerticalDistribution/%s/%s/juv", speciesStr, dayStr);
			break;
		case 2:
			sprintf(xpath, "/AtlantisBiology/VerticalDistribution/%s/%s/adult", speciesStr, dayStr);
			break;
	}
	/* Now find the node and set the value */
	setNodeValue(doc, xpath, valueStr);
}

/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitVertDistributionXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	xmlNodePtr newnode;
	xmlNodePtr daynode;
	int guild;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){

		if(FunctGroupArray[guild].isVertebrate || FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].invert_type == LG_ZOO || FunctGroupArray[guild].invert_type == SM_ZOO){
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(parent, groupnode);

			daynode = xmlNewNode( NULL, "day");
			xmlAddChild(groupnode, daynode);
			/* If this is a vertebrate group add the adult and juv nodes*/
			if(FunctGroupArray[guild].isVertebrate && guild!= SB_id && guild!= SP_id){
				newnode = xmlNewNode( NULL, "adult");
				xmlAddChild(daynode, newnode);
				newnode = xmlNewNode( NULL, "juv");
				xmlAddChild(daynode, newnode);
			}

			daynode = xmlNewNode( NULL, "night");
			xmlAddChild(groupnode, daynode);
			/* If this is a vertebrate group add the adult and juv nodes*/
			if(FunctGroupArray[guild].isVertebrate && guild!= SB_id && guild!= SP_id){
				newnode = xmlNewNode( NULL, "adult");
				xmlAddChild(daynode, newnode);
				newnode = xmlNewNode( NULL, "juv");
				xmlAddChild(daynode, newnode);
			}
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitVertSeasonalDistXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	xmlNodePtr newnode;
	xmlNodePtr cohortnode;
	int guild;
	int cohort;
	int season;
	char str[100];


	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType ==AGE_STRUCTURED_BIOMASS ){
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(parent, groupnode);

			for(cohort = 0; cohort <=1; cohort++){
				cohortnode = xmlNewNode( NULL, cohortStrings[cohort]);
				xmlAddChild(groupnode, cohortnode);
				for(season = 1; season <= 4; season++){
					sprintf(str, "season%d", season);
					newnode = xmlNewNode( NULL, str);
					xmlAddChild(cohortnode, newnode);
				}
			}
		}
		else if(guild == BMLguild_id || guild == ZLguild_id){
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(parent, groupnode);

			cohortnode = xmlNewNode( NULL, cohortStrings[adult_id]);
			xmlAddChild(groupnode, cohortnode);
			for(season = 1; season <= 4; season++){
				sprintf(str, "season%d", season);
				newnode = xmlNewNode( NULL, str);
				xmlAddChild(cohortnode, newnode);
			}
		}
	}
}

/**
	Want the XML for these parameter to be:
	<SeasonalDistribution>
		<ZM>
			<adult>
				<season1>
				..
				<season4>
			</adult>
		</ZM>
	</SeasonalDistribution>
*/
void VertSeasonalDistXMLFunction(xmlDocPtr doc, char *str, char *valueStr){

    char speciesStr[20];
	char xpath[100];
	int cohort = adult_id;
	int index;

	sscanf(str, "F%s", speciesStr);

	if (strstr(speciesStr, "juv") != NULL) {
		cohort = juv_id;
		// Get rid of the 'juv' text on the end.
		*(speciesStr + strlen(speciesStr) - 3) = '\0';
	}
	index = atoi(speciesStr + strlen(speciesStr) - 1);

	if (index < 0)
		quit("VertSeasonalDistXMLFunction - Failed to get the index value %s\n", speciesStr);

	*(speciesStr + strlen(speciesStr) - 3) = '\0';
	/* Find the parent node in the tree*/
	sprintf(xpath, "/AtlantisBiology/SeasonalDistribution/%s/%s/season%d", speciesStr, cohortStrings[cohort], index);

	/* Now find the node and set the value */
	setNodeValue(doc, xpath, valueStr);
}

/**
	Want the XML for these parameter to be:
	<RecruitDistribution>
		<FPL>
		</FPL>
	</RecruitDistribution>
*/
void VertRecruitDistXMLFunction(xmlDocPtr doc, char *str, char *valueStr){

	SpeciesXMLFunction(doc, str, valueStr, "/AtlantisBiology/RecruitDistribution/");
}

/**
	Want the XML for these parameter to be:
	<StockStructure>
		<FPL>
		</FPL>
	</StockStructure>
*/
void StockStructureXMLFunction(xmlDocPtr doc, char *str, char *valueStr){

	SpeciesXMLFunction(doc, str, valueStr, "/AtlantisBiology/StockStructure/");
}

/**
	Want the XML for these parameter to be:
	<VerticalStockStructure>
		<FPL>
		</FPL>
	</VerticalStockStructure>
*/
void VertStockStructureXMLFunction(xmlDocPtr doc, char *str, char *valueStr){

	SpeciesXMLFunction(doc, str, valueStr, "/AtlantisBiology/VerticalStockStructure/");
}

/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitDietAvailXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	xmlNodePtr newnode;
	xmlNodePtr daynode;
	int guild;
	int vertGuild;

	/* Create a node for each functional group */
	for(vertGuild = 0; vertGuild < bm->K_num_tot_sp; vertGuild++){
		if(FunctGroupArray[vertGuild].isVertebrate){
			groupnode = xmlNewNode( NULL, FunctGroupArray[vertGuild].groupCode);
			xmlAddChild(parent, groupnode);

			for(guild = 0; guild < bm->K_num_tot_sp; guild++){

				if(FunctGroupArray[guild].invert_type == LG_ZOO
					|| FunctGroupArray[guild].invert_type == SM_ZOO
					|| FunctGroupArray[guild].invert_type == LG_INF
					|| FunctGroupArray[guild].invert_type == SED_EP_FF
					|| FunctGroupArray[guild].invert_type == SED_EP_OTHER
					|| FunctGroupArray[guild].invert_type == MOB_EP_OTHER
				){

					newnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
					xmlAddChild(groupnode, newnode);
				}
			}
		}
	}
}

/**
	Want the XML for these parameter to be:
	<AgeDietAvail>
		<FPL>
			<ZM></ZM>
		</FPL>
	</AgeDietAvail>
*/
void AgeDietXMLFunction(xmlDocPtr doc, char *str, char *valueStr){

	char tempStr[50];
    char *speciesStr;
    char *strPtr;
	char xpath[100];

	// copy the key to the key string.
    strcpy(tempStr, str);
    speciesStr = str + strlen(str) - 3;
	strcpy(tempStr, speciesStr);

    *speciesStr = '\0';
    strPtr = strchr(str, '_');
    strPtr++;

   	if(strcmp(strPtr, "BM") == 0){
   		/* Find the parent node in the tree*/
		sprintf(xpath, "/AtlantisBiology/AgeDietAvail/%s/BMS", tempStr);
		setNodeValue(doc, xpath, valueStr);

		/* Find the parent node in the tree*/
		sprintf(xpath, "/AtlantisBiology/AgeDietAvail/%s/BMD", tempStr, strPtr);
		setNodeValue(doc, xpath, valueStr);

   	}
   	else if(strcmp(strPtr, "BF") == 0){
   		/* Find the parent node in the tree*/
		sprintf(xpath, "/AtlantisBiology/AgeDietAvail/%s/BFF", tempStr);
		setNodeValue(doc, xpath, valueStr);

		/* Find the parent node in the tree*/
		sprintf(xpath, "/AtlantisBiology/AgeDietAvail/%s/BFD", tempStr, strPtr);
		setNodeValue(doc, xpath, valueStr);
   	}
   	else{
		/* Find the parent node in the tree*/
		sprintf(xpath, "/AtlantisBiology/AgeDietAvail/%s/%s", tempStr, strPtr);

		/* Now find the node and set the value */
		setNodeValue(doc, xpath, valueStr);
   	}
}


/**
	Want the XML for these parameter to be:
	<ClearanceRate>
		<FPL>
		</FPL>
	</ClearanceRate>
*/
void ClearanceRateXMLFunction(xmlDocPtr doc, char *str, char *valueStr){

	SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/ClearanceRate/");
}


/**
	Want the XML for these parameter to be:
	<VertebrateGrowthRate>
		<FPL>
		</FPL>
	</VertebrateGrowthRate>
*/
void GrowthRateXMLFunction(xmlDocPtr doc, char *str, char *valueStr){

	SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/VertebrateGrowthRate/");
}

/**
	Want the XML for these parameter to be:
	<SpawningProportion>
		<FPL>
		</FPL>
	</SpawningProportion>
*/
void SpawningProportionXMLFunction(xmlDocPtr doc, char *str, char *valueStr){

	SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/SpawningProportion/");
}

/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitImplicitMortalityRateXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	xmlNodePtr mortNode;
	int guild;

	mortNode = xmlNewNode( NULL, "fish");
	xmlAddChild(parent, mortNode);
	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(mortNode, groupnode);
		}
	}
	
	mortNode = xmlNewNode( NULL, "seabird");
	xmlAddChild(parent, mortNode);
	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(mortNode, groupnode);
		}
	}
}


/**
	Want the XML for these parameter to be:
	<ImplicitMortalityRate>
		<fish>
			<FPL>
			</FPL>
		</fish>
		<seabird>
			<FPL>
			</FPL>
		</seabird>

	</ImplicitMortalityRate>
*/
void ImplicitMortalityRateXMLFunction(xmlDocPtr doc, char *str, char *valueStr){

	char *speciesStr;
	char xpath[100];
	
	speciesStr = str + 5;
	
	if(strstr(str, "_SB"))
		sprintf(xpath, "/AtlantisBiology/ImplicitMortalityRate/seabird/%s", speciesStr);
	else
		sprintf(xpath, "/AtlantisBiology/ImplicitMortalityRate/fish/%s", speciesStr);
	
	/* Now find the node and set the value */
	setNodeValue(doc, xpath, valueStr);
}


/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitMigrateIOBoxXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode, newnode, migratenode;
	int guild, cohort, migrate;
	char migrateString[20];
	
	printf("djaksj\n");

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
		xmlAddChild(parent, groupnode);
		switch(FunctGroupArray[guild].groupType){
			case AGE_STRUCTURED_BIOMASS:
				for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
					newnode = xmlNewNode( NULL, cohortStrings[cohort]);
					xmlAddChild(groupnode, newnode);
					for(migrate = 0; migrate < FunctGroupArray[guild].cohortSpeciesParams[cohort][num_migrate_id]; migrate++){
						sprintf(migrateString, "Migrate%d", migrate + 1);
						migratenode = xmlNewNode( NULL, migrateString);
						xmlAddChild(newnode, migratenode);
					}
				}
				break;
			case AGE_STRUCTURED:
				for(cohort = 0; cohort <= adult_id; cohort++){
					newnode = xmlNewNode( NULL, cohortStrings[cohort]);
					xmlAddChild(groupnode, newnode);
					for(migrate = 0; migrate < FunctGroupArray[guild].cohortSpeciesParams[0][num_migrate_id]; migrate++){
						sprintf(migrateString, "Migrate%d", migrate + 1);
						migratenode = xmlNewNode( NULL, migrateString);
						xmlAddChild(newnode, migratenode);
					}
				}
				break;
			case BIOMASS:
				/* Do nothing */
				break;	
		}
	}
}


/**
	Want the XML for these parameter to be:
	<MigrateIOBox>
		<ZL></ZL>		
		<FPL>
			<adult></adult>
			<juv></juv>
		</FPL>
	</ImplicitMortalityRate>
*/
void MigrateIOBoxXMLFunction(xmlDocPtr doc, char *str, char *valueStr){

	char tempStr[50];
    char *strPtr, *speciesStr, *lastLetter;
    FPTYPE *values = 0;
    int speciesIndex, b, index = 0;
    int adultIndex = juv_id; // default value.
    char xpath[100];
    
    printf("str = %s\n", str);

    // Copy the str into the key string.
    strcpy(tempStr, str);

    speciesStr = strchr(tempStr, '_');
    speciesStr++;

    strPtr = strstr(speciesStr, "ad");
    if (strPtr != NULL) {
        adultIndex = adult_id;
        *strPtr = '\0';
    }

    strPtr = strstr(speciesStr, "juv");
    if (strPtr != NULL) {
        adultIndex = juv_id;
        *strPtr = '\0';
    }

    // Check the last letter is not a number.
    lastLetter = speciesStr + strlen(speciesStr)-1;
    if (*lastLetter == '2') {
        index = 1;
        *lastLetter = '\0';
    } else if (*lastLetter == '3') {
        index = 2;
        *lastLetter = '\0';
    }
    
    sprintf(xpath, "/AtlantisBiology/MigrateIOBox/%s/%s/Migrate%d", speciesStr, cohortStrings[adultIndex], index + 1);
	
	/* Now find the node and set the value */
	setNodeValue(doc, xpath, valueStr);
}


void parseFile(MSEBoxModel *bm, FILE *inputFP, xmlDocPtr doc, xmlNodePtr cur, char *tag, char *regEx, char *comment,
			   void (*initFP)(MSEBoxModel *bm, xmlNodePtr parent),
			   void (*fp)(xmlDocPtr doc, char *str, char *valueStr)) {

	int	    buflen = 500;
    char    ch,  buf[500], seps[] = " ,\t\n";
    char    *varStr;
	char	tempBuf[500];

	xmlNodePtr newnode;
	regex_t regBuffer;

	at_compileRegExpression ( &regBuffer, regEx);

	fseek ( inputFP, 0L, 0 );

	/* Create the new node */
	newnode = xmlNewNode( NULL, tag);
	xmlAddChild(cur, newnode);
	xmlSetProp(newnode, "comment", comment);

	initFP(bm, newnode);

	while ( fgets ( buf, buflen, inputFP ) != NULL ){
        strcpy ( tempBuf, buf );
        ch = tempBuf[0];

		if(ch == '#' || !isalpha(ch))
			continue;

		if ( (
					ch != '#' ) && ( ch != ' ' ) &&
				( ch != '\n' ) && ( ch != '\t' )
		){
			/* it's a parameter line */

			//printf("buf = %s\n", tempBuf);
			// Get the first token in the line.
			varStr = strtok ( tempBuf, seps );

			// Get the next token.
			fgets ( buf, buflen, inputFP );
           // valueStr = strtok ( NULL, seps );

			//printf("varStr  = %s\n", varStr);
			if ( regexec ( & ( regBuffer ), varStr, elementsof ( pmatch ), pmatch, 0 ) == 0 ){
				fp(doc, varStr, buf);
			}
		}
	}
}

void convertBiolToXML(MSEBoxModel *bm, char *fileName, char *outputFileName)
{
	xmlDocPtr doc;
	xmlNodePtr rootnode;
	xmlNodePtr newNode;
	FILE *fp;


	/* Init libxml */
    xmlInitParser();
    LIBXML_TEST_VERSION

	if ((fp = fopen(fileName, "rt")) == NULL)
	{
	  quit("Cannot open biological input file. \n");
	}

	doc = xmlNewDoc("1.0");

	if (doc == NULL ) {
		fprintf(stderr,"Document not created successfully. \n");
		return;
	}

	rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*)"AtlantisBiology",  NULL);
	xmlDocSetRootElement(doc, rootnode);

	newNode = createNode(fp, rootnode, "ecotest", "Debugging option. This flag indicates the messages printed to the log file.");

	/* Create the species param nodes */
	//createSpeciesParamXML(fp, rootnode, flag_id, "SPECIES_FLAG_FUNCTIONAL", "^flag(j[A-Z]{3}|[A-Z]{2,3})$", "Groups functioning");

	//parseFile(bm, fp, doc, rootnode, "VerticalDistribution", "^VERTday|^VERTnight", "Vertical Distribution", InitVertDistributionXML, VERTXMLFunction);
	//parseFile(bm, fp, doc, rootnode, "VertebrateFoodAvail", "^pPREY[12]", "Vertebrate food availability", InitspVertEatXML, spVERTEatXMLFunction);
	//parseFile(bm, fp, doc, rootnode, "InvertebrateFoodAvail", "^pPREY[A-Z]", "Invertebrate food availability", InitspInvertEatXML, spInvertEatXMLFunction);
	//parseFile(bm, fp, doc, rootnode, "SeasonalDistribution", "^F.*_S[1234]$|^F.*_S[1234]juv$", "Seasonal distribution", InitVertSeasonalDistXML, VertSeasonalDistXMLFunction);
	//parseFile(bm, fp, doc, rootnode, "RecruitDistribution", "_recruit_hdistrib$", "Recruit distribution", InitSpeciesXML, VertRecruitDistXMLFunction);
	//parseFile(bm, fp, doc, rootnode, "StockStructure", "[A-Z]{3}_stock_struct$", "Stock Structure", InitSpeciesXML, StockStructureXMLFunction);
	//parseFile(bm, fp, doc, rootnode, "VerticalStockStructure", "[A-Z]{3}_vert_stock_struct$", "Vertical Stock Structure", InitSpeciesXML, VertStockStructureXMLFunction);
	//parseFile(bm, fp, doc, rootnode, "AgeDietAvail", "^p_(ZG|ZL|ZM|BC|BD|BF|BG|BM).*[^a-z]$", "Age Diet Avail", InitDietAvailXML, AgeDietXMLFunction);
	//parseFile(bm, fp, doc, rootnode, "ClearanceRate", "^C_[A-Z]+[^_]$", "Clearance Rate", InitSpeciesXML, ClearanceRateXMLFunction);

//	parseFile(bm, fp, doc, rootnode, "VertebrateGrowthRate", "^mum_[A-Z]+[^_]$", "Vertebrate Growth Rate", InitSpeciesXML, GrowthRateXMLFunction);
//	parseFile(bm, fp, doc, rootnode, "SpawningProportion", "^FSPB_", "Proportion of the population (per age) spawning", InitSpeciesXML, SpawningProportionXMLFunction);
//	parseFile(bm, fp, doc, rootnode, "ImplicitMortalityRate", "^mS_SB|^mS_FD", "Static seabird and mammal induced mortality of each fish group, per quarter, d-1", InitImplicitMortalityRateXML, ImplicitMortalityRateXMLFunction);


	parseFile(bm, fp, doc, rootnode, "MigrateIOBox", "^MigIOBox_", "Proportion from each box in the model that exit when group migrates out of the model domain (default value will be 0.0 except for the few cells along the boundary where the group can flow out of the model. Juv stands for juveniles and ad for adults (treated seperately in the model so separate entries for them are given here)", InitMigrateIOBoxXML, MigrateIOBoxXMLFunction);
	


	/* Save to the output file */
	xmlSaveFile(outputFileName, doc);
	xmlFreeDoc(doc);
	fclose(fp);

	/* Shutdown libxml */
    xmlCleanupParser();

	return;
}



