/*
 * atReportCard.h
 *
 *  Created on: Feb 23, 2016
 *      Author: bec
 */

#ifndef ATREPORTCARD_H_
#define ATREPORTCARD_H_

void Report_Card_Init(MSEBoxModel *bm, char *fileName);
void Report_Card_Free(MSEBoxModel *bm);


int Read_Report_Card_XML(MSEBoxModel *bm, char *fileName) ;
void Report_Card_Sample(MSEBoxModel *bm);
void Yearly_Report_Card_Calculations(MSEBoxModel *bm);

void Init_Write_Report_Card(MSEBoxModel *bm);
void Close_Report_Card_Files(MSEBoxModel *bm);
void Write_Report_Card(MSEBoxModel *bm);
void Write_Annual_Report_Card_Data(MSEBoxModel *bm);

/** Netcdf output */

int Create_Box_Report_Card_DataFile(char *destFolder, char *name, MSEBoxModel *bm);
void Write_Box_Report_Card_Data(int fid, int dump, MSEBoxModel *bm);

int Create_Region_Report_Card_DataFile(char *destFolder, char *name, MSEBoxModel *bm);
void Write_Region_Report_Card_Data(int fid, int dump, MSEBoxModel *bm);

void Set_Region_Guildlines(MSEBoxModel *bm);

void Report_Card_Baseline_Sample(MSEBoxModel *bm);
void Report_Card_Calculate_Baseline(MSEBoxModel *bm);

#endif /* ATBROKERLINK_H_ */
