/*
 * atCLAMLinkModule.c
 *
 *  Created on: 23/11/2009
 *      Author: bec
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>

#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpathInternals.h>
#include <libxml/xpath.h>
#include <atXMLUtil.h>
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>


void allocateCLAMLinkModule(MSEBoxModel *bm){

    bm->atCLAMLinkModule = (atCLAMAtlantisLinkStructure *)malloc(sizeof(atCLAMAtlantisLinkStructure));
}

void freeCLAMLinkModule(MSEBoxModel *bm){


    free(bm->atCLAMLinkModule);
}
