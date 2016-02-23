/*
 * atReportCardLib.h
 *
 *  Created on: 23/02/2016
 *      Author: bec
 */

#ifndef ATREPORTCARDLIB_H_
#define ATREPORTCARDLIB_H_


typedef enum {
	SURFACE = 0,
	SEDIMENT,
	WC_AVERAGE,
	SAMPLE_EPI
} SAMPLING_LOCATIONS;


typedef enum {
	SUM = 0,
	AVERAGE
} SAMPLING_TYPE;


typedef struct{

	char regionName[2000];

	/* % conribution from each box */
	double *boxContributions;

}ReportCardRegions;

typedef struct{
	char *measureName;
	int numTracers;
	char **tracerNames;

	SAMPLING_LOCATIONS samplingLocation;
	SAMPLING_TYPE samplingType;



	/* The value per region  - this is read in from the input file.*/
	double *regionGuidelines;

	/* The guideline values mapped to boxes. This is calculated based on regionGuidelines and regionBoxContributions values.*/
	double *boxGuidelines;

	/* The samping values */
	double *boxSamples;



}ReportMeasure;



typedef struct{

	/* total number of measures */
	int numMeasures;
	ReportMeasure *measures;

	/* frequency of the sampling - read in from input file */
	double samplingFrequency;

	int numRegions;
	ReportCardRegions *regions;
	/* values read in from input file - mapping boxes to regions - used to calculate guideline values for each box */
	double **regionBoxContributions;

}ReportCard;



#endif /* ATREPORTCARDLIB_H_ */
