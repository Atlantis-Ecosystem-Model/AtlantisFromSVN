/**
 * \defgroup atEcology atEcology
 * \brief The ecology library of the Atlantis ecosystem model.
 *
 *
 *
 */

#ifndef ATECONOMICLIB_H_
#define ATECONOMICLIB_H_

void Economic_Init(MSEBoxModel *bm, FILE *llogfp);
void Economic_Free(MSEBoxModel *bm);

void Economic_Annual(MSEBoxModel *bm, FILE *llogfp);
void Economics(MSEBoxModel *bm, FILE *llogfp);

void Economic_Output_Indices(MSEBoxModel *bm, FILE *llogfp);
void Economic_Output_Meas(MSEBoxModel *bm);
void Economic_Output_Temporal_Catches(MSEBoxModel *bm);
void Economic_Output_Effort_Schedule(MSEBoxModel *bm);
void Economic_Output_Port_Meas(MSEBoxModel *bm);
void Economic_Output_Realised_Schedule(MSEBoxModel *bm);
void Economic_Output_Trades(MSEBoxModel *bm);

void Economic_Skip_Thru(MSEBoxModel *bm, int month, FILE *llogfp);

#endif /*ATECOLOGYLIB_H_*/
