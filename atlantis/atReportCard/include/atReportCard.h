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
void Write_Report_Card(MSEBoxModel *bm);
#endif /* ATBROKERLINK_H_ */
