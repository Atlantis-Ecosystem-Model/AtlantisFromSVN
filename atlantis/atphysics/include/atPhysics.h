/*******************************************************************//**
\file
\brief Header file for the physics module.

    File:           atPhysics.h

    Created:		19/12/2008

    Author:         Bec Gorton
                    CSIRO

    Purpose:       	Header file for the physics module.

    Arguments:      See below

    Returns:        void

    Revisions:      24-07-2009 Bec Gorton
					Added the atlantisUtil header file to this file so that we can use the array functions defined in the atlantisUtil lib.

*********************************************************************/

#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>

/* Functions to deal with the allocation and freeing of the atPhysicsStructure */
void allocatePhysicsModule(MSEBoxModel *bm);
void freePhysicsStruct(MSEBoxModel *bm);

void freeTempSalt(MSEBoxModel *bm);
