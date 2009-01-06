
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
#include "convertXML.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

static regmatch_t pmatch[32];
char *cohortStrings[] = {"juv", "adult"};

extern int readXMLArray(FPTYPE **values, int size, char *valueStr, int entry_type);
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
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitAdJuvSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	xmlNodePtr cohortnode;
	int guild;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
		xmlAddChild(parent, groupnode);

		switch(FunctGroupArray[guild].groupType){
		case BIOMASS: /* Do nothing */
			break;
		case AGE_STRUCTURED_BIOMASS:	/* Intentional follow through */
		case AGE_STRUCTURED:
			cohortnode = xmlNewNode( NULL, "adult");
			xmlAddChild(groupnode, cohortnode);
			cohortnode = xmlNewNode( NULL, "juv");
			xmlAddChild(groupnode, cohortnode);
			break;
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitAdJuvVertSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	xmlNodePtr cohortnode;
	int guild;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(parent, groupnode);

			cohortnode = xmlNewNode( NULL, "adult");
			xmlAddChild(groupnode, cohortnode);
			cohortnode = xmlNewNode( NULL, "juv");
			xmlAddChild(groupnode, cohortnode);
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
void createSpeciesParamXML (MSEBoxModel *bm, FILE *inputFP, xmlNodePtr cur, int paramID, char *tag, char *regEx, char *comment) {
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
    xmlNodePtr newnode, groupnode, cohortnode;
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

				if(FunctGroupArray[speciesIndex].groupType == AGE_STRUCTURED_BIOMASS){
					groupnode = xmlNewNode(NULL, speciesStr);
					xmlAddChild(newnode, groupnode);
					cohortnode = xmlNewChild( groupnode, NULL, cohortStrings[cohort], valuestr);

				}
				else{
					groupnode = xmlNewChild(newnode, NULL, speciesStr, valuestr);
				}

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
		if(FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE){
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
void spInvertEatXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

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
void spVERTEatXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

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
void VERTXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){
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

    if(strcmp(speciesStr, "SB") == 0 ||  strcmp(speciesStr, "SP") == 0)
    {
    	/* Set the adult and juv values*/
    	sprintf(xpath, "/AtlantisBiology/VerticalDistribution/%s/%s/juv", speciesStr, dayStr);
    	setNodeValue(doc, xpath, valueStr);
    	sprintf(xpath, "/AtlantisBiology/VerticalDistribution/%s/%s/adult", speciesStr, dayStr);
    	setNodeValue(doc, xpath, valueStr);

    }else{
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

		if(FunctGroupArray[guild].isVertebrate
				|| FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS
				|| FunctGroupArray[guild].invert_type == LG_ZOO || FunctGroupArray[guild].invert_type == SM_ZOO){
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(parent, groupnode);

			daynode = xmlNewNode( NULL, "day");
			xmlAddChild(groupnode, daynode);
			/* If this is a vertebrate group add the adult and juv nodes*/
			if(FunctGroupArray[guild].isVertebrate){
				newnode = xmlNewNode( NULL, "adult");
				xmlAddChild(daynode, newnode);
				newnode = xmlNewNode( NULL, "juv");
				xmlAddChild(daynode, newnode);
			}

			daynode = xmlNewNode( NULL, "night");
			xmlAddChild(groupnode, daynode);
			/* If this is a vertebrate group add the adult and juv nodes*/
			if(FunctGroupArray[guild].isVertebrate ){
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
void VertSeasonalDistXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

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
void VertRecruitDistXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	SpeciesXMLFunction(doc, str, valueStr, "/AtlantisBiology/RecruitDistribution/");
}

/**
	Want the XML for these parameter to be:
	<StockStructure>
		<FPL>
		</FPL>
	</StockStructure>
*/
void StockStructureXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	SpeciesXMLFunction(doc, str, valueStr, "/AtlantisBiology/StockStructure/");
}

/**
	Want the XML for these parameter to be:
	<VerticalStockStructure>
		<FPL>
		</FPL>
	</VerticalStockStructure>
*/
void VertStockStructureXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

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
					xmlNodeSetContent(newnode, "0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0");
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
void AgeDietXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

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
void ClearanceRateXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/ClearanceRate/");
}


/**
	Want the XML for these parameter to be:
	<VertebrateGrowthRate>
		<FPL>
		</FPL>
	</VertebrateGrowthRate>
*/
void GrowthRateXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/VertebrateGrowthRate/");
}

/**
	Want the XML for these parameter to be:
	<SpawningProportion>
		<FPL>
		</FPL>
	</SpawningProportion>
*/
void SpawningProportionXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/SpawningProportion/");
}

/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitImplicitMortalityRateXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	xmlNodePtr mortNode;
	int guild;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(parent, groupnode);
			xmlNodeSetContent(groupnode, "0.0 0.0 0.0 0.0");

		}
	}
}


