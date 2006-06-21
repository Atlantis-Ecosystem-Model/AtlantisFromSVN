/*********************************************************************

    File:           win32.h
    
    Created:        1997/1998
    
    Author:         Adam Davidson
                    CSIRO Division of Oceanography
    
    Purpose:        Creates two functions which were system functions
					under the Solaris (unix) version of the c complier
					but not under the Win32 version
    
   Revisions:		None

*********************************************************************/

int strncasecmp(const char *s1, const char *s2, int n); 
int strcasecmp(const char *s1, const char *s2); 