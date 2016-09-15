/*********************************************************************
 
 File:           sort.c
 
 Created:        Sat Nov 15 17:35:00 EST 2015
 
 Author:         Beth Fulton
 CSIRO Oceans & Atmosphere
 
 Purpose:	    Sorting of arrays - code from Numerical Recipes
 
 Revisions:      none
 
 *********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "sjwlib.h"


void sort_2darray_descending(double **array, int na, int nb){
    
    
    
    
}

void sort_2darray_asscending(double **array, int na, int nb){
    
    
    
    
}

void sort_1darray_descending(double *array, int n){
    int i, j;
    double a;
    
    for (i = 0; i < n; ++i) {
        for (j = i + 1; j < n; ++j) {
            if (array[i] < array[j]) {
                a = array[i];
                array[i] = array[j];
                array[j] = a;
            }
        }
    }
    
    return;
    
}

void sort_1darray_asscending(double *array, int n){
    int i, j;
    double a;
    
    for (i = 0; i < n; ++i) {
        for (j = i + 1; j < n; ++j) {
            if (array[i] > array[j]) {
                a = array[i];
                array[i] = array[j];
                array[j] = a;
            }
        }
    }
    
    return;
    
}