/**
	Want the XML for these parameter to be:
	<ImplicitMortalityRate>
		<FPL>
		</FPL>
	</ImplicitMortalityRate>

	Need to add the seabird and fish values to the values in the dom.
*/
//void ImplicitMortalityRateXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){
//
//	char *speciesStr;
//	char xpath[100];
//	xmlXPathObjectPtr node;
//	FPTYPE *values = 0;
//	FPTYPE *newvalues = 0;
//	FPTYPE finalValues[4];
//	char finalStr[50];
//	int i;
//
//	speciesStr = str + 5;
//	sprintf(xpath, "/AtlantisBiology/ImplicitMortalityRate/%s", speciesStr);
//
//	node = execute_xpath_expression(doc, xpath, NULL);
//
//	printf("\n\nvalues = %s\n",xmlNodeGetContent(node->nodesetval->nodeTab[0]));
//	printf("ewValues = %s\n", valueStr);
//
//	readXMLArray(&values, 4, xmlNodeGetContent(node->nodesetval->nodeTab[0]), no_checking);
//	readXMLArray(&newvalues, 4, valueStr, no_checking);
//
//	for(i = 0; i < 4; i++){
//		finalValues[i] = values[i] + newvalues[i];
//		printf("finalValues[i] = %lf, values = %lf, newValues = %lf\n", finalValues[i], values[i], newvalues[i]);
//	}
//
//	sprintf(finalStr, "%e %e %e %e", finalValues[0],finalValues[1],finalValues[2],finalValues[3] );
//
//	printf("finalStr = %s\n",finalStr);
//	xmlNodeSetContent(node->nodesetval->nodeTab[0], finalStr);
//
//}


/**
 *	\brief Create the XML structure to hold the vertical distribution data.
 */
void InitMigrateIOBoxXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode, newnode, migratenode;
	int guild, cohort, migrate;
	char migrateString[20];

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].sp_geo_move == TRUE){
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(parent, groupnode);
			switch(FunctGroupArray[guild].groupType){
				case AGE_STRUCTURED_BIOMASS:
				case AGE_STRUCTURED:
					for(cohort = 0; cohort <2; cohort++){
						newnode = xmlNewNode( NULL, cohortStrings[cohort]);
						xmlAddChild(groupnode, newnode);
						for(migrate = 0; migrate < K_max_num_mig; migrate++){
							sprintf(migrateString, "Migrate%d", migrate + 1);
							migratenode = xmlNewNode( NULL, migrateString);
							xmlAddChild(newnode, migratenode);
							xmlNodeSetContent(migratenode, "0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0");
						}
					}
					break;
				case BIOMASS:
					for(migrate = 0; migrate < K_max_num_mig; migrate++){
						sprintf(migrateString, "Migrate%d", migrate + 1);
						migratenode = xmlNewNode( NULL, migrateString);
						xmlAddChild(groupnode, migratenode);
						xmlNodeSetContent(migratenode, "0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0");
					}

					break;
			}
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
void MigrateReturnXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

    char *strPtr;
    char speciesStr[50];
    int adultIndex = -1; // default value.
    char xpath[100];
    int speciesIndex;
    char param[30];


    strcpy(speciesStr, str);
	strPtr = strchr(speciesStr, '_');
	*strPtr = '\0';
	// Point it back to the front.
	strPtr = speciesStr;

	// Check to see if there is a j present.
	if (*strPtr == 'j') {
		adultIndex = juv_id;
		strPtr++;
	} else {
		adultIndex = adult_id;
	}
	speciesIndex = getFunctionalGroupIndex(bm, strPtr);
	if(speciesIndex == -1)
		quit("migrateIOFunction - species index not found %s\n", strPtr);

	if (strstr(str, "Migrate_Time") != NULL) {
		sprintf(param, "MigrateTime");
	} else if (strstr(str, "Migrate_Return") != NULL) {
		sprintf(param, "MigrateReturn");
	} else if (strstr(str, "Period") != NULL) {
		sprintf(param, "MigratePeriod");
	} else if (strstr(str, "ReturnStock") != NULL) {
		sprintf(param, "MigrateStockReturn");
	} else if (strstr(str, "FSMG") != NULL) {
		sprintf(param, "MigrateProportionIncrease");
	} else if (strstr(str, "FSM") != NULL) {
		sprintf(param, "MigrateSurvivorshipProportion");
	}

	if(FunctGroupArray[speciesIndex].groupType == BIOMASS){
		sprintf(xpath, "/AtlantisBiology/%s/%s", param, strPtr);
	}
	else{
		sprintf(xpath, "/AtlantisBiology/%s/%s/%s", param, strPtr, cohortStrings[adultIndex]);
	}

	/* Now find the node and set the value */
	setNodeValue(doc, xpath, valueStr);
}


