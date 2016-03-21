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
	SEDIMENT = 1,
	WC_AVERAGE = 2,
	SAMPLE_EPI = 3
} SAMPLING_LOCATIONS;


typedef enum {
	NORMAL_GUIDELINES = 0,
	SEASONAL_GUIDELINES = 1
} GUIDELINE_TYPE;


typedef enum {
	AGGREGATION_AVERAGE = 0,
	AGGREGATION_MIN,
	AGGREGATION_MAX

} AGGREGATION_TYPE;

typedef struct{

	char regionName[2000];

	/* % conribution from each box */
	double *boxContributions;

}ReportCardRegions;

typedef struct{
	char measureName[2000];
	int numTracers;
	char **tracerNames;
	int *tracerIndicies;

	SAMPLING_LOCATIONS samplingLocation;
	GUIDELINE_TYPE guidelineType;
	char units[2000];

	/* The value per region  - this is read in from the input file.*/
	double *regionGuidelines;

	double *regionGuidelines_Season1;
	double *regionGuidelines_Season2;


	/* The guideline values mapped to boxes. This is calculated based on regionGuidelines and regionBoxContributions values.*/
	double *boxGuidelines;

	/* The samping values */
	double **boxSamples;
	double *yearlyBoxAverage;	/* The yearly averages of the measures */
	double *yearlyRegionAverage;	/* The yearly averages of the measures */


	double *boxIndices;	/* The actual box measure indices - these will be values between 0 - 1 */
	double *regionIndices;	/* The actual region measure indices - these will be values between 0 - 1 */
	double wOHIndex;	/* The whole of harbour measures - these will be values between 0 - 1 */


}ReportMeasure;


typedef struct{
	char name[2000];
	int numMeasures;
	char **measureNames;
	int *measureIndicies;

	AGGREGATION_TYPE aggregationType;

	double *boxIndices;	/* The actual box sub-indicator indices - these will be values between 0 - 1 */
	double *regionIndices;	/* The actual region sub-indicator indices - these will be values between 0 - 1 */
	double wOHIndex;	/* The whole of harbour measures - these will be values between 0 - 1 */

}ReportSubIndicator;



typedef struct{
	char name[2000];
	int numSubIndicators;
	char **subIndicatorNames;
	int *subIndicatorIndicies;

	AGGREGATION_TYPE aggregationType;


	double *boxIndices;	/* The actual box indicator indices - these will be values between 0 - 1 */
	double *regionIndices;	/* The actual region indicator indices - these will be values between 0 - 1 */
	double wOHIndex;	/* The whole of harbour measures - these will be values between 0 - 1 */

}ReportIndicator;


typedef struct{

	/* total number of measures */
	int numMeasures;
	ReportMeasure *measures;


	/* total number of sub-indicators */
	int numSubIndicators;
	ReportSubIndicator *subIndicators;

	/* total number of sub-indicators */
	int numIndicators;
	ReportIndicator *indicators;

	/* frequency of the sampling - read in from input file */
	double samplingFrequency;
	double nextSampleTime;

	int numSamples;

	int numRegions;
	ReportCardRegions *regions;
	/* values read in from input file - mapping boxes to regions - used to calculate guideline values for each box */
	double **regionBoxContributions;

	char boxReportCardCDFFileName[2000];
	int boxReportCardCDFFile;
	int boxReportCardCDFDump;

	char regionReportCardCDFFileName[2000];
	int regionReportCardCDFFile;
	int regionReportCardCDFDump;

	char regionsBGMFileName[2000];

}ReportCard;



#endif /* ATREPORTCARDLIB_H_ */
