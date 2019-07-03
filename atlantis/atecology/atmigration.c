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
    int yr, migrationID, currentID, stage, sp_migrate, sp_Migrate_Time, sp_Migrate_Return,
        start_with_return, sp_Migrate_Years, this_YearsAway, mig_window, counter, this_currentID, potential_end_time,
        time_return, VarTime3, VarTime4, max_Return_Now, last_return;
    
    if (verbose && (bm->dayt >= bm->checkstart))
        printf("Init_Migration for %s\n", FunctGroupArray[sp].groupCode);
    
    if (!bm->TofY && bm->flagday && bm->dayt == 0) {
    	/* Pre-plan all migrations */
        for (stage = 0; stage < FunctGroupArray[sp].numStages; stage++) {
            max_Return_Now = -1;
            
           for (yr = startyr; yr <= endyr; yr++) {
                sp_migrate = FALSE;
                for(migrationID = 0; migrationID < FunctGroupArray[sp].speciesParams[num_migrate_id]; migrationID++){
                    currentID = (yr * FunctGroupArray[sp].speciesParams[num_migrate_id]) + migrationID;
                    MIGRATION[sp].migrationID[stage][currentID] = migrationID;

                    /* If the period of this migration is not positive then move on to the next migration */
                    if (MIGRATION[sp].Period[stage][migrationID] > 0)
                        sp_migrate = TRUE;
                    
                    /*
                    if(sp == bm->which_check) {
                        fprintf(llogfp, "%s-%d migrationID: %d currentID: %d sp_migrate: %d as period: %d\n", FunctGroupArray[sp].groupCode, stage, migrationID, currentID, sp_migrate, MIGRATION[sp].Period[stage][migrationID]);
                    }
                    */
                        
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
                    
                    /*
                    if(sp == bm->which_check) {
                        fprintf(llogfp, "%s-%d real_mig_length: %e start_with_return: %d\n", FunctGroupArray[sp].groupCode, stage, real_mig_length, start_with_return);
                    }
                    */

                    if(FunctGroupArray[sp].speciesParams[multiyr_mig_id]) {
                        sp_Migrate_Years = (int) (MIGRATION[sp].YearsAway[stage][migrationID]);
                        this_YearsAway = sp_Migrate_Years;
                        if(!this_YearsAway)
                            this_YearsAway = 1;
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
                                MIGRATION[sp].Leave_Now[stage][this_currentID] = -1; // As already away

                                MIGRATION[sp].Leave_Now[stage][this_currentID] = sp_Migrate_Time - 364; // As already away
                                MIGRATION[sp].Return_Now[stage][this_currentID] = sp_Migrate_Return + VarTime4 + counter * 365; // Assume all the initial multi-yr ones come in on same day of year but with additional years
                                
                                if (MIGRATION[sp].Return_Now[stage][this_currentID] > max_Return_Now )
                                    max_Return_Now = MIGRATION[sp].Return_Now[stage][this_currentID];
                                
                                //fprintf(bm->logFile, "yr = %d, this_currentID= %d as multiyr\n",yr, this_currentID);
                                //fprintf(llogfp, "Time: %e, sp: %s-%d, leave = %d, return = %d, this_currentID = %d, start_with_return= %d, multiyr_mig: %e\n",
                                //        bm->dayt, FunctGroupArray[sp].groupCode, stage, MIGRATION[sp].Leave_Now[stage][this_currentID],
                                //        MIGRATION[sp].Return_Now[stage][this_currentID], this_currentID, start_with_return, FunctGroupArray[sp].speciesParams[multiyr_mig_id]);
                                
                                /*
                                if ((do_debug && (sp == bm->which_check)) || (bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop)) {
                                    fprintf(llogfp, "Time: %e, sp: %s-%d, MigrateAway%d: %d, MigrateBack%d: %d (sp_Migrate_Time: %d, VarTime4: %d, counter: %d)\n",
                                            bm->dayt, FunctGroupArray[sp].groupCode, stage, this_currentID,
                                            MIGRATION[sp].Leave_Now[stage][this_currentID], this_currentID,
                                            MIGRATION[sp].Return_Now[stage][this_currentID], sp_Migrate_Time, VarTime4, counter);
                                }
                                **/
                            
                            }
                        } else {
                        	//this_currentID = currentID;
                            if (start_with_return ) {
                                this_currentID = currentID + FunctGroupArray[sp].speciesParams[num_migrate_id] * (this_YearsAway - 1); // So have made room for the returns in first year (-1 to correct for 0 start index)
                            } else {
                                this_currentID = currentID;

                            }
                            //this_currentID = currentID;
                                
                            MIGRATION[sp].Leave_Now[stage][this_currentID] = sp_Migrate_Time + VarTime3 + yr * 365;  // So start day for year being dealt with
                            
                            if (start_with_return){
                            	MIGRATION[sp].Leave_Now[stage][this_currentID] = MIGRATION[sp].Leave_Now[stage][this_currentID] - 365;
                            }
                            if( FunctGroupArray[sp].speciesParams[multiyr_mig_id] ) {
                                potential_end_time = sp_Migrate_Time + VarTime3 + yr * 365 + sp_Migrate_Years * 365;
                                time_return = (int)(365 * floor(potential_end_time/365)) + sp_Migrate_Return + VarTime4;  // So get year return and then add on the return day of year to get the final return date
                            } else {
                                //time_return = sp_Migrate_Time + VarTime3 + yr * 365 + real_mig_length; // Annual migrations so its start time + period away
                                time_return = sp_Migrate_Return + VarTime3 + yr * 365;

//                                if (start_with_return){
//                                	time_return = time_return - 366;
//                                }

                            }

                            MIGRATION[sp].Return_Now[stage][this_currentID] = time_return;
                            if (MIGRATION[sp].Return_Now[stage][this_currentID] > max_Return_Now )
                                max_Return_Now = MIGRATION[sp].Return_Now[stage][this_currentID];
                            
                        }
                    }
                }
            }
            
            /* Final checks */
            last_return = -1;
            for (counter = 0; counter <= MIGRATION[sp].num_in_queue; counter++) {
                if(MIGRATION[sp].Return_Now[stage][counter] > (MAXINT - 1))
                    MIGRATION[sp].Return_Now[stage][counter] = max_Return_Now + 1;  // Needed for purposes of record keeping, never executed
                if( MIGRATION[sp].Return_Now[stage][counter] < last_return) {
                    MIGRATION[sp].Return_Now[stage][counter] = max_Return_Now + 1;  // Needed for purposes of record keeping, never executed
                }
                last_return = MIGRATION[sp].Return_Now[stage][counter];
                
                /*
                if(sp == bm->which_check) {
                    for(migrationID = 0; migrationID < FunctGroupArray[sp].speciesParams[num_migrate_id]; migrationID++){
                        fprintf(llogfp, "Counter: %d, sp: %s-%d, MigrateAway: %d, MigrateBack: %d migwindow: %d, sp_Migrate_Time: %d, sp_Migrate_Return: %d, startDay: %d, endDay: %d, num_migrate: %d\n", counter, FunctGroupArray[sp].groupCode, stage, MIGRATION[sp].Leave_Now[stage][counter], MIGRATION[sp].Return_Now[stage][counter], mig_window, sp_Migrate_Time, sp_Migrate_Return, ((int)(MIGRATION[sp].StartDay[stage][migrationID])), ((int)(MIGRATION[sp].EndDay[stage][migrationID])), ((int)FunctGroupArray[sp].speciesParams[num_migrate_id]));
                    }
                }
                */
            }
        }
    }
    
    return;

}