/**
 * FLAG_MIGRATE_RETURN
 */

void InitMigrateXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode, newnode;
	int guild, cohort;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].sp_geo_move == TRUE){

			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(parent, groupnode);
			switch(FunctGroupArray[guild].groupType){
				case AGE_STRUCTURED_BIOMASS:
				case AGE_STRUCTURED:
					for(cohort = 0; cohort <= adult_id; cohort++){
						newnode = xmlNewNode( NULL, cohortStrings[cohort]);
						xmlAddChild(groupnode, newnode);
					}
					break;
				case BIOMASS:
					/* Do nothing */
					break;
			}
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
void MigrateIOBoxXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	char tempStr[50];
    char *strPtr, *speciesStr, *lastLetter;
    FPTYPE *values = 0;
    int speciesIndex, b, index = 0;
    int adultIndex = -1; // default value.
    char xpath[100];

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

    if(adultIndex != -1)
    	sprintf(xpath, "/AtlantisBiology/MigrateIOBox/%s/%s/Migrate%d", speciesStr, cohortStrings[adultIndex], index + 1);
    else
    	sprintf(xpath, "/AtlantisBiology/MigrateIOBox/%s/Migrate%d", speciesStr,  index + 1);
	/* Now find the node and set the value */
	setNodeValue(doc, xpath, valueStr);
}


/**
	Want the XML for these parameter to be:
	<VerticalRecruitLocation>
		<FPL>
		</FPL>
	</VerticalRecruitLocation>
*/
void VerticalRecruitLocationXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	SpeciesXMLFunction(doc, str, valueStr, "/AtlantisBiology/VerticalRecruitLocation/");
}

/**
 * FLAG_MIGRATE_RETURN
 */
void InitKMIGXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	int guild;
	char xpath[50];
	char *str;
	int numMigrations;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].sp_geo_move == TRUE){

			sprintf(xpath, "/AtlantisBiology/FLAG_MIGRATE/%s", FunctGroupArray[guild].groupCode);
			str = getNodeValue(parent->doc, xpath);
			numMigrations = atoi(str);

			if(numMigrations > 0 && FunctGroupArray[guild].groupType == AGE_STRUCTURED){
				groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
				xmlAddChild(parent, groupnode);
			}
		}
	}
}

/**
	Want the XML for these parameter to be:
	<KMIG_DEN>
		<FPL>
		</FPL>
	</KMIG_DEN>
*/
void KMIGDENXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/KMIG_DEN/");
}

/**
	Want the XML for these parameter to be:
	<KMIG_SN>
		<FPL>
		</FPL>
	</KMIG_SN>
*/
void KMIGSNXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	char tempStr[20];

	strcpy(tempStr, str);
	tempStr[strlen(tempStr) - 2] = '\0';
	SpeciesLastXMLFunction(doc, tempStr, valueStr, "/AtlantisBiology/KMIG_SN/");
}

/**
	Want the XML for these parameter to be:
	<KMIG_RN>
		<FPL>
		</FPL>
	</KMIG_RN>
*/
void KMIGRNXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	char tempStr[20];

	strcpy(tempStr, str);
	tempStr[strlen(tempStr) - 2] = '\0';
	printf("tempStr = %s\n", tempStr);
	SpeciesLastXMLFunction(doc, tempStr, valueStr, "/AtlantisBiology/KMIG_RN/");
}


