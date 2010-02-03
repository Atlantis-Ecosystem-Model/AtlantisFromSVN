/**
 *   atbiolParamIO.h is a header file in the atEcolohuModuel of Atlantis. This is used to define the
 *   functions and variables associated with the IO interface of the atEcologyModule.
 *
 *   Author: Bec Gorton
 *   CSIRO Marine Laboratories
 *   2009
 *
 *   Revisions:
 *
 *		03-02-2009 Bec Gorton
 * 		Simplified the species parameters code. The number of species parameters read in is now defined in
 * 		the atlantisboxmodel.h header file
 *
 *   	22-04-2009 Bec Gorton
 *   	Added the functions that are used to load the input variables from the XML input file.
 *
 *   	06-07-2009 Bec Gorton
 *  	Moved the definition of the FunctGroupStructure into the atlantisUtil lib.
 */
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>


