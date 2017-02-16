/**
 * \file atmigration.c
 * \brief Processes for representing migration outside the model domain
 * \ingroup atEcology
 * \author Beth Fulton 	18/12/2016 CSIRO Marine Laboratories,  2005
 *
 *
 * 	Determines timing of migration that will execute in main biological code
 *
 * <b>Revisions:</b>
 */
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <atecology.h>

/**
 *	\brief This routine resets annual or multiyear migration processes (done 1st day of the year)
 *	It is called by main() in the transport module.
 *
 *	For each active vertebrate and immigrating invert:<br>
 *	<ul>
 *	<li>Populate the MigrateAway and MigrateReturn arrays.</li>
 *	</ul>
 *	@param t  current time  (seconds)
 *	@param dt time range
 *	@param llogfp The model log file
 *
 *  Outputs :
 *  New migration times
 *
 * Calculate the migration dates of the given species, cohort and migrationID combination.
 * The resulting values are stored in the Leave_now and Return_Now arrays (used to be MigrateAway and MigrateBack).
 * If the species is the bm->which_Check species and we are debuging this code messages
 * are written to the log file.
 *
 *
 */

void Init_Migration(MSEBoxModel *bm, FILE *llogfp, int do_debug, int sp) {
    int startyr = 0;
    int endyr = (int) (ceil((bm->tstop - bm->tstart) / (365.0 * 86400.0)));
    double temp3, temp4, real_mig_length;
    int num_mig = FunctGroupArray[sp].speciesParams[num_migrate_id];
    int nmig, yr, migrationID, currentID, cohort, stage, sp_migrate, sp_Migrate_Time, sp_Migrate_Return,
        start_with_return, sp_Migrate_Years, this_YearsAway, mig_window, counter, this_currentID, potential_end_time,
        time_return, VarTime3, VarTime4, iyr, this_on_is_needed, mig_starts_this_year, mig_ends_this_year;
    
    if (!bm->TofY && bm->flagday && bm->dayt == 0) {
    	/* Pre-plan all migrations */
        for (yr = startyr; yr <= endyr; yr++) {
            for(migrationID = 0; migrationID < FunctGroupArray[sp].speciesParams[num_migrate_id]; migrationID++){
                currentID = (yr * FunctGroupArray[sp].speciesParams[num_migrate_id]) + migrationID;

                for (cohort = 0; cohort < (FunctGroupArray[sp].numCohortsXnumGenes); cohort++) {
                    stage = FunctGroupArray[sp].cohort_stage[cohort];
                        
                    sp_migrate = FALSE;
                    MIGRATION[sp].Leave_Now[cohort][currentID] = MAXINT;
                    MIGRATION[sp].Return_Now[cohort][currentID] = MAXINT;

                    /* If the period of this migration is not positive then move on to the next migration */
                    if (MIGRATION[sp].Period[stage][migrationID] > 0)
                        sp_migrate = TRUE;
                        
                    sp_Migrate_Time = (int) (MIGRATION[sp].StartDay[stage][migrationID]);
                    sp_Migrate_Return = (int) (MIGRATION[sp].EndDay[stage][migrationID]);
                        
                    /* Check for zero length migrations */
                    if (sp_Migrate_Time < sp_Migrate_Return) {
                        real_mig_length = sp_Migrate_Return - sp_Migrate_Time;
                        start_with_return = 0;
                    } else if (sp_Migrate_Time > sp_Migrate_Return) {
                        real_mig_length = sp_Migrate_Return + 364 - sp_Migrate_Time;
                        start_with_return = 1;
                    } else {
                        real_mig_length = 0;
                        start_with_return = 0;
                    }

                    if(FunctGroupArray[sp].speciesParams[multiyr_mig_id]) {
                        sp_Migrate_Years = (int) (MIGRATION[sp].YearsAway[stage][migrationID]);
                        this_YearsAway = sp_Migrate_Years;
                    } else {
                        sp_Migrate_Years = 0;
                        this_YearsAway = 1;
                            
                        /* If single year migrations and real_mig_length value is not greater than one move onto the next migration */
                        if (fabs(real_mig_length) <= 1)
                            sp_migrate = FALSE;
                    }
                        
                    if (sp_migrate == TRUE) {
                        mig_window = 14;

                        /* Add wobble to dates if required */
                        if (bm->flagrandom) {
                            temp3 = drandom(-mig_window, mig_window);
                            if (temp3 < 0.0)
                                VarTime3 = (int) (ceil(temp3 - 0.5));
                            else
                                VarTime3 = (int) (floor(temp3 + 0.5));
                        
                            temp4 = drandom(-mig_window, mig_window);
                            if (temp4 < 0.0)
                                VarTime4 = (int) (ceil(temp4 - 0.5));
                            else
                                VarTime4 = (int) (floor(temp4 + 0.5));
                        } else {
                            VarTime3 = 0;
                            VarTime4 = 0;
                        }
                            
                        
                        if (start_with_return && !yr) {
                            // Start with returns so have those come in first then proceed as normal
                            for (counter = 0; counter < this_YearsAway; counter++) {
                                this_currentID = currentID + counter * FunctGroupArray[sp].speciesParams[num_migrate_id];
                                MIGRATION[sp].Leave_Now[cohort][this_currentID] = -1; // As already away

                                MIGRATION[sp].Leave_Now[cohort][this_currentID] = sp_Migrate_Time - 364; // As already away
                                //MIGRATION[sp].Leave_Now[cohort][this_currentID] = sp_Migrate_Time + VarTime3;
                                MIGRATION[sp].Return_Now[cohort][this_currentID] = sp_Migrate_Return + VarTime4; // Assume all the initial multi-yr ones come in on same day
                            }
                        } else {
                        	//this_currentID = currentID;
                            if (start_with_return ) {
                                this_currentID = currentID + FunctGroupArray[sp].speciesParams[num_migrate_id] * this_YearsAway; // So have made room for the returns in first year
                            } else {
                                this_currentID = currentID;
                            }

                            this_currentID = currentID;
                                
                            MIGRATION[sp].Leave_Now[cohort][this_currentID] = sp_Migrate_Time + VarTime3 + yr * 365;  // So start day for year being dealt with
                            if (start_with_return){

                            	MIGRATION[sp].Leave_Now[cohort][this_currentID] = MIGRATION[sp].Leave_Now[cohort][this_currentID] - 365;
                            }
                            if(FunctGroupArray[sp].speciesParams[multiyr_mig_id]) {
                                potential_end_time = sp_Migrate_Time + VarTime3 + yr * 365 + sp_Migrate_Years * 365;
                                time_return = (int)(365 * floor(potential_end_time/365)) + sp_Migrate_Return + VarTime4;  // So get year return and then add on the return day of year to get the final return date
                            } else {
                                //time_return = sp_Migrate_Time + VarTime3 + yr * 365 +  real_mig_length; // Annual migrations so its start time + period away
                                time_return = sp_Migrate_Return + VarTime3 + yr * 365;// real_mig_length; // Annual migrations so its start time + period away

//                                if (start_with_return){
//                                	time_return = time_return - 366;
//                                }

                            }
                        
                            MIGRATION[sp].Return_Now[cohort][this_currentID] = time_return;
                        }

//                        fprintf(bm->logFile, "yr = %d, this_currentID= %d\n",yr, this_currentID);
//                        fprintf(llogfp, "Time: %e, sp: %s-%d, leave = %d, return = %d, this_currentID = %d, start_with_return= %d\n",
//                        		bm->dayt, FunctGroupArray[sp].groupCode, cohort, MIGRATION[sp].Leave_Now[cohort][this_currentID],
//								MIGRATION[sp].Return_Now[cohort][this_currentID], this_currentID,
//								start_with_return);

                        //if ((do_debug && (sp == bm->which_check)) || (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop)) {
                        if(sp == bm->which_check){
                            fprintf(llogfp, "Time: %e, sp: %s-%d, MigrateAway%d: %d, MigrateBack%d: %d (migwindow%d: %d, VarTime3: %d, sp_Migrate%d_Time: %d, VarTime4: %d, sp_Migrate%d_Return: %d)\n",
                                    bm->dayt, FunctGroupArray[sp].groupCode, cohort, this_currentID,
                                    MIGRATION[sp].Leave_Now[cohort][this_currentID], this_currentID,
                                    MIGRATION[sp].Return_Now[cohort][this_currentID], this_currentID, mig_window, VarTime3,
                                    this_currentID, sp_Migrate_Time, VarTime4, this_currentID, sp_Migrate_Return);
                        }
                    }
                }
            }
        }
    }
    
    /** Each year find MIGRATION[sp].check_queue_start[cohort] and MIGRATION[sp].check_queue_end[cohort] for this next year **/
    for (cohort = 0; cohort < (FunctGroupArray[sp].numCohortsXnumGenes); cohort++) {
        stage = FunctGroupArray[sp].cohort_stage[cohort];
        
        MIGRATION[sp].check_queue_start[cohort] = MAXINT;
        MIGRATION[sp].check_queue_end[cohort] = 0;
        
        for(migrationID = 0; migrationID < MIGRATION[sp].num_in_queue; migrationID++) {
            iyr = floor (migrationID / num_mig);
            nmig = migrationID;
            if (iyr) { // If greater than first yr need to interate down to get correct migraiton to consider for Period reads
                nmig = migrationID - iyr * num_mig;
            }
            this_on_is_needed = 0;
            mig_starts_this_year = 0;
            mig_ends_this_year = 0;
        
            // First check for any that started in the past and end in the future
            if ((MIGRATION[sp].Leave_Now[cohort][migrationID] <= bm->dayt) && ((MIGRATION[sp].Return_Now[cohort][migrationID] + MIGRATION[sp].Period[stage][nmig]) >= bm->dayt))
                this_on_is_needed = 1;
                
            // Check for starts in next year
            if ((MIGRATION[sp].Leave_Now[cohort][migrationID] >= bm->dayt) && (MIGRATION[sp].Leave_Now[cohort][migrationID] >= (bm->dayt + 365.0)))
                mig_starts_this_year = 1;
                
            // Check for ends in next year
            if ((MIGRATION[sp].Return_Now[cohort][migrationID] >= bm->dayt) && (MIGRATION[sp].Return_Now[cohort][migrationID] >= (bm->dayt + 365.0)))
                mig_ends_this_year = 1;
                
                
            if (this_on_is_needed || mig_starts_this_year || mig_ends_this_year) {
                if (migrationID < MIGRATION[sp].check_queue_start[cohort])
                    MIGRATION[sp].check_queue_start[cohort] = migrationID;
                if (migrationID > MIGRATION[sp].check_queue_end[cohort])
                    MIGRATION[sp].check_queue_end[cohort] = migrationID;
            }
        }
    }
}