/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitHabitatXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	xmlNodePtr cohortnode;
	int guild;

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		switch(FunctGroupArray[guild].groupType){
		case BIOMASS: /* Do nothing */
			if(FunctGroupArray[guild].invert_type == SED_EP_FF
					|| FunctGroupArray[guild].invert_type == SED_EP_OTHER
					|| FunctGroupArray[guild].invert_type == MOB_EP_OTHER
					|| FunctGroupArray[guild].invert_type == LG_ZOO
					|| FunctGroupArray[guild].invert_type == LG_INF
					|| FunctGroupArray[guild].invert_type == PHYTOBEN)
				groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
				xmlAddChild(parent, groupnode);
			break;
		case AGE_STRUCTURED_BIOMASS:	/* Intentional follow through */
		case AGE_STRUCTURED:
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(parent, groupnode);
			cohortnode = xmlNewNode( NULL, "adult");
			xmlAddChild(groupnode, cohortnode);
			cohortnode = xmlNewNode( NULL, "juv");
			xmlAddChild(groupnode, cohortnode);
			break;
		}
	}
}

/**
	Want the XML for these parameter to be:
	<habitat>
		<FPL>
			<adult\>
			<juv\>
		</FPL>
	</habitat>
*/
void HabitatXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	char	*speciesStr, *temp;
	int		adultIndex = -1;
	char xpath[50];

	if (strstr(str, "juv") != NULL) {
		adultIndex = juv_id;
	} else if (strstr(str, "ad") != NULL) {
		adultIndex = adult_id;
	}
	speciesStr = strchr(str, '_');
	speciesStr++;

	// Check to see if there is another '_' - if so get the string after that.
	temp = strchr(speciesStr, '_');
	if (temp != NULL) {
		speciesStr = temp;
		speciesStr++;
	}

	if(adultIndex == -1){
		sprintf(xpath, "/AtlantisBiology/habitat/%s", speciesStr);
	}
	else{
		sprintf(xpath, "/AtlantisBiology/habitat/%s/%s", speciesStr, cohortStrings[adultIndex]);
	}
	/* Now find the node and set the value */
	setNodeValue(doc, xpath, valueStr);
}



/**
 *	\brief Create the XML structure to hold the popratio stock data.
 *
 *
 *	<popratioStock>
 *		<FPL>
 *			<cohort1>
 *				<stock1>
 *				</stock1>
 *			</cohor1>
 *		</FPL>
 *
 *	</popratioStock>
 *
 */
void InitPopRatioStockXML(MSEBoxModel *bm, xmlNodePtr parent){

	xmlNodePtr groupnode;
	xmlNodePtr cohortnode, stocknode;
	int guild, cohort, stock;
	char str[50];

	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			groupnode = xmlNewNode( NULL, FunctGroupArray[guild].groupCode);
			xmlAddChild(parent, groupnode);
			for(cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++){
				sprintf(str, "cohort%d", cohort + 1);
				cohortnode = xmlNewNode( NULL, str);
				xmlAddChild(groupnode, cohortnode);
				for(stock = 0; stock < bm->K_num_stocks_per_sp; stock++){
					sprintf(str, "stock%d", stock + 1);
					stocknode = xmlNewNode( NULL, str);
					xmlAddChild(cohortnode, stocknode);
				}
			}
		}
	}
}

void PopRatioStockXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	int cohortIndex, stockIndex;
	char *lastLetter;
	char speciesStr[50];
	int i;
	char tempStr[50];
	char xpath[50];

    strcpy(tempStr, str);
    lastLetter = tempStr + strlen(tempStr)-1;
    stockIndex = atoi(lastLetter);

    tempStr[strlen(tempStr) - strlen("popratioStock")-1] = '\0';

    // Get the species string section of the string.
    for (i = 0; isalpha(tempStr[i]); i++) {
        speciesStr[i] = tempStr[i];
    }
    speciesStr[i] = '\0';
    cohortIndex = atoi(tempStr + i);

    sprintf(xpath, "/AtlantisBiology/popratioStock/%s/cohort%d/stock%d", speciesStr, cohortIndex , stockIndex);
    /* Now find the node and set the value */
    setNodeValue(doc, xpath, valueStr);

}


void pStockXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	char *speciesStr;
	char xpath[100];
	int juvIndex = adult_id;

	speciesStr = strchr(str, '_');
	speciesStr++;

	// Check to see if this is a juv value.
	if (*speciesStr == 'j') {
		juvIndex = juv_id;
		speciesStr++;
	}
	sprintf(xpath, "/AtlantisBiology/pStock/%s/%s", speciesStr, cohortStrings[juvIndex]);

	/* Now find the node and set the value */
	setNodeValue(doc, xpath, valueStr);
}



void KDENRXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/KDENR/");
}


void recStockXMLFunction(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr){

	SpeciesLastXMLFunction(doc, str, valueStr, "/AtlantisBiology/recSTOCK/");
}

