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
	SAMPLE_EPI = 3,
	SAMPLE_EPI_FIRST = 4
} SAMPLING_LOCATIONS;


typedef enum {
	NORMAL_GUIDELINES = 0,
	SEASONAL_GUIDELINES = 1,
	NON_EVEN_GUIDELINES = 2, /* Possible not the best name - will try to come up with a better one */
	NON_EVEN_GUIDELINES_REVERSED = 3, /* Possible not the best name - will try to come up with a better one */
	SEAGRASS_GUIDELINES = 4,
	SEAGRASS_COMP_GUIDELINES = 5

} GUIDELINE_TYPE;


typedef enum {
	AGGREGATION_AVERAGE = 0,
	AGGREGATION_MIN = 1,
	AGGREGATION_MAX = 2

} AGGREGATION_TYPE;


typedef enum {
	IND_VERY_GOOD = 0,
	IND_GOOD = 1,
	IND_SAT = 2,
	IND_POOR = 3,
	IND_VERY_POOR = 4

} INDICATOR_GRADES;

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


	double *regionMinDistance;
	double *regionMaxDistance;


	/* The guideline values mapped to boxes. This is calculated based on regionGuidelines and regionBoxContributions values.*/
	double *boxGuidelines;

	double *boxMinDistance;
	double *boxMaxDistance;

	/* The samping values */
	double **boxSamples;
	double *yearlyBoxAverage;	/* The yearly averages of the measures */
	double *yearlyRegionAverage;	/* The yearly averages of the measures */


	double *boxIndices;	/* The actual box measure indices - these will be values between 0 - 1 */
	double *regionIndices;	/* The actual region measure indices - these will be values between 0 - 1 */
	double wOHIndex;	/* The whole of harbour measures - these will be values between 0 - 1 */


	/**
	 * These values are associated with seagrass indicators. *
	 *
	 */

	double **baselineSamples;
	int numBaselineSamples;
	int baselineSampleIndex;
	double ***baselineSpeciesCompSamples;
	int **speciesTracers;
	char **species1Names;
	char **species2Names;
	int numSpecies1;
	int numSpecies2;

	int numCVClassifications;	/* The number of CV classifications - this will typically be 1 less than the numbe of classifications.*/
	double *cvClassifications;	/* The boundarys of the CV classifications */


	double *boxBaselines;
	int *boxClassifications;

	int num_classifications;
	double **classificationRanges;

	double scoreRange[5];
	double scoreLowerBound[5];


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

	double burnInPeriod; /* baseline burn in period */
	int burnInComplete;
	double baselineSampleFreq; /* baseline sample frequency*/
	double nextBaselineSampleTime;

	int numSamples;

	int numRegions;
	ReportCardRegions *regions;
	/* values read in from input file - mapping boxes to regions - used to calculate guideline values for each box */
	double **regionBoxContributions;
	int *includeBox;

	char boxReportCardCDFFileName[2000];
	int boxReportCardCDFFile;
	int boxReportCardCDFDump;

	char regionReportCardCDFFileName[2000];
	int regionReportCardCDFFile;
	int regionReportCardCDFDump;

	char regionsBGMFileName[2000];

	int yearlyOutput;

}ReportCard;



#endif /* ATREPORTCARDLIB_H_ */