void Update_Migration_Index(MSEBoxModel *bm, FILE *llogfp){
    int species, stage, counter, migID;
    int migdone = 0;
    
    if (verbose && (bm->dayt >= bm->checkstart))
        printf("Starting Update Migration Index\n");
    
    for (species = 0; species < bm->K_num_tot_sp; species++) {
        for (counter = MIGRATION[species].num_in_queue_done; counter <= MIGRATION[species].num_in_queue; counter++) {
            migdone = 0;
            for (stage = 0; stage < FunctGroupArray[species].numStages; stage++) {
                migID = MIGRATION[species].migrationID[stage][counter];
                if ((bm->dayt) > (MIGRATION[species].Return_Now[stage][counter] + MIGRATION[species].Period[stage][migID])) {
                    migdone++;
                    
                    //fprintf(llogfp, "Time: %e %s-%d Migdone %d as dayt: %e vs Return_Now: %d Period: %d\n", bm->dayt, FunctGroupArray[species].groupCode, stage, migdone, bm->dayt, MIGRATION[species].Return_Now[stage][counter], MIGRATION[species].Period[stage][migID]);
                }
            }
            if (migdone > (FunctGroupArray[species].numStages - 1)) {  // Checking for equality with FunctGroupArray[species].numStages - this is faster than == check
                MIGRATION[species].num_in_queue_done++;  // All stages have done with this entry so can truncate searchable list
                
                //fprintf(llogfp, "Time: %e %s-%d updated num_in_queue_done as migdone: %d and numStages: %d\n", bm->dayt, FunctGroupArray[species].groupCode, stage, migdone, FunctGroupArray[species].numStages);

            }
        }
    }
    return;
}