void parseFile(MSEBoxModel *bm, FILE *inputFP, xmlDocPtr doc, xmlNodePtr cur, char *tag, char *regEx, char *comment,
			   void (*initFP)(MSEBoxModel *bm, xmlNodePtr parent),
			   void (*fp)(MSEBoxModel *bm, xmlDocPtr doc, char *str, char *valueStr)) {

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

			if ( regexec ( & ( regBuffer ), varStr, elementsof ( pmatch ), pmatch, 0 ) == 0 ){
				fp(bm, doc, varStr, buf);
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

	createNode(fp, rootnode, "ecotest", "Debugging option. This flag indicates the messages printed to the log file.");

	/* Create the species param nodes */
	createSpeciesParamXML(bm, fp, rootnode,flag_id,"FLAG_FUNCTIONAL","^flag(j[A-Z]{3}|[A-Z]{2,3})$","");
	createSpeciesParamXML(bm, fp, rootnode,flagdem_id,"FLAG_PREFERRED_LOCATION_TREND","^flagdem","");
	createSpeciesParamXML(bm, fp, rootnode,flagplankfish_id,"FLAG_PLANKTIVORE","^flagplankfish","");
	createSpeciesParamXML(bm, fp, rootnode,isbird_id,"FLAG_ISBIRD","^isbird","");
	createSpeciesParamXML(bm, fp, rootnode,isshark_id,"FLAG_ISSHARK","^isshark","");
	createSpeciesParamXML(bm, fp, rootnode,ismammal_id,"FLAG_ISMAMMAL","^ismammal","");
	createSpeciesParamXML(bm, fp, rootnode,flagbearlive_id,"FLAG_BEARLIVE","^flagbearlive","");
	createSpeciesParamXML(bm, fp, rootnode,feed_while_spawn_id,"FLAG_FEED_WHILE_SPAWN","^feed_while_spawn","");
	createSpeciesParamXML(bm, fp, rootnode,flagtempsensitive_id,"FLAG_TEMPSENSITIVE","^flagtempsensitive","");
	createSpeciesParamXML(bm, fp, rootnode,flagmother_id,"FLAG_MOTHER","^flagmother","");
	createSpeciesParamXML(bm, fp, rootnode,flagrecruit_id,"FLAG_RECRUIT","^flagrecruit","");
	createSpeciesParamXML(bm, fp, rootnode,flagrecpeak_id,"FLAG_RECPEAK","^flagrecpeak","");
	createSpeciesParamXML(bm, fp, rootnode,flaglocalrecruit_id,"FLAG_LOCALRECRUIT","^flaglocalrecruit","");
	createSpeciesParamXML(bm, fp, rootnode,flagq10eff_id,"FLAG_Q10EFF","^flagq10eff","");
	createSpeciesParamXML(bm, fp, rootnode,predcase_id,"FLAG_PREDCASE","^predcase","");
	createSpeciesParamXML(bm, fp, rootnode,recover_start_id,"FLAG_RECOVERSTART","^recover_start","");
	createSpeciesParamXML(bm, fp, rootnode,Recruit_Period_id,"FLAG_RECRUIT_PERIOD","^Recruit_Period","");
	createSpeciesParamXML(bm, fp, rootnode,flagseperate_id,"FLAG_SEPERATE","^flagseperate","");
	createSpeciesParamXML(bm, fp, rootnode,habitat_dependent_id,"FLAG_HABITATDEPENDENT","_habdepend$","");
	createSpeciesParamXML(bm, fp, rootnode,ddepend_move_id,"FLAG_DEPEND_MOVE","_ddepend_move$","");
	createSpeciesParamXML(bm, fp, rootnode,Recruit_Time_id,"FLAG_RECRUIT_TIME","_Recruit_Time$","");

	createSpeciesParamXML(bm, fp, rootnode,spawn_period_id,"FLAG_SPAWN_PERIOD","_spawn_period$","");
	createSpeciesParamXML(bm, fp, rootnode,age_mat_id,"FLAG_AGE_MAT","_age_mat$","");
	createSpeciesParamXML(bm, fp, rootnode,catcheater_id,"FLAG_CATCHEATE","_catcheater$","");
	createSpeciesParamXML(bm, fp, rootnode,flagactive_id,"FLAG_ACTIVE","day$","");

	createSpeciesParamXML(bm, fp, rootnode,vla_T15_id,"FLAG_VLA_T15","vla_[A-Z]{2,3}_T15$","");
	createSpeciesParamXML(bm, fp, rootnode,Kcov_juv_id,"FLAG_KCOV_JUV","^Kcov_juv_","");
	createSpeciesParamXML(bm, fp, rootnode,Bcov_juv_id,"FLAG_BCOV_JUV","^Bcov_juv_","");
	createSpeciesParamXML(bm, fp, rootnode,Kcov_ad_id,"FLAG_KCOV_AD","^Kcov_ad_","");
	createSpeciesParamXML(bm, fp, rootnode,Bcov_ad_id,"FLAG_BCOV_AD","^Bcov_ad_","");
	createSpeciesParamXML(bm, fp, rootnode,KL_id,"FLAG_KL","^KL_([A-Z]{2,3})$","");
	createSpeciesParamXML(bm, fp, rootnode,KU_id,"FLAG_KU","^KU_([A-Z]{2,3})$","");
	createSpeciesParamXML(bm, fp, rootnode,KUP_id,"FLAG_KLP","^KLP_([A-Z]{2,3})$","");
	createSpeciesParamXML(bm, fp, rootnode,KLP_id,"FLAG_KUP","^KUP_([A-Z]{2,3})$","");
	createSpeciesParamXML(bm, fp, rootnode,KDEP_id,"FLAG_KDEP","^KDEP_([A-Z]{2,3})$","");
	createSpeciesParamXML(bm, fp, rootnode,KWSR_id,"FLAG_KWSR","^KWSR_","");
	createSpeciesParamXML(bm, fp, rootnode,KWRR_id,"FLAG_KWRR","^KWRR_","");
	createSpeciesParamXML(bm, fp, rootnode,recover_mult_id,"FLAG_RECOVER_MULT","^recover_mult_","");
	createSpeciesParamXML(bm, fp, rootnode,BHbeta_id,"FLAG_BHBETA","^BHbeta_","");
	createSpeciesParamXML(bm, fp, rootnode,BHalpha_id,"FLAG_BHALPHA","^BHalpha_","");
	createSpeciesParamXML(bm, fp, rootnode,Rbeta_id,"FLAG_RBETA","^Rbeta_","");
	createSpeciesParamXML(bm, fp, rootnode,Ralpha_id,"FLAG_RALPHA","^Ralpha_","");
	createSpeciesParamXML(bm, fp, rootnode,PP_id,"FLAG_PP","^PP_","");
	createSpeciesParamXML(bm, fp, rootnode,hta_id,"FLAG_HTA","^hta_","");
	createSpeciesParamXML(bm, fp, rootnode,htb_id,"FLAG_HTB","^htb_","");
	createSpeciesParamXML(bm, fp, rootnode,pR_id,"FLAG_PR","^pR_","");
	createSpeciesParamXML(bm, fp, rootnode,li_a_id,"FLAG_LI_A","^li_a_","");
	createSpeciesParamXML(bm, fp, rootnode,li_b_id,"FLAG_LI_B","^li_b_","");
	createSpeciesParamXML(bm, fp, rootnode,KA_id,"FLAG_KA","^KA_","");
	createSpeciesParamXML(bm, fp, rootnode,KB_id,"FLAG_KB","^KB_","");
	createSpeciesParamXML(bm, fp, rootnode,KSPA_id,"FLAG_KSPA","^KSPA_","");
	createSpeciesParamXML(bm, fp, rootnode,FSP_id,"FLAG_FSP","^FSP_[A-Z]{2,3}$","");
	createSpeciesParamXML(bm, fp, rootnode,vlb_id,"FLAG_VLB","^vlb_","");
	createSpeciesParamXML(bm, fp, rootnode,max_move_temp_id,"FLAG_MAX_MOVE_TEMP","_max_move_temp$","");
	createSpeciesParamXML(bm, fp, rootnode,min_move_temp_id,"FLAG_MIN_MOVE_TEMP","_min_move_temp$","");
	createSpeciesParamXML(bm, fp, rootnode,log_mult_id,"FLAG_LOG_MULT","_log_mult$","");
	createSpeciesParamXML(bm, fp, rootnode,min_spawn_temp_id,"FLAG_MIN_SPAWN_TEMP","_min_spawn_temp$","");
	createSpeciesParamXML(bm, fp, rootnode,max_spawn_temp_id,"FLAG_MAX_SPAWN_TEMP","_max_spawn_temp$","");
	createSpeciesParamXML(bm, fp, rootnode,AgeClassSize_id,"FLAG_AGECLASSSIZE","_AgeClassSize$","");
	createSpeciesParamXML(bm, fp, rootnode,E1_id,"FLAG_E","^E_([A-Z]{2,3})$","");
	createSpeciesParamXML(bm, fp, rootnode,E2_id,"FLAG_EPLANT","^EPlant_","");
	createSpeciesParamXML(bm, fp, rootnode,E3_id,"FLAG_EDL","^EDL_([A-Z]{2,3})$","");
	createSpeciesParamXML(bm, fp, rootnode,E4_id,"FLAG_EDR","^EDR_([A-Z]{2,3})$","");
	createSpeciesParamXML(bm, fp, rootnode,FDMort_id,"FLAG_FDM","^FDM_([A-Z]{2,3}$)","");
	createSpeciesParamXML(bm, fp, rootnode,FDG_id,"FLAG_FDG","^FDG_([A-Z]{2,3})$","");
	createSpeciesParamXML(bm, fp, rootnode,Speed_id ,"FLAG_SPEED","^Speed_","");
	createSpeciesParamXML(bm, fp, rootnode,FDGDL_id ,"FLAG_FDGDL","^FDGDL_","");
	createSpeciesParamXML(bm, fp, rootnode,FDGDR_id,"FLAG_FDGDR","^FDGDR_","");

	createSpeciesCohortParamXML(bm, fp, rootnode,num_migrate_id,"FLAG_MIGRATE","Migrate$","");
	createSpeciesCohortParamXML(bm, fp, rootnode,Time_Spawn_id,"FLAG_TIME_SPAWN","_Time_Spawn$","");
	createSpeciesCohortParamXML(bm, fp, rootnode,mQ_T15_id,"FLAG_ML_T15","^mL_","");
	createSpeciesCohortParamXML(bm, fp, rootnode,jmL_T15_id,"FLAG_JML_T15","^jmL_","");
	createSpeciesCohortParamXML(bm, fp, rootnode,mL_T15_id,"FLAG_MQ_T15","^mQ_","");
	createSpeciesCohortParamXML(bm, fp, rootnode,jmQ_T15_id,"FLAG_JMQ_T15","^jmQ_","");


	parseFile(bm, fp, doc, rootnode, "VerticalDistribution", "^VERTday|^VERTnight", "Vertical Distribution", InitVertDistributionXML, VERTXMLFunction);
	parseFile(bm, fp, doc, rootnode, "VertebrateFoodAvail", "^pPREY[12]", "Vertebrate food availability", InitspVertEatXML, spVERTEatXMLFunction);
	parseFile(bm, fp, doc, rootnode, "InvertebrateFoodAvail", "^pPREY[A-Z]", "Invertebrate food availability", InitspInvertEatXML, spInvertEatXMLFunction);
	parseFile(bm, fp, doc, rootnode, "SeasonalDistribution", "^F.*_S[1234]$|^F.*_S[1234]juv$", "Seasonal distribution", InitVertSeasonalDistXML, VertSeasonalDistXMLFunction);
	parseFile(bm, fp, doc, rootnode, "RecruitDistribution", "_recruit_hdistrib$", "Recruit distribution", InitSpeciesXML, VertRecruitDistXMLFunction);
	parseFile(bm, fp, doc, rootnode, "StockStructure", "[A-Z]{2,3}_stock_struct$", "Stock Structure", InitSpeciesXML, StockStructureXMLFunction);
	parseFile(bm, fp, doc, rootnode, "VerticalStockStructure", "[A-Z]{2,3}_vert_stock_struct$", "Vertical Stock Structure", InitSpeciesXML, VertStockStructureXMLFunction);
	parseFile(bm, fp, doc, rootnode, "AgeDietAvail", "^p_(ZG|ZL|ZM|BC|BD|BF|BG|BM).*[^a-z]$", "Age Diet Avail", InitDietAvailXML, AgeDietXMLFunction);
	parseFile(bm, fp, doc, rootnode, "ClearanceRate", "^C_[A-Z]+[^_]$", "Clearance Rate", InitSpeciesXML, ClearanceRateXMLFunction);

	parseFile(bm, fp, doc, rootnode, "VertebrateGrowthRate", "^mum_[A-Z]+[^_]$", "Vertebrate Growth Rate", InitSpeciesXML, GrowthRateXMLFunction);
	parseFile(bm, fp, doc, rootnode, "SpawningProportion", "^FSPB_", "Proportion of the population (per age) spawning", InitSpeciesXML, SpawningProportionXMLFunction);
	//parseFile(bm, fp, doc, rootnode, "ImplicitMortalityRate", "^mS_SB|^mS_FD", "Static seabird and mammal induced mortality of each fish group, per quarter, d-1", InitImplicitMortalityRateXML, ImplicitMortalityRateXMLFunction);


	parseFile(bm, fp, doc, rootnode, "MigrateIOBox", "^MigIOBox_", "Proportion from each box in the model that exit when group migrates out of the model domain (default value will be 0.0 except for the few cells along the boundary where the group can flow out of the model. Juv stands for juveniles and ad for adults (treated seperately in the model so separate entries for them are given here)", InitMigrateIOBoxXML, MigrateIOBoxXMLFunction);

	parseFile(bm, fp, doc, rootnode, "MigrateReturn", "_Migrate_Return$", "Day of year the functional group returns to the model domain", InitMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, doc, rootnode, "MigratePeriod", "_Migrate_Period$", "Period of time migrating group exits/enters over", InitMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, doc, rootnode, "MigrateTime", "_Migrate_Time$", "Day of year the functional group leaves to the model domain", InitMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, doc, rootnode, "MigrateStockReturn", "_ReturnStock$", "Migration return stock - set value to the integer number identifiying the stock the immigrating individuals enter. If set to 0 then the returning individuals will be spread uniformly across all stocks.", InitMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, doc, rootnode, "MigrateProportionIncrease", "_FSMG$", "Proportional increases in size while outside model domain", InitMigrateXML, MigrateReturnXMLFunction);
	parseFile(bm, fp, doc, rootnode, "MigrateSurvivorshipProportion", "_FSM$", "external/migration survivorship - proportion of migrating biomass that return to the model domain", InitMigrateXML, MigrateReturnXMLFunction);

//
////	parseFile(bm, fp, doc, rootnode, "VerticalRecruitLocation", "_recruit_vdistrib", "Recruit location vertical distibutions - uses appropriate VERTday or VERTnight entry from movement parameters above", InitSpeciesXML, VerticalRecruitLocationXMLFunction);
//	parseFile(bm, fp, doc, rootnode, "KMIG_DEN", "^KMIGa_[A-Z]{2,3}$", "Numbers of each group that begin outside the model domain and must migrate in during the first year", InitKMIGXML, KMIGDENXMLFunction);
//	parseFile(bm, fp, doc, rootnode, "KMIG_SN", "^KMIGa_[A-Z]{2,3}sn$", "Reserve weights for each age group that begin outside the model domain and must migrate in during the first year", InitKMIGXML, KMIGSNXMLFunction);
//	parseFile(bm, fp, doc, rootnode, "KMIG_RN", "^KMIGa_[A-Z]{2,3}rn$", "Structural weights for each age group that begin outside the model domain and must migrate in during the first year", InitKMIGXML, KMIGRNXMLFunction);

	//parseFile(bm, fp, doc, rootnode, "habitat", "habitat", "Vectors indicating which habitats each group prefers. 1=group lives on the habitat, 0=not present. The list of habitats are BFS, BFF, BFD, MA, SG, MB, reef, flat, soft, canyon", InitHabitatXML, HabitatXMLFunction);
	//parseFile(bm, fp, doc, rootnode, "popratioStock", "popratioStock[1234]$", "Vectors of pre-existing age distirbutions (how numbers within age class are split up by years in that class)", InitPopRatioStockXML, PopRatioStockXMLFunction);
	//parseFile(bm, fp, doc, rootnode, "popratioStock", "popratioStock[1234]$", "Vectors of pre-existing age distirbutions (how numbers within age class are split up by years in that class)", InitPopRatioStockXML, PopRatioStockXMLFunction);



	//parseFile(bm, fp, doc, rootnode, "pStock", "^pSTOCK_","Variable availability per stock", InitAdJuvVertSpeciesXML, pStockXMLFunction);

	//parseFile(bm, fp, doc, rootnode, "KDENR", "^KDENR_([FSRW]|PIN)","Total number of new recruits for the year (used if recruit flag is set to 1)  or number produced per adult (used if recruit flag is set to 12)", InitSpeciesXML, KDENRXMLFunction);

	//parseFile(bm, fp, doc, rootnode, "recSTOCK", "^recSTOCK_","Stock specific recruitment scalars - to represent differential recruitment effectiveness for different stocks. Maybe contributing factor for regional differences in stock size, but required in calibration occassionally. If don't believe there is stock specific differences set array cell contents to 1.0", InitSpeciesXML, recStockXMLFunction);




	/* Save to the output file */
	xmlSaveFile(outputFileName, doc);
	xmlFreeDoc(doc);
	fclose(fp);

	/* Shutdown libxml */
    xmlCleanupParser();

	return;
}



