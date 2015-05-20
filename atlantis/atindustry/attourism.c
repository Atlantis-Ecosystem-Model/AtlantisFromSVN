/**
 \file
 \brief C file for process subroutines dealing with mangroves (copied across from Sabah CORSA model)
 \ingroup atEcology

 File:	atlanduse.c
 Author:	Beth Fulton
 Created:	23/3/2015
 Purpose:	C file for process dealing with land use (derived from St Lucia model and Sabah netlogo) by Beth Fulton 2015
 Revisions:

 **/

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "atecology.h"

/*************************************************************************/
// Prototypes


/*************************************************************************//**/

/*
 * \brief Main mangrove routine (covers growth, aging, recruitment and mortality)
 *
 */
void Land_Boxes(MSEBoxModel *bm, double dtsz, BoxLayerValues *boxLayerInfo, FILE *llogfp) {
    
    
		return;
}


set tourism_infrastructure_invest_orig tourism_infrastructure_invest
set food-costs food-costs-init
set urban-use-density urban-use-density-init
set used-blue-econ-thresh blue-econ-thresh
set used-blue-econ-opt blue-econ-opt
set interest-rate 0.0
set-default-values

;; Create log.txt file (for reporting errors etc)
set-up-log-file

;; Populate patches (and industries in settlements)
ifelse (use-gis? = true)
        [ set-up-gis ]
        [ set-up-habitats ]
        
        ;; Load suitability parameters (from text files)
load-suitability-coeffts

;; Load economic parameters
load-econ-parameters

;; Finish spatial set-up
init-finalise-patches
init-finalise-settlements

;; Create extra foodweb information
init-foodweb

;; Create output txt file (for plotting time series)
set-up-output-file
write-output

;; Update views and maps
update-view

reset-ticks

end

;;------------------------------------------------------------------------------------
;; Load tables of suitability coeffts from text files
;; land types:
;;   water
;;   beach
;;   mangrovein
;;   forest (natural, state1 = grassland)
;;   plantation (forest)
;;   crop
;;   aquaculture
;;   urban
;;   tourism
;;   mining
;;   other

to load-suitability-coeffts

print "Load suitability parameters"

;; Create matrices
set suitability-atlas matrix:make-constant 13 6 0.0
set suitability-actual matrix:make-constant 13 11 0.0
set suitability-tenure matrix:make-constant 13 6 0.0
set suitability-cap matrix:make-constant 13 6 0.0
set suitability-biozone matrix:make-constant 13 4 0.0
set suitability-rainfall matrix:make-constant 13 6 0.0
set suitability-slope matrix:make-constant 13 7 0.0
set suitability-elev matrix:make-constant 13 11 0.0
set suitability-factor matrix:make-constant 13 8 0.0
set tot_suitability matrix:make-constant 13 2 0.0
set suitability-curve matrix:make-constant 13 5 0.0

set external-demand matrix:make-constant 8 1 0.0
set rel-employed matrix:make-constant 8 1 0.0

;; Populate suitability matrices
print "opening data/suitability-atlas.txt"
let counter 0
file-open "data/suitability-atlas.txt"
while [ not file-at-end? ]
[
 matrix:set suitability-atlas counter 0 file-read    ; sea
 matrix:set suitability-atlas counter 1 file-read    ; forest1
 matrix:set suitability-atlas counter 2 file-read    ; forest2
 matrix:set suitability-atlas counter 3 file-read    ; forest3
 matrix:set suitability-atlas counter 4 file-read    ; crop
 matrix:set suitability-atlas counter 5 file-read    ; urban
 set counter (counter + 1)
 ]
file-close

file-open "data/suitability-actual.txt"
set counter 0
while [ not file-at-end? ]
[
 matrix:set suitability-actual counter 0 file-read    ; sea
 matrix:set suitability-actual counter 1 file-read    ; beach
 matrix:set suitability-actual counter 2 file-read    ; mangroed
 matrix:set suitability-actual counter 3 file-read    ; forest
 matrix:set suitability-actual counter 4 file-read    ; plantation
 matrix:set suitability-actual counter 5 file-read    ; crop
 matrix:set suitability-actual counter 6 file-read    ; aquaculture
 matrix:set suitability-actual counter 7 file-read    ; urban
 matrix:set suitability-actual counter 8 file-read    ; tourism
 matrix:set suitability-actual counter 9 file-read    ; mining
 matrix:set suitability-actual counter 10 file-read    ; other
 set counter (counter + 1)
 ]
file-close

file-open "data/suitability-tenure.txt"
set counter 0
while [ not file-at-end? ]
[
 matrix:set suitability-tenure counter 0 file-read    ; sea
 matrix:set suitability-tenure counter 1 file-read    ; govt
 matrix:set suitability-tenure counter 2 file-read    ; indust
 matrix:set suitability-tenure counter 3 file-read    ; reserve
 matrix:set suitability-tenure counter 4 file-read    ; urban
 matrix:set suitability-tenure counter 5 file-read    ; other
 set counter (counter + 1)
 ]
file-close

file-open "data/suitability-cap.txt"
set counter 0
while [ not file-at-end? ]
[
 matrix:set suitability-cap counter 0 file-read    ; sea
 matrix:set suitability-cap counter 1 file-read    ; suit1
 matrix:set suitability-cap counter 2 file-read    ; suit2
 matrix:set suitability-cap counter 3 file-read    ; unsuit1
 matrix:set suitability-cap counter 4 file-read    ; unsuit2
 matrix:set suitability-cap counter 5 file-read    ; urban
 set counter (counter + 1)
 ]
file-close

file-open "data/suitability-biozone.txt"
set counter 0
while [ not file-at-end? ]
[
 matrix:set suitability-biozone counter 0 file-read    ; sea
 matrix:set suitability-biozone counter 1 file-read    ; forest
 matrix:set suitability-biozone counter 2 file-read    ; mangrove
 matrix:set suitability-biozone counter 3 file-read    ; urban
 set counter (counter + 1)
 ]
file-close

file-open "data/suitability-rainfall.txt"
set counter 0
while [ not file-at-end? ]
[
 matrix:set suitability-rainfall counter 0 file-read    ; sea
 matrix:set suitability-rainfall counter 1 file-read    ; rain1
 matrix:set suitability-rainfall counter 2 file-read    ; rain2
 matrix:set suitability-rainfall counter 3 file-read    ; rain3
 matrix:set suitability-rainfall counter 4 file-read    ; rain4
 matrix:set suitability-rainfall counter 5 file-read    ; rain5
 set counter (counter + 1)
 ]
file-close

file-open "data/suitability-slope.txt"
set counter 0
while [ not file-at-end? ]
[
 matrix:set suitability-slope counter 0 file-read    ; sea
 matrix:set suitability-slope counter 1 file-read    ; slope1
 matrix:set suitability-slope counter 2 file-read    ; slope2
 matrix:set suitability-slope counter 3 file-read    ; slope3
 matrix:set suitability-slope counter 4 file-read    ; slope4
 matrix:set suitability-slope counter 5 file-read    ; slope5
 matrix:set suitability-slope counter 6 file-read    ; slope6
 set counter (counter + 1)
 ]
file-close

file-open "data/suitability-elev.txt"
set counter 0
while [ not file-at-end? ]
[
 matrix:set suitability-elev counter 0 file-read    ; sea
 matrix:set suitability-elev counter 1 file-read    ; elev1
 matrix:set suitability-elev counter 2 file-read    ; elev2
 matrix:set suitability-elev counter 3 file-read    ; elev3
 matrix:set suitability-elev counter 4 file-read    ; elev4
 matrix:set suitability-elev counter 5 file-read    ; elev5
 matrix:set suitability-elev counter 6 file-read    ; elev6
 matrix:set suitability-elev counter 7 file-read    ; elev7
 matrix:set suitability-elev counter 8 file-read    ; elev8
 matrix:set suitability-elev counter 9 file-read   ; elev9
 matrix:set suitability-elev counter 10 file-read   ; elev10
 set counter (counter + 1)
 ]
file-close

file-open "data/suitability-factor.txt"
set counter 0
while [ not file-at-end? ]
[
 matrix:set suitability-factor counter 0 file-read    ; atlas
 matrix:set suitability-factor counter 1 file-read    ; actual
 matrix:set suitability-factor counter 2 file-read    ; tenure
 matrix:set suitability-factor counter 3 file-read    ; cap
 matrix:set suitability-factor counter 4 file-read    ; zone
 matrix:set suitability-factor counter 5 file-read    ; rain
 matrix:set suitability-factor counter 6 file-read    ; slope
 matrix:set suitability-factor counter 7 file-read    ; elev
 set counter (counter + 1)
 ]
file-close

file-open "data/suitability-curves.txt"
set counter 0
while [ not file-at-end? ]
[
 matrix:set suitability-curve counter 0 file-read    ; curve
 matrix:set suitability-curve counter 0 file-read    ; a
 matrix:set suitability-curve counter 0 file-read    ; b
 matrix:set suitability-curve counter 0 file-read    ; c
 matrix:set suitability-curve counter 0 file-read    ; d
 set counter (counter + 1)
 ]
file-close

end

;;------------------------------------------------------------------------------------
;; Load economic paramters into matrix
to load-econ-parameters

print "Load economic parameters"

set tot-imports matrix:make-constant 8 1 0.0
set sector-prod matrix:make-constant 8 1 0.0
set import-coeffts matrix:make-constant 8 1 0.0
set econ-coeffts matrix:make-constant 8 8 0.0
set wealth-coeffts matrix:make-constant 8 1 0.0
set domestic-coeffts matrix:make-constant 8 1 0.0
set tot-sector-demand matrix:make-constant 8 1 0.0
set indig-consumption-coefft matrix:make-constant 8 1 0.0
set worker-consumption-coefft matrix:make-constant 8 1 0.0
set employment-coeffts matrix:make-constant 8 1 0.0
set num-jobs matrix:make-constant 8 1 0.0
set avail-jobs matrix:make-constant 8 1 0.0
set sectorid matrix:make-constant 8 1 0.0
set sector_land_density_sensitivity matrix:make-constant 8 1 0.0
set sector_land_qual_sensitivity matrix:make-constant 8 1 0.0
set sector-use-density matrix:make-constant 8 1 0.0
set cells_required matrix:make-constant 8 2 0.0

file-open "data/econ-coeffts.txt"
let counter 0
while [ not file-at-end? ]
[
 let next-forest file-read
 let next-plant file-read
 let next-crop file-read
 let next-aquacult file-read
 let next-tourism file-read
 let next-mining file-read
 let next-other file-read
 let next-fisher file-read
 matrix:set econ-coeffts counter 0 next-forest
 matrix:set econ-coeffts counter 1 next-plant
 matrix:set econ-coeffts counter 2 next-crop
 matrix:set econ-coeffts counter 3 next-aquacult
 matrix:set econ-coeffts counter 4 next-tourism
 matrix:set econ-coeffts counter 5 next-mining
 matrix:set econ-coeffts counter 6 next-other
 matrix:set econ-coeffts counter 7 next-fisher
 set counter (counter + 1)
 ]
file-close

file-open "data/other-econ-coeffts.txt"
set counter 0
while [ not file-at-end? ]
[
 let next-wealth-entry file-read
 let next-domestic-entry file-read
 let next-import-entry file-read
 let next-indig-consume-entry file-read
 let next-worker-consume-entry file-read
 let next-employ-entry file-read
 let next-jobs-entry file-read
 let next-avail-jobs-entry file-read
 matrix:set wealth-coeffts counter 0 next-wealth-entry
 matrix:set domestic-coeffts counter 0 next-domestic-entry
 matrix:set import-coeffts counter 0 next-import-entry
 matrix:set indig-consumption-coefft counter 0 next-indig-consume-entry
 matrix:set worker-consumption-coefft counter 0 next-worker-consume-entry
 matrix:set employment-coeffts counter 0 next-employ-entry
 matrix:set num-jobs counter 0 next-jobs-entry
 matrix:set avail-jobs counter 0 next-avail-jobs-entry
 set counter (counter + 1)
 ]
file-close

file-open "data/simple-econ-properties.txt"
set counter 0
while [ not file-at-end? ]
[
 let next-sector-entry file-read
 let next-sector-prod-entry file-read
 let next-import-entry file-read
 matrix:set tot-sector-demand counter 0 next-sector-entry
 matrix:set sector-prod counter 0 next-sector-prod-entry
 matrix:set tot-imports counter 0 next-import-entry
 set counter (counter + 1)
 ]
file-close

file-open "data/land-use-params.txt"
set counter 0
while [ not file-at-end? ]
[
 let next-density-entry file-read
 let next-qual-entry file-read
 let next-use-entry file-read
 matrix:set sector_land_density_sensitivity counter 0 next-density-entry
 matrix:set sector_land_qual_sensitivity counter 0 next-qual-entry
 matrix:set sector-use-density counter 0 next-use-entry
 set counter (counter + 1)
 ]
file-close

let num_sectors 8
set counter 0
while [ counter < num_sectors ][
                                let use-density matrix:get sector-use-density counter 0
                                let tot_jobs matrix:get num-jobs counter 0
                                let this_cells_required 0.0
                                ifelse (use-density = 0)
                                [ type "sector: " type counter type " jobs: " type tot_jobs type " use-density: " print use-density ]
                                [ set this_cells_required ( tot_jobs / use-density ) ]
                                matrix:set cells_required counter 0 this_cells_required
                                matrix:set cells_required counter 1 this_cells_required
                                set counter (counter + 1)
                                
                                if (this_cells_required < 0) [ type " sector " type counter type " this_cells_required " type this_cells_required type " jobs " type tot_jobs type " use-den " print use-density ]
                                ]
file-close

; set sectorids
matrix:set sectorid 0 0 4
matrix:set sectorid 1 0 5
matrix:set sectorid 2 0 6
matrix:set sectorid 3 0 7
matrix:set sectorid 4 0 9
matrix:set sectorid 5 0 10
matrix:set sectorid 6 0 11
matrix:set sectorid 7 0 12

set-suitabilities ;; to initialise the suitabilities

end

;;------------------------------------------------------------------------------------
;; Set the default patch values - if reading in from gis as patchier data
to set-default-values
set-default-shape settlements "house"

ask patches [
             set mapped? false
             set is-masked? false
             set is-land? false
             set is-road? false
             set is-urban? false
             set is-crop? false
             
             set new_city? false
             set new_pop 0.0
             set new_prop_indig 0.0
             set transfer_pop matrix:make-constant 9 2 0.0
             
             set distance-to-sea 0.0
             set distance-to-land 0.0
             set river_mouth 0
             set sed_flow 0.0
             set water_shed -1
             
             set elevation avg_sea_bed
             set rainfall 0.0
             set slope ((random-float 40.0) + 20.0)  ;; TO DO IN FUTURE - readin from file if available
             set temperature init_sea_temp
             set SSTbase temperature
             set ag-suit-soils 0.1
             
             set plantation-cover 0
             set forest-state 0
             set forest-cover 0.0
             set crop-cover 0.0
             set mangrove-cover -1.0
             set beach-cover 0.0
             
             set human-population 0.0
             set native_population 0.0
             set zone-index 0
             
             set mangrove-cover 0.0
             set mangrove-above-biom 0.0
             
             set ecosystem-state 0.0
             set bluebiom-C 0.0
             set forest-C 0.0
             set plantation-C 0.0
             set soil-C 0.0
             
             set fish-biomass 0.0
             
             set suitability-combo matrix:make-constant 11 1 0.0
             set suitability-weights matrix:make-constant 13 1 0.0
             
             set num-tourism 0.0
             set num-fisheries 0.0
             set num-forestry 0.0
             set num-farming 0.0
             set num-mining 0.0
             set num-other 0.0
             set forest-use-age 0
             set pen-use-age 0
             
             set nonrenewable_resources 0.0
             
             set cap-index 0
             set transition-done 0
             set is-crop? false
             set is-forest? false
             set is-aquacult? false
             set is-vacant? false
             set ag-suit 0.0
             set pop-gradient 0.0
             set env-degrade 0.0
             set use-impact 0.0
             set npp 0.0
             set ag-yield 0.0
             set agricult_profit 0.0
             set logging-prod 0.0
             set loggging-profit 0.0
             set plantation-prod 0.0
             set plantation-profit 0.0
             set succession-counter 0.0
             set mining-prod 0.0
             set mining-profit 0.0
             set aquacult-prod 0.0
             set aquacult-profit 0.0
             
             set travel-cost 0.0
             set overland-TC 0.0
             set cropping-value 0.0
             set water-value 0.0
             set rain-value 0.0
             set forest-value 0.0
             set ecosystem-services-value  0.0
             set Travel-Cost-ut 0.0
             set ecoservice-ut 0.0
             set my-settlement 0.0
             set mining-town 0.0
             set amt-runoff 0.0
             set fishing_effort 0.0
             set tourism_effort 0.0
             set tourism-damage-rate 0.0
             set indust-prod 0.0
             
             set biodiversity 0.0
             set coastal-protection-rating 0.0
             set harvestable-resources 0.0
             set harvestable-forest 0.0
             set local-income 0.0
             set indust-income 0.0
             set blueC-value 0.0
             
             set fishcatch 0.0
             
             ]

end

;;------------------------------------------------------------------------------------
;; Set up the map - using gis
to set-up-gis

;; Background map
import-pcolors-rgb "data/BackgroundBaseMap.png"

;; GIS Datasets - load and then classify terrain
set mask-dataset gis:load-dataset "data/MaskAreaMap.shp"
gis:set-transformation (list min-gis-x max-gis-x min-gis-y max-gis-y) (list min-pxcor max-pxcor min-pycor max-pycor)
set land-patches (patches gis:intersecting mask-dataset)
ask land-patches [ set is-masked? true ]

print "loaded mask"

;; Load and apply all GIS datasets
let rain-dataset gis:load-dataset "data/Rainfall.shp"
gis:apply-coverage rain-dataset rain-field rainfall

print "loaded rainfall"

let soil-dataset gis:load-dataset "data/Soil_Suitability.shp"
gis:apply-coverage soil-dataset soil-field ag-suit-soils

print "loaded soil"

let forest-dataset gis:load-dataset "data/Forest_State.shp"
gis:apply-coverage forest-dataset forest-field forest-state
let mangrove-dataset gis:load-dataset "data/Mangroves.shp"
gis:apply-coverage mangrove-dataset mangrove-field mangrove-cover
let parks-dataset gis:load-dataset "data/ProtectedAreas.shp"
gis:apply-coverage parks-dataset zone-field zone-index

print "loaded forests"

let roads-dataset gis:load-dataset "data/Roads.shp"
let road-patches (patches gis:intersecting roads-dataset)

print "loaded roads"

let town-dataset gis:load-dataset "data/Towns.shp"
let urban-patches (patches gis:intersecting town-dataset)

print "loaded urban"

let rivers-dataset gis:load-dataset "data/River_mouth.shp"
let river-patches (patches gis:intersecting rivers-dataset)
let shed-dataset gis:load-dataset "data/WaterSheds.shp"
gis:apply-coverage shed-dataset watershed-field water_shed

print "loaded rivers"

gis:apply-coverage shed-dataset delta-field sed_flow

print "loaded gis"

;; Now do post processing of the layers
; deal with coral and base mangrove data - so can determine if land or sea before progressing
ask patches [
             if (mangrove-cover > 0.0)
             [ set mangrove-cover ((random-float 0.5) + 0.5)
              set forest-state 3 ]
             if (mangrove-cover = 0.0)
             [ set mangrove-cover random-float 0.5
              set forest-state 2 ]
             if (mangrove-cover < 0.0) [ set mangrove-cover 0.0 ]
             if ((mangrove-cover > 0.0) and (mangrove-cover < 0.5))
             [ set forest-state 2 ]
             if (mangrove-cover >= 0.5)
             [ set forest-state ((random 1) + 2) ]
             ifelse ((mangrove-cover <= 0.0) or (mangrove-cover >= 0.0)) [][set mangrove-cover 0.0]  ;; so no NaN left for mangrove-cover
             
             if (mangrove-cover > 0) [ set init_mangrove 1 ]
             
             ; Init mangrove values - based on cover
             set mangrove-above-biom (mangrove-cover * mass_per_area_wood)
             
             ]

print "set up mangroves"

; physical environmental properties
ask land-patches [ set is-land? true ]
ifelse (use-asc? = false)
[ ask land-patches [
                    let seacount (count neighbors with [is-land? = false])
                    set elevation (avg_elevation * (8 - seacount) / 8)
                    ]
 repeat 3 [ diffuse elevation elev-smoother ]
 ]
[ let elevation-dataset gis:load-dataset "data/etopo-data-xy.asc"
                        gis:apply-raster elevation-dataset elevation
 ask patches [
              ifelse (elevation <= 0.0) or (elevation >= 0.0) [  ][ ifelse (is-land? = true) [ set elevation random-float avg_elevation ][ set elevation random-float avg_sea_bed ]]
              ifelse (elevation < 0.0) [ set is-land? false ][ set is-land? true ]
              
              ; Get rid of boundary band - try mean of neighbors first and if that fails reset to avg_sea_bed
              if ((pxcor > (max-pxcor - 10)) and (elevation >= 0.0) and (is-masked? = false)) [
                                                                                               set elevation mean [elevation] of neighbors
                                                                                               if (elevation >= 0.0) [ set elevation avg_sea_bed ]
                                                                                               if (elevation < 0.0) [ set is-land? false ]]
              if ((pxcor < (min-pxcor + 10)) and (elevation >= 0.0) and (is-masked? = false)) [
                                                                                               set elevation mean [elevation] of neighbors
                                                                                               if (elevation >= 0.0) [ set elevation avg_sea_bed ]
                                                                                               if (elevation < 0.0) [ set is-land? false ]]
              if ((pycor > (max-pycor - 10)) and (elevation >= 0.0) and (is-masked? = false)) [
                                                                                               set elevation mean [elevation] of neighbors
                                                                                               if (elevation >= 0.0) [ set elevation avg_sea_bed ]
                                                                                               if (elevation < 0.0) [ set is-land? false ]]
              if ((pycor < (min-pycor + 10)) and (elevation >= 0.0) and (is-masked? = false)) [
                                                                                               set elevation mean [elevation] of neighbors
                                                                                               if (elevation >= 0.0) [ set elevation avg_sea_bed ]
                                                                                               if (elevation < 0.0) [ set is-land? false ]]
              
              ]
 ]
set water-patches (patch-set (patches with [is-land? = false]))
set land-patches (patch-set (patches with [is-land? = true]))
ask patches [
             let seacount (count neighbors with [is-land? = false])
             ifelse (( seacount > 0 ) and ( is-land? = true ))
             [ set is-coastal? true ]
             [ set is-coastal? false ]
             if (( mangrove-cover = 0.0) and (is-coastal? = true)) [ set beach-cover 1.0 ]
             ]
set coast-patches (patch-set (patches with [is-coastal? = true]))
ask patches [
             set distance-to-sea (1 + sqrt cell_area * ([distance myself] of one-of water-patches with-min [distance myself]))
             set distance-to-land (1 + sqrt cell_area * ([distance myself] of one-of land-patches with-min [distance myself]))
             ]
print "elevation set"

; river data
ask river-patches [ set river_mouth 1 ]
ask patches [
             let current_place self
             set water_shed round water_shed
             ifelse ((river_mouth <= 0) or (river_mouth >= 0)) [][ set river_mouth 0 ]
             ifelse ((sed_flow <= 0.0) or (sed_flow >= 0.0)) [][ set sed_flow 0.0 ]
             ifelse ((water_shed <= 0) or (water_shed >= 0)) [][ set water_shed -1 ]
             if ((is-land? = true) and (water_shed < 0))
             [ let p (patch-set (neighbors with [water_shed > -1]))
              let thisp one-of p
              if (thisp != nobody)
              [ let new_shed_id ([water_shed] of thisp)
               set water_shed new_shed_id ]
              ]
             if (river_mouth > 0) [
                                   sprout-rivers 1 [
                                                    set shed_id round ([water_shed] of current_place)
                                                    set orig_flow ([sed_flow] of current_place)
                                                    ]
                                   ]
             ]
print "rivers set"

; soil data (nutrients and detritus)
ask water-patches [ set ag-suit-soils 0.0 ]
ask land-patches [
                  ifelse ((ag-suit-soils <= 0.0) or (ag-suit-soils >= 0.0))
                  [ ] ; do nothing as valid numebr
                  [ set ag-suit-soils 0.1]
                  if (ag-suit-soils = 0.0) [ set ag-suit-soils 0.1 ]
                  ]

; forest data
ask land-patches [
                  if (forest-state = 0) [ set forest-state 2 ]
                  if (forest-state = 1)
                  [ set is-crop? true
                   set crop-cover ((random-float 0.5) + 0.5) ]
                  if (forest-state = 5)
                  [ set forest-state 1    ;; Non-crop grassland and shrubs
                   set crop-cover 1.0
                   set forest-cover min-forest-cover ]
                  if (forest-state = 4)
                  [ set plantation-cover 1.0
                   set forest-cover 1.0
                   set forest-use-age random-float (age_harvest + Time_Step) ] ; so there is a chance some are of age to harvest from first time step
                  if (forest-state = 3) [ set forest-cover ((random-float 0.5) + 0.5) ]
                  if (forest-state = 2) [ set forest-cover random-float shrub-threshold ]
                  ifelse ((forest-state <= 0) or (forest-state >= 0))
                  [  ]  ; Do nothing as all ok
                  [ ifelse (forest-cover > 0.0) [ set forest-state 2 ][ set forest-state 1 ]]
                  
                  ]

print "loaded forest data"

; deal with habitat data
ask water-patches [
                   let depth_scalar (init_depth_scalar * sqrt cell_area / distance-to-land)
                   if (elevation < depth_thresh) [
                                                  let elev_alt_scalar (random-float (-1.0 / elevation))
                                                  if (elev_alt_scalar < depth_scalar) [ set depth_scalar elev_alt_scalar ]]
                   ]

; animal biomasses
ask water-patches [
                   let scalar1 0.0
                   let scalar2 0.0
                   let scalar 0.0
                   
                   set scalar1 random-float init_fish_CV
                   set scalar2 random-float (-1.0 * init_fish_CV)
                   set scalar (scalar1 + scalar2)
                   if (scalar < 0.0) [ set scalar 0.1 ]  ;; as unlikely to be zero
                   set fish-biomass ( scalar * init_fish_biom )
                   
                   if ( fish-biomass < 0.0 ) [ set fish-biomass 0.0 ]
                   ]

print "loaded fish"

; rain and temperature data
ask land-patches [ set temperature init_land_temp ]
ask water-patches [ set temperature init_sea_temp ]
let this_avg_rainfall (mean [rainfall] of patches with [rainfall > 0.0])
ask patches [
             if (rainfall = 0.0) [ set rainfall this_avg_rainfall ]
             ifelse ((rainfall <= 0.0) or (rainfall >= 0.0))
             [ set rainfall rainfall ] ; i.e. do nothing if already have a real number
             [ set rainfall this_avg_rainfall ]  ; if a NaN then set to average value
             ]
if (use-asc? = false) [ ask water-patches [ set elevation (0 + avg_sea_bed * depth_slope * distance-to-land / sqrt cell_area)] ]  ; finish defining seabed if not read in

print "loaded weather data"

; human infrastructure and demography
ask patches [ if ( zone-index > 0 ) [ set zone-index 1 ] ]
ask road-patches [ set is-road? true ]
ask urban-patches [ set is-urban? true ]
ask patches with [is-urban? = true][ set human-population village_pop ] ;; TO DO IN FUTURE - make this more dynamic
file-open extra-pop-info-file
while [ not file-at-end? ]
[
 let next-X file-read
 let next-Y file-read
 let next-pop file-read
 ask patch next-X next-Y [ set human-population next-pop ]
 ]
file-close
ask patches with [is-urban? = true][
                                    set urban-cover 1.0
                                    set num_cities (num_cities + 1)
                                    set forest-state 0
                                    sprout-settlements 1 [
                                                          set color grey
                                                          set jobs_avail 0
                                                          set tot_unemployment 0
                                                          set jobs_avail_to_fill 0
                                                          set tot_unemployment_to_fill 0
                                                          set out-migration 0
                                                          set in-migration 0
                                                          set job-adds matrix:make-constant 8 1 0.0
                                                          set tot-job-market 0.0
                                                          set current-place self
                                                          
                                                          area-of-influence
                                                          set indigenous_population (init_prop_indig * ([human-population] of current-place))
                                                          ask patch-here [ set native_population ([indigenous_population] of current-place)]
                                                          set worker_population ((1.0 - init_prop_indig) * ([human-population] of current-place))
                                                          ]
                                    ]

print "loaded urban data"

; industries
file-open industry-info-file
while [ not file-at-end? ]
[
 let next-X file-read
 let next-Y file-read
 let next-pens file-read
 let next-tourism file-read
 let next-fishery file-read
 let next-mines file-read
 
 ask patch next-X next-Y
 [ set num-pens next-pens
  set aquacult-cover ( num-pens * pen-area / cell_area )
  set farmedfish-biomass ( pen_capacity * aquacult-cover * (random-float 0.4))
  set pen-use-age random (age_harvest_pen + 1)  ; So some ready to be harvested potentially
  
  set num-tourism next-tourism
  set num-fisheries next-fishery
  set num-mining next-mines
  ]
 ]
file-close
ask land-patches with [is-urban? = true] [
                                          if (distance-to-sea < (drive-time * sqrt cell_area)) [ set num-fisheries (human-population * prop-pop-fishing) ]
                                          ]

;; Land use industries
ask patches [
             if (is-crop? = true) [ set num-farming farmers-per-area * cell_area ]
             if (forest-state = 4) [ set num-forestry loggers-per-area * cell_area ]
             if ((forest-state = 2) or (forest-state = 3))
             [ let check-state random-float 1.0
              if (check-state < prop-logged) [ set num-forestry loggers-per-area * cell_area ]]
             if (is-urban? = true)
             [ set num-other (prop-services * human-population) ]
             if ((crop-cover = 0.0) and (forest-cover = 0) and (forest-state < 4) and (is-urban? = 0) and (num-mining = 0))
             [ set forest-cover random-float 1.0
              set forest-state 1 ] ; natural grassland
             set nonrenewable_resources init_nonrenewable_resources / cell_area  ; so in km2
             
             ;; Other indices
             let mass_tree 0.0
             if ( forest-state = 2 ) [ set mass_tree (mass_per_area_wood * rel_small_tree_size) ]
             if ( forest-state = 3 ) [ set mass_tree mass_per_area_wood ]
             
             let forest-step ( forest-cover * mass_tree * rel_trunk_density )
             let plantation-step (harvest_per_area_wood * forest-cover * rel_trunk_density)
             let fish-step ( fish-biomass * sel_fish )
             set harvestable-resources (forest-step + plantation-step + fish-step )
             
             set bluebiom-C (mangrove-above-biom / prop_C)
             set bluebiom-C (bluebiom-C / 1000)  ; so in t/km2
             set forest-C ((forest-step / prop_C) / 1000)  ; so in t/km2
             let cover-biomass ((( bluebiom-C + forest-C ) * prop_C) / 1000)  ; so in t/km2
             set ecosystem-state (cover-biomass + fish-biomass )  ;; as these are the groups important to tourists
             
             ]

print "loaded industry data"

; Set capacity for anthropogenic use indices
ask patches [
             ; First do random allocation of mid level capacity indices (so moderate capacity to take anthropogenic activities)
             set cap-index (random 2) + 2
             
             ; Now set based on specific land type (which will make a location more/less anthropogenic friendly)
             if (is-land? = false) [ set cap-index 0]
             if (is-crop? = true) [ set cap-index 1]
             if (river_mouth = 1) [set cap-index 4]
             if (is-urban? = true) [ set cap-index 5]
             ]

print "data load complete"

;type "tot-num-aquacult " print (sum [num-pens] of patches)
;type "tot-num-urban " print (count patches with [is-urban? = true])
;type "tot-num-crop " print (count land-patches with [forest-state = 1])
;type "tot-num-plantation " print (count land-patches with [forest-state = 4])
;type "tot-num-forest " print (count land-patches with [(forest-state = 2) or (forest-state = 3)])
;type "tot-num-tourism " print (sum [num-tourism] of patches)
;type "tot-num-mining " print (sum [num-mining] of land-patches)
;type "tot-num-forestry " print (sum [num-forestry] of land-patches)
;type "tot-num-fisheries " print (sum [num-fisheries] of patches)
;type "tot-num-other " print (sum [num-other] of land-patches)


end

;;------------------------------------------------------------------------------------
;; Set up the map - using txt file information
to set-up-habitats

print "Read-in gridded habitat data"

set-default-shape settlements "house"

set num_cities 0
set flood_effect 0.0

;; load the data file to see how many entries it has - may want to replace this with the gis routines from mayasim
file-open map-file
while [ not file-at-end? ]
[
 let next-X file-read
 let next-Y file-read
 let next-elev file-read
 let next-temp file-read
 let next-forest file-read
 let next-forest-state file-read
 let next-plantation file-read
 let next-crop file-read
 let next-mangrove file-read
 let next-urban file-read
 let next-road file-read
 let next-aquacult file-read
 
 let next-fish file-read
 
 let next-zone file-read
 let next-cap file-read
 let next-tour file-read
 let next-fisher file-read
 let next-forestry file-read
 let next-farming file-read
 let next-mining file-read
 let next-other file-read
 
 let next-indig-pop file-read
 let next-worker-pop file-read
 
 let mass_tree 0.0
 ask patch next-X next-Y [
                          set temperature next-temp
                          set elevation next-elev
                          ifelse(elevation < 0)
                          [ set is-land? false ]
                          [ set is-land? true ]
                          
                          set fish-biomass next-fish
                          
                          set forest-cover next-forest
                          set forest-state next-forest-state
                          set plantation-cover next-plantation
                          set crop-cover next-crop
                          set urban-cover next-urban
                          set mangrove-cover next-mangrove
                          set aquacult-cover next-aquacult
                          set num-pens ( aquacult-cover * cell_area / pen-area )
                          set farmedfish-biomass ( pen_capacity * aquacult-cover * (random-float 0.4))
                          set pen-use-age random (age_harvest_pen + 1)  ; So some ready to be harvested potentially
                          
                          set zone-index next-zone
                          set cap-index next-cap
                          set num-tourism next-tour
                          set num-fisheries next-fisher
                          set num-forestry next-forestry
                          set num-farming next-farming
                          set num-mining next-mining
                          set num-other next-other
                          
                          set human-population (next-indig-pop + next-worker-pop)
                          
                          if ( plantation-cover > 0 ) [
                                                       set forest-state 4
                                                       set forest-use-age random-float (age_harvest + Time_Step) ; so there is a chance some are of age to harvest from first time step
                                                       ]
                          
                          if ( forest-state = 2 ) [ set mass_tree (mass_per_area_wood * rel_small_tree_size) ]
                          if ( forest-state = 3 ) [ set mass_tree mass_per_area_wood ]
                          
                          ifelse ( forest-state = 1 )
                          [ set succession-counter random forest-state-change2 ]
                          [ set succession-counter random forest-state-change3 ]
                          
                          let forest-step ( forest-cover * mass_tree * rel_trunk_density)
                          let plantation-step (harvest_per_area_wood * forest-cover * rel_trunk_density)
                          let fish-step ( fish-biomass * sel_fish )
                          set harvestable-resources (forest-step + plantation-step + fish-step )
                          set nonrenewable_resources init_nonrenewable_resources / cell_area  ; so in km2
                          
                          set mangrove-above-biom (mangrove-cover * mass_per_area_wood)
                          set bluebiom-C (mangrove-above-biom / prop_C)
                          set bluebiom-C (bluebiom-C / 1000)  ; so in t/km2
                          
                          if (next-road > 0) [ set is-road? true ]
                          
                          if (urban-cover > 0) [
                                                sprout-settlements 1 [
                                                                      set color grey
                                                                      
                                                                      set jobs_avail 0
                                                                      set tot_unemployment 0
                                                                      set jobs_avail_to_fill 0
                                                                      set tot_unemployment_to_fill 0
                                                                      set out-migration 0
                                                                      set in-migration 0
                                                                      
                                                                      set indigenous_population next-indig-pop
                                                                      set worker_population next-worker-pop
                                                                      
                                                                      set job-adds matrix:make-constant 8 1 0.0
                                                                      set tot-job-market 0.0
                                                                      ]
                                                ]
                          ]
 ]
file-close

set land-patches (patch-set (patches with [is-land? = true]))
set water-patches (patch-set (patches with [is-land? = false]))

ask patches [
             let seacount (count neighbors with [is-land? = false])
             ifelse (( seacount > 0 ) and ( is-land? = true ))
             [ set is-coastal? true ]
             [ set is-coastal? false ]
             if (( mangrove-cover = 0.0) and (is-coastal? = true)) [ set beach-cover 1.0 ]
             ]
set coast-patches (patch-set (patches with [is-coastal? = true]))

set is-forest-loaded? true

end

;;------------------------------------------------------------------------------------
;; Finialise the spatial set-up for patches
to init-finalise-patches

print "Finisalise patch initialisation"

ask patches [
             set soil-prod-orig 3.0
             set pop-gradient 0
             set use-impact 0
             set env-degrade 0
             
             if (urban-cover > 0 )
             [ set is-urban? true set is-vacant? false
              set num_cities (num_cities + 1) ]
             if (crop-cover > 0 ) [ set is-crop? true set is-vacant? false ]
             if (forest-cover > 0) [ set is-forest? true set is-vacant? false ]
             if (aquacult-cover > 0) [ set is-aquacult? true set is-vacant? false ]
             
             if ((is-forest? = true) and (is-forest-loaded? = false))
             [ set succession-counter random npp / 3
              if (forest-state < 4 ) [
                                      set forest-state 2
                                      if (succession-counter > forest-state-change3)
                                      [ set forest-state 3
                                       set forest-cover ((random-float 0.5) + 0.5) ]  ; As advanced forest areas can't have low coverage
                                      ]
              ]
             if (is-crop? = true)
             [ set forest-state 1
              set succession-counter 1
              ]
             
             get-slope-index
             
             ]
let flow 1.0 ;; TO DO IN FUTURE - in systems where don't get saturating rains then make this meaningful
ask land-patches [
                  set distance-to-sea (1 + sqrt cell_area * ([distance myself] of one-of coast-patches with-min [distance myself]))
                  
                  set cropping-value (ag-value * ag-suit - use-impact)
                  set forest-value (wood-value * (forest-state - 1))
                  set env-degrade (pop-gradient * ecoservice-deg-factor)
                  set water-value water-value-param * flow
                  set rain-value 1.0  ;; TO DO IN FUTURE - in systems where don't get saturating rains then make this meaningful
                  set ecosystem-services-value ( cropping-value + rain-value + water-value + forest-value - env-degrade )
                  ]

set num_marine_spot_orig (count patches with [beach-cover > 0])

ask land-patches with [count settlements-here > 0]
[ set my-settlement  ( one-of settlements-here)
 set mapped? true ]

;; finalise rivers
ask rivers [
            let current_place self
            set orig_cover (sum [forest-cover] of patches with [water_shed = ([shed_id] of current_place)]) ]

;; set colors of patches
let deepest-depth min [ elevation ] of patches
let highest-elev max [ elevation ] of patches

;; Calculate starting indicators
get-C
calc-new-indicators

end

;;------------------------------------------------------------------------------------
;; Finialise the settlements and industries
to init-finalise-settlements
print "Finisalise settlement initialisation"

ask settlements [
                 set indig-C-payout 0.0
                 set worker-C-payout 0.0
                 set current-place self
                 set population (indigenous_population + worker_population)
                 set prop_indig (indigenous_population / population)
                 ask patch-here [ set native_population ([indigenous_population] of current-place)]
                 
                 set out-migration (min-mig-rate * population)
                 set in-migration 0
                 
                 area-of-influence
                 
                 set indig-death-rate indig-min-death-rate
                 set death-rate min-worker-death-rate
                 
                 set indigenous-gdp-per-cap tot-indigenous-gdp-per-cap-orig
                 set indigenous-gdp-per-cap-orig indigenous-gdp-per-cap
                 set worker-gdp-per-cap tot-worker-gdp-per-cap-orig
                 set worker-gdp-per-cap-orig worker-gdp-per-cap
                 set gdp-per-cap ((indigenous-gdp-per-cap + worker-gdp-per-cap) / 2.0)
                 
                 set local-enviro (mean [ecosystem-state] of my-influence-patches )
                 set ecoserv-benefit (mean [ecosystem-services-value] of my-influence-patches )
                 set ecoserv-GDP ecoserv-benefit * ecoserv-value
                 set catch-prod 0.0
                 set cpue 0.0
                 
                 let visits-per-operator 0.0
                 set max_beds_hit 0
                 set tourism-state init_tourism_state
                 if (tourism-state = 1) [ set visits-per-operator visits-per-op-eco ]
                 if (tourism-state = 2) [ set visits-per-operator visits-per-op-van ]
                 if (tourism-state = 3) [ set visits-per-operator visits-per-op-mass ]
                 set tourism-visits (visits-per-operator * (sum [num-tourism] of patches with [my-settlement = current-place]))
                 set tourism-infrastructure (tourism-visits * tourism_infrastructure_invest)
                 set tourism-GDP tourism-visits * visit-value
                 ;let tourism-cost 0.0
                 ;set tourism-profit (tourism-GDP - tourism-cost)
                 let indig-tourism-GDP (prop_indig * tourism-GDP)
                 let worker-tourism-GDP ((1.0 - prop_indig) * tourism-GDP)
                 
                 set settlement-ag-yield (( sum [ag-yield] of my-edge-patches ) * cell_area )
                 set indust-prod ( sum [logging-prod] of patches with [my-settlement = current-place])
                 set indust-prod ( indust-prod + (sum [plantation-prod] of patches with [my-settlement = current-place]))
                 set indust-prod ( indust-prod + (sum [mining-prod] of patches with [mining-town = current-place])) ; indust is in charge of logging, plantations and mining
                 
                 set trade-GDP (wood-value * ( sum [logging-prod] of patches with [my-settlement = current-place]))
                 set trade-GDP ( trade-GDP + (plantation-value * (sum [plantation-prod] of patches with [my-settlement = current-place])))
                 set trade-GDP ( trade-GDP + (resource_price * (sum [mining-prod] of patches with [mining-town = current-place])))
                 let indig-trade-GDP (prop_indig * trade-GDP)
                 let worker-trade-GDP ((1.0 - prop_indig) * trade-GDP)
                 
                 set service_capital init_service_capital * population
                 set service_output ( service_capital * prop_capacity_util / service_capital_output_ratio )
                 let service-GDP service_output * service-value
                 let indig-service-GDP (prop_indig * service-GDP)
                 let worker-service-GDP ((1.0 - prop_indig) * service-GDP)
                 
                 let indig-ecoserv-GDP indig-C-payout
                 let worker-ecoserv-GDP worker-C-payout
                 let realised-ecoserv-GDP (indig-ecoserv-GDP + worker-ecoserv-GDP)
                 
                 set ag-yield-GDP settlement-ag-yield * ag-value
                 
                 let aquacult-GDP (aquacult-value * (sum [farmedfish-biomass] of patches with [my-settlement = current-place]))
                 let val-prod (sum [fishcatch] of water-patches with [distance current-place <= cruise_distance ])
                 let fishing-GDP (val-prod * fish_price )
                 set blue-GDP (aquacult-GDP + fishing-GDP)
                 
                 ifelse ( population = 0 ) [ set gdp-per-cap 0.0 ]
                 [ set gdp-per-cap (( ag-yield-GDP + trade-GDP + tourism-GDP + blue-GDP + realised-ecoserv-GDP )  / population ) ]
                 ifelse ( indigenous_population = 0 ) [ set indigenous-gdp-per-cap 0.0 ]
                 [ set indigenous-gdp-per-cap  (( ag-yield-GDP + fishing-GDP + indig-tourism-GDP + indig-service-GDP + indig-trade-GDP + indig-ecoserv-GDP ) / indigenous_population ) ]
                 ifelse ( worker_population = 0 ) [ set worker-gdp-per-cap 0.0 ]
                 [ set worker-gdp-per-cap (( aquacult-GDP + worker-tourism-GDP + worker-service-GDP + worker-trade-GDP + worker-ecoserv-GDP) / worker_population) ]
                 
                 set tot_unemployment (sum ([members] of turtles with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)]))
                 
                 ]
set tot-indigenous-population (sum [indigenous_population] of settlements)
set tot-worker-population (sum [worker_population] of settlements)
set tot-population_orig ( tot-indigenous-population + tot-worker-population )

;; Now sorted allocate jobs so don't multiple count rare positions
ask settlements [
                 ;; Initialise populations - find numbers to be employed and assign according
                 set current-place self
                 create-populations
                 
                 let this_num_fishers (sum [members] of fishers with [ home-settlement = current-place ])
                 ifelse (this_num_fishers > 0)
                 [
                  set fishing_village? true
                  ask water-patches with [distance current-place <= cruise_distance ][
                                                                                      let home_dist distance current-place
                                                                                      if (home_dist = 0) [ set home_dist 1 ]
                                                                                      set fishing_effort ( fishing_effort + effort_per_fisher * this_num_fishers / (home_dist * fuel_effect))  ;; so effort decays with distance from home settlement
                                                                                      ]
                  ]
                 [ set fishing_village? false ]
                 ]

;; Set up relative employment
let step1 (count loggers)
ifelse (step1 = 0) [ matrix:set rel-employed 0 0 0 ]
[ matrix:set rel-employed 0 0 ((count loggers with [income > 0.0]) / step1) ]
set step1 (count plantworkers)
ifelse (step1 = 0) [ matrix:set rel-employed 1 0 0 ]
[ matrix:set rel-employed 1 0 ((count plantworkers with [income > 0.0]) / step1) ]
set step1 (count farmers)
ifelse (step1 = 0) [ matrix:set rel-employed 2 0 0 ]
[ matrix:set rel-employed 2 0 ((count farmers with [income > 0.0]) / step1) ]
set step1 (count fishfarmers)
ifelse (step1 = 0) [ matrix:set rel-employed 3 0 0 ]
[ matrix:set rel-employed 3 0 ((count fishfarmers with [income > 0.0]) / step1) ]
set step1 (count tourops)
ifelse (step1 = 0) [ matrix:set rel-employed 4 0 0 ]
[ matrix:set rel-employed 4 0 ((count tourops with [income > 0.0]) / step1) ]
set step1 (count miners)
ifelse (step1 = 0) [ matrix:set rel-employed 5 0 0 ]
[ matrix:set rel-employed 5 0 ((count miners with [income > 0.0]) / step1) ]
set step1 (count community)
ifelse (step1 = 0) [ matrix:set rel-employed 6 0 0 ]
[ matrix:set rel-employed 6 0 ((count community with [income > 0.0]) / step1) ]
set step1 (count fishers)
ifelse (step1 = 0) [ matrix:set rel-employed 7 0 0 ]
[ matrix:set rel-employed 7 0 ((count fishers with [income > 0.0]) / step1) ]

end

;;------------------------------------------------------------------------------------
;; Create popualtions for brand new settlements
to create-populations
let num_in_work 0.0
hatch-community 1 [
                   set ishuman? true
                   set income 1.0  ;; As not treating them as unemployed
                   set members 0
                   set home-settlement current-place
                   ]

hatch-tourops 2 [
                 set ishuman? true
                 set income 0.0
                 set members 0
                 set home-settlement current-place
                 set hidden? true
                 ]
ask one-of tourops with [ home-settlement = current-place]
[ set income avg_tour_income * Time_Step
 let step1 (sum [num-tourism] of patches with [ (my-settlement = current-place)])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
let prop_jobless random-float (1.0 - tot-rel-employment-orig)
let number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask tourops with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-fishers 2 [
                 set ishuman? true
                 set income 0.0
                 set members 0
                 set home-settlement current-place
                 set hidden? true
                 ]
ask one-of fishers with [ home-settlement = current-place]
[ set income avg_fisher_income * Time_Step
 let step1 (sum [num-fisheries] of patches with [ (my-settlement = current-place)])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask fishers with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-farmers 2 [
                 set ishuman? true
                 set income 0.0
                 set members 0
                 set home-settlement current-place
                 set hidden? true
                 ]
ask one-of farmers with [ home-settlement = current-place]
[ set income avg_farm_income * Time_Step
 let step1 (sum [num-farming] of patches with [ (my-settlement = current-place) ])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask farmers with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-fishfarmers 2 [
                     set ishuman? true
                     set income 0.0
                     set members 0
                     set home-settlement current-place
                     set hidden? true
                     ]
ask one-of fishfarmers with [ home-settlement = current-place]
[ set income avg_aquacult_income * Time_Step
 let step1 ((sum [num-pens] of patches with [ (my-settlement = current-place) ]) / pen_per_worker)
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask fishfarmers with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-loggers 2 [
                 set ishuman? true
                 set income 0.0
                 set members 0
                 set home-settlement current-place
                 set hidden? true
                 ]
ask one-of loggers with [ home-settlement = current-place]
[ set income avg_logger_income * Time_Step
 let step1 (sum [num-forestry] of patches with [ (my-settlement = current-place)])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask loggers with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-miners 2 [
                set ishuman? true
                set income 0.0
                set members 0
                set home-settlement current-place
                set hidden? true
                ]
ask one-of miners with [ home-settlement = current-place]
[ set income avg_miner_income * Time_Step
 let step1 (sum [num-mining] of patches with [ (mining-town = current-place)])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask miners with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-plantworkers 2 [
                      set ishuman? true
                      set income 0.0
                      set members 0
                      set home-settlement current-place
                      set hidden? true
                      ]
ask one-of plantworkers with [ home-settlement = current-place]
[ set income avg_plantation_income * Time_Step
 let step1 (count patches with [ (forest-state = 4) and (my-settlement = current-place) ])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask plantworkers with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

hatch-keepers 2 [
                 set ishuman? true
                 set income 0.0
                 set members 0
                 set home-settlement current-place
                 set hidden? true
                 ]
ask one-of keepers with [ home-settlement = current-place]
[ set income avg_keeper_income * Time_Step
 let step1 (sum [num-other] of patches with [ (my-settlement = current-place)])
 if (step1 > 0.0) [ set members step1 ]
 set num_in_work members ]
set prop_jobless random-float (1.0 - tot-rel-employment-orig)
set number_jobless ( num_in_work * prop_jobless) / ( 1.0 - prop_jobless)
ask keepers with [ (home-settlement = current-place) and (income = 0.0)] [ set members number_jobless ]

let total_workers sum [ members ] of turtles with [ (home-settlement = current-place) and (ishuman? = true) ]
let family_members (((random avg_family_size) - 1) * total_workers)
ask community with [ home-settlement = current-place ] [ set members family_members ]

;file-open "log.txt"
;file-type "Settlement " file-type current-place file-type " tour-operators " file-type (sum [members] of tourops with [ (home-settlement = current-place) and (income > 0.0)]) file-type " (" file-type sum [num-tourism] of patches file-type ")"
;file-type " fishers " file-type (sum [members] of fishers with [ (home-settlement = current-place) and (income > 0.0)]) file-type " (" file-type sum [num-fisheries] of patches file-type ")"
;file-type " farmers " file-type (sum [members] of farmers with [ (home-settlement = current-place) and (income > 0.0)])
;file-type " fishfamers " file-type (sum [members] of fishfarmers with [ (home-settlement = current-place) and (income > 0.0)])
;file-type " loggers " file-type (sum [members] of loggers with [ (home-settlement = current-place) and (income > 0.0)])
;file-type " miners " file-type (sum [members] of miners with [ (home-settlement = current-place) and (income > 0.0)]) file-type " (" file-type sum [num-mining] of patches file-type ")"
;file-type " plantworkers " file-type (sum [members] of plantworkers with [ (home-settlement = current-place) and (income > 0.0)])
;file-type " keepers " file-type (sum [members] of keepers with [ (home-settlement = current-place) and (income > 0.0)])
;file-type " community " file-type (sum [members] of community with [ home-settlement = current-place ])
;file-type " unemployed " file-type (sum [members] of turtles with [ (home-settlement = current-place) and (income = 0.0)])
;file-type " total patches linked to this settlement " file-type (count patches with [ my-settlement = current-place ])
;file-type " tot num-tourism at this point " file-print (sum [num-tourism] of patches)
;file-close

end

;;------------------------------------------------------------------------------------
;; Get sparawling population from nearby settlement - so that new populations make sense
to populate-sprawl

; Employed
let move-pop 0.0
ask patch-here [ set move-pop (matrix:get transfer_pop 0 0) ]
ask tourops with [ (home-settlement = current-place) and (income > 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 1 0) ]
ask fishers with [ (home-settlement = current-place) and (income > 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 2 0) ]
ask farmers with [ (home-settlement = current-place) and (income > 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 3 0) ]
ask fishfarmers with [ (home-settlement = current-place) and (income > 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 4 0) ]
ask loggers with [ (home-settlement = current-place) and (income > 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 5 0) ]
ask miners with [ (home-settlement = current-place) and (income > 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 6 0) ]
ask plantworkers with [ (home-settlement = current-place) and (income > 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 7 0) ]
ask keepers with [ (home-settlement = current-place) and (income > 0.0)][ set members (members + move-pop)]

; Unemployed
ask patch-here [ set move-pop (matrix:get transfer_pop 0 1) ]
ask tourops with [ (home-settlement = current-place) and (income = 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 1 1) ]
ask fishers with [ (home-settlement = current-place) and (income = 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 2 1) ]
ask farmers with [ (home-settlement = current-place) and (income = 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 3 1) ]
ask fishfarmers with [ (home-settlement = current-place) and (income = 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 4 1) ]
ask loggers with [ (home-settlement = current-place) and (income = 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 5 1) ]
ask miners with [ (home-settlement = current-place) and (income = 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 6 1) ]
ask plantworkers with [ (home-settlement = current-place) and (income = 0.0)][ set members (members + move-pop)]
ask patch-here [ set move-pop (matrix:get transfer_pop 7 1) ]
ask keepers with [ (home-settlement = current-place) and (income = 0.0)][ set members (members + move-pop)]

; Rest of the community
ask patch-here [ set move-pop (matrix:get transfer_pop 8 0) ]
ask community with [ home-settlement = current-place ][ set members (members + move-pop)]

end

;;------------------------------------------------------------------------------------
;; Get slope-index based on slope
to get-slope-index
if (slope < slope_thresh1) [ set slope-index 1 ]
if ((slope >= slope_thresh1) and (slope < slope_thresh2)) [ set slope-index 2 ]
if ((slope >= slope_thresh2) and (slope < slope_thresh3)) [ set slope-index 3 ]
if ((slope >= slope_thresh3) and (slope < slope_thresh4)) [ set slope-index 4 ]
if ((slope >= slope_thresh4) and (slope < slope_thresh5)) [ set slope-index 5 ]
if (slope >= slope_thresh5) [ set slope-index 6 ]
if (is-land? = false) [ set slope-index 0 ]  ;; as sea gets own index
end

;;------------------------------------------------------------------------------------
;; Initialise foodweb components

to init-foodweb

print "Finisalise foodweb initialisation"

;; Nothing to do in this version as actually read in

end

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;; RUN MODEL
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;------------------------------------------------------------------------------------
;; Step through the tick
to go

;; record keeping
;output-type "start at " output-type date-and-time

;; Update time
set Year (Year + Time_Step)
set Month (Month + 1)
if (Month > 12) [ set Month 1]

;; Update cellular automata transitions
set-suitabilities
if ( Year > Time_Step) [ do-use-transition ]  ; Don't do it on the first time step

;; Update environment and foodweb
do-climate-n-forcing
do-plumes
do-landuse
do-mangroves
do-ecology
do-sanity-checks
get-C

;; Update human activities
do-employment
do-demography
do-forestry-farming
do-fishing
do-tourism
do-industries
do-development
do-macro-econ

;; Update reporting
calc-new-indicators
write-output
update-view

tick
;; record keeping and stopping
if (Year > Run_Length) [
                        output-type " end at " output-print date-and-time
                        stop ]

end

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;; PREPATORY ROUTINES - CLIMATE AND SUITABILITY
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;-----------------------------------------------------------------------------------
;; Rewnew suitabilities before doing anything else
;; assumes prob_transition (stochastic_scalar + road_accessibility * suitability * zoning * neighbour_influence)
to set-suitabilities

;print "Set suitabilities"

ask patches [
             set fishcatch 0.0  ;; so iniitalised for the next round
             ifelse (elevation < 0.0)
             [ set is-land? false ]
             [ set is-land? true ]
             ]

set land-patches (patch-set (patches with [is-land? = true]))
set water-patches (patch-set (patches with [is-land? = false]))
ask patches [
             set soil-prod-orig 1.0
             let seacount (count neighbors with [is-land? = false])
             ifelse (( seacount > 0 ) and ( is-land? = true ))
             [ set is-coastal? true ]
             [ set is-coastal? false ]
             ]
set coast-patches (patch-set (patches with [is-coastal? = true]))

;print "Coasts done"

;; Find new cells transitioning to mangrove
ask coast-patches
[
 if (is-urban? = false) [
                         if ((elevation <= 0.5) and (suitability-mangrove = 0))[
                                                                                let num-mang (count neighbors with [mangrove-cover > 0.0])
                                                                                let num-beach (count neighbors with [beach-cover > 0.0])
                                                                                ifelse (num-mang > num-beach)
                                                                                [ set suitability-mangrove 1.0 ]
                                                                                [ set suitability-mangrove 0.0
                                                                                 set beach-cover 1.0 ] ;; i.e. it is a beach now
                                                                                ]
                         ]
 ]

;print "Mangrove suitabilities"

;; set fisheries suitability
ask water-patches [
                   let cell_width (sqrt cell_area)
                   let dist_effect (1 + cell_width * ([distance myself] of one-of settlements with-min [distance myself]))
                   set suitability-fishery ( harvestable-resources * dist_effect)
                   
                   ;; Also set land activities to zero if marine
                   set suitability-mangrove 0.0
                   set suitability-forest 0.0
                   set suitability-plantation 0.0
                   set suitability-crop 0.0
                   set suitability-urban 0.0
                   
                   ]

;print "Fisheries suitabilities"

;; suitability for different land uses (marine associated are set above already)
; forest (natural, state1 = grassland), plantation (forest), crop, aquaculture, urban, tourism, mining, other
;; calculation uses the following characters
; altitude, slope, rainfall, temperature, distance to road, distance to settlement (influence zone), distance to water
ask land-patches [
                  
                  ;type "Doing patch " type pxcor type "-" print pycor
                  
                  ; first get rainfall and elevation indices so can use it later
                  get-rain-index
                  get-elev-index
                  
                  ;; probab transition between landuses calculated from
                  ;; prob_transition ( suitability * accessibility * weights + random_element  )
                  ;; where weights dictated on distance of cell with type x land use (to a max radius of y, if beyond y then then set weight to 0
                                                                                      ;; weights can be negative (repulsive) depending on the influence curves
                                                                                      
                                                                                      ; get suitability term (basically suitability to each activity type given the current state, temperature, rainfall etc)
                                                                                      get-suitability
                                                                                      
                                                                                      ; get weights terms (sum of factor-x * influence-curve) where influence-curve is based on distance-to-cell-of-type-x
                                                                                      get-weights
                                                                                      
                                                                                      ; get accessibility term (for now just assume accessibility to road and water are ony features of concern)
                                                                                      let cell_width (sqrt cell_area)
                                                                                      set road_accessibility (1 + cell_width * ([distance myself] of min-one-of patches with [ is-road? = true ] [distance myself] ))
                                                                                      set distance-to-sea (1 + cell_width * ([distance myself] of one-of coast-patches with-min [distance myself]))
                                                                                      let min-access 0.0
                                                                                      ifelse (road_accessibility < distance-to-sea) [ set min-access road_accessibility ] [ set min-access distance-to-sea ]
                                                                                      
                                                                                      ; stochastic terms (if appropriate) - one per land type to be dealt with
                                                                                      let random_element matrix:make-constant 8 1 0.0
                                                                                      if (is-stochastic? = true) [
                                                                                                                  let counter 0
                                                                                                                  while [ counter < 11 ][
                                                                                                                                         let cell-value random 1000
                                                                                                                                         set cell-value (1.0 - 1.0 * ln cell-value )
                                                                                                                                         matrix:set random_element counter 0 cell-value
                                                                                                                                         set counter (counter + 1)
                                                                                                                                         ]
                                                                                                                  ]
                                                                                      
                                                                                      ; get final new ranked potential states
                                                                                      let sc matrix:get suitability-combo 3 0    ; forest
                                                                                      let wgt matrix:get suitability-weights 3 0
                                                                                      let re matrix:get random_element 0 0
                                                                                      let access 1.0
                                                                                      set suitability-forest ( sc * wgt * access + re )
                                                                                      
                                                                                      set sc matrix:get suitability-combo 4 0    ; plantation
                                                                                      set wgt matrix:get suitability-weights 4 0
                                                                                      set re matrix:get random_element 1 0
                                                                                      ifelse (road_accessibility = 0) [ set access 0.000001 ]
                                                                                      [ set access (cell_width / road_accessibility) ]
                                                                                      set suitability-plantation ( sc * wgt * access + re )
                                                                                      
                                                                                      set sc matrix:get suitability-combo 5 0    ; crop
                                                                                      set wgt matrix:get suitability-weights 5 0
                                                                                      set re matrix:get random_element 2 0
                                                                                      ifelse (road_accessibility = 0) [ set access 0.000001 ]
                                                                                      [ set access (cell_width / road_accessibility) ]
                                                                                      set suitability-crop ( sc * wgt * access + re )
                                                                                      
                                                                                      set sc matrix:get suitability-combo 6 0    ; aquaculture
                                                                                      set wgt matrix:get suitability-weights 6 0
                                                                                      set re matrix:get random_element 3 0
                                                                                      ifelse (distance-to-sea < (sqrt cell_area + 0.01)) [ set access 1.0] [ set access 0.0 ]
                                                                                      set suitability-aquacult ( sc * wgt * access + re )
                                                                                      
                                                                                      ;if ((Year < 2) or (Year > 30)) [
                                                                                                                       ;  file-open "log.txt"
                                                                                                                       ;  file-type "Time: " file-type Year file-type " x " file-type pxcor file-type " y " file-type pycor file-type " is-land? " file-type is-land?  file-type " suitability-aquacult " file-type suitability-aquacult
                                                                                                                       ;  file-type " sc " file-type sc file-type " wgt " file-type wgt file-type " access " file-type access file-type " re " file-print re
                                                                                                                       ;  file-close
                                                                                                                       ;]
                                                                                      
                                                                                      set sc matrix:get suitability-combo 7 0    ; urban
                                                                                      set wgt matrix:get suitability-weights 7 0
                                                                                      set re matrix:get random_element 6 0
                                                                                      set access (cell_width / min-access)
                                                                                      set suitability-urban ( sc * wgt * access + re )
                                                                                      
                                                                                      set sc matrix:get suitability-combo 8 0    ; tourism
                                                                                      set wgt matrix:get suitability-weights 8 0
                                                                                      set re matrix:get random_element 5 0
                                                                                      set access (cell_width / min-access)
                                                                                      set suitability-tourism ( sc * wgt * access + re )
                                                                                      
                                                                                      set sc matrix:get suitability-combo 9 0    ; mining
                                                                                      set wgt matrix:get suitability-weights 9 0
                                                                                      set re matrix:get random_element 6 0
                                                                                      set access (cell_width / min-access)
                                                                                      set suitability-mining ( sc * wgt * access + re )
                                                                                      
                                                                                      set sc matrix:get suitability-combo 10 0    ; other
                                                                                      set wgt matrix:get suitability-weights 10 0
                                                                                      set re matrix:get random_element 7 0
                                                                                      set access (cell_width / min-access)
                                                                                      set suitability-other ( sc * wgt * access + re )
                                                                                      
                                                                                      ;; Now for areas that are already urban make sure to zero out incompatible land use types
                                                                                      if (is-urban? = true)
                                                                                      [ set suitability-forest 0.0
                                                                                       set suitability-plantation 0.0
                                                                                       set suitability-crop 0.0
                                                                                       set suitability-aquacult 0.0
                                                                                       set suitability-mangrove 0.0  ;; As assume people do something to save their village from becoming mangroves - TO DO IN FUTURE rethink this assumption
                                                                                       ]
                                                                                      ]
                                                                                      
                                                                                      find-tot-suitability
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Find total suitability for each activity - used in the macroeconomic model
                                                                                      to find-tot-suitability
                                                                                      let tot-water 0.0
                                                                                      let tot-beach 0.0
                                                                                      let tot-mangrove 0.0
                                                                                      let tot-forest 0.0
                                                                                      let tot-plantation 0.0
                                                                                      let tot-crop 0.0
                                                                                      let tot-aquacult 0.0
                                                                                      let tot-urban 0.0
                                                                                      let tot-tourism 0.0
                                                                                      let tot-mining 0.0
                                                                                      let tot-other 0.0
                                                                                      let tot-fishery 0.0
                                                                                      
                                                                                      ask patches [
                                                                                                   if (is-land? = false) [ set tot-water (tot-water + 1.0)
                                                                                                                          set tot-fishery (tot-fishery + suitability-fishery)]
                                                                                                   if (beach-cover > 0.0) [ set tot-beach (tot-beach + beach-cover)]
                                                                                                   if (mangrove-cover > 0.0) [ set tot-mangrove (tot-mangrove + suitability-mangrove)]
                                                                                                   if ((forest-state = 2) or (forest-state = 3)) [ set tot-forest (tot-forest + suitability-forest)]
                                                                                                   if (forest-state = 4) [ set tot-plantation (tot-plantation + suitability-plantation)]
                                                                                                   if (forest-state = 1) [ set tot-crop (tot-crop + suitability-crop)]
                                                                                                   if (is-aquacult? = true) [ set tot-aquacult (tot-aquacult + suitability-aquacult)]
                                                                                                   if (is-urban? = true) [ set tot-urban (tot-urban + suitability-urban)]
                                                                                                   if (num-tourism > 0) [ set tot-tourism (tot-tourism + suitability-tourism)]
                                                                                                   if (num-mining > 0) [ set tot-mining (tot-mining + suitability-mining)]
                                                                                                   if (num-other > 0) [ set tot-other (tot-other + suitability-other)]
                                                                                                   ]
                                                                                      
                                                                                      ; Populate or update tot-suitability vector
                                                                                      matrix:set tot_suitability 0 0 tot-water
                                                                                      matrix:set tot_suitability 1 0 tot-beach
                                                                                      matrix:set tot_suitability 2 0 tot-mangrove
                                                                                      matrix:set tot_suitability 3 0 tot-forest
                                                                                      matrix:set tot_suitability 4 0 tot-plantation
                                                                                      matrix:set tot_suitability 5 0 tot-crop
                                                                                      matrix:set tot_suitability 6 0 tot-aquacult
                                                                                      matrix:set tot_suitability 7 0 tot-urban
                                                                                      matrix:set tot_suitability 8 0 tot-tourism
                                                                                      matrix:set tot_suitability 9 0 tot-mining
                                                                                      matrix:set tot_suitability 10 0 tot-other
                                                                                      matrix:set tot_suitability 11 0 tot-fishery
                                                                                      
                                                                                      ; Initial suitability
                                                                                      if (Year = 0) [
                                                                                                     matrix:set tot_suitability 1 1 tot-water
                                                                                                     matrix:set tot_suitability 2 1 tot-beach
                                                                                                     matrix:set tot_suitability 3 1 tot-mangrove
                                                                                                     matrix:set tot_suitability 4 1 tot-forest
                                                                                                     matrix:set tot_suitability 5 1 tot-plantation
                                                                                                     matrix:set tot_suitability 6 1 tot-crop
                                                                                                     matrix:set tot_suitability 7 1 tot-aquacult
                                                                                                     matrix:set tot_suitability 8 1 tot-urban
                                                                                                     matrix:set tot_suitability 9 1 tot-tourism
                                                                                                     matrix:set tot_suitability 10 1 tot-mining
                                                                                                     matrix:set tot_suitability 11 1 tot-other
                                                                                                     matrix:set tot_suitability 12 1 tot-fishery
                                                                                                     ]
                                                                                      
                                                                                      ;print "Total suitability done"
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Get suitability of this cell for each activity type given the current state, altitude, slope,
                                                                                      ;; rainfall, temperature, distance to road, distance to settlement (influence zone), distance to water
                                                                                      ;; Assumes uses are
                                                                                      ;;   0: water (not possible on land patches)
                                                                                      ;;   1: beach (only coastal)
                                                                                      ;;   2: mangrove (only coastal)
                                                                                      ;;   3: forest (natural, state1 = grassland)
                                                                                      ;;   4: plantation (forest)
                                                                                      ;;   5: crop
                                                                                      ;;   6: aquaculture (assumed to only occur in marine or coastal locations)
                                                                                      ;;   7: urban
                                                                                      ;;   8: tourism
                                                                                      ;;   9: mining
                                                                                      ;;   10: other
                                                                                      ;;   11: fishery
                                                                                      
                                                                                      to get-suitability
                                                                                      
                                                                                      ;print "Get suitability"
                                                                                      
                                                                                      ; set water, beach and mangrove
                                                                                      
                                                                                      ; set the rest
                                                                                      let counter 3    ; Don't bother doing water, beach and mangrove as they're determined in other ways
                                                                                      while [ counter < 11 ][
                                                                                                             ; atlas based
                                                                                                             let forest-scale 1.0
                                                                                                             ifelse (forest-state <= 1) [ set forest-scale matrix:get suitability-atlas counter 1 ]  ; grassland
                                                                                                             [ ifelse (forest-state = 2)  [ set forest-scale matrix:get suitability-atlas counter 2 ] ; early forest
                                                                                                              [ set forest-scale matrix:get suitability-atlas counter 3 ]] ; mature forest
                                                                                                             let crop-scale matrix:get suitability-atlas counter 4
                                                                                                             let urban-scale matrix:get suitability-atlas counter 5
                                                                                                             let atlas-suit ( forest-cover * forest-scale + crop-cover * crop-scale + urban-cover * urban-scale )
                                                                                                             
                                                                                                             ; current state based
                                                                                                             let beach-scale matrix:get suitability-actual counter 1
                                                                                                             let mangrove-scale matrix:get suitability-actual counter 2
                                                                                                             set forest-scale matrix:get suitability-actual counter 3
                                                                                                             let plant-scale matrix:get suitability-actual counter 4
                                                                                                             set crop-scale matrix:get suitability-actual counter 5
                                                                                                             let aquacult-scale matrix:get suitability-actual counter 6
                                                                                                             set urban-scale matrix:get suitability-actual counter 7
                                                                                                             let tourism-scale matrix:get suitability-actual counter 8
                                                                                                             let mining-scale matrix:get suitability-actual counter 9
                                                                                                             let other-scale matrix:get suitability-actual counter 10
                                                                                                             let current-suit ( beach-scale * beach-cover + mangrove-scale * mangrove-cover + forest-scale * forest-cover + plant-scale * plantation-cover + crop-scale * crop-cover + aquacult-scale * aquacult-cover + urban-scale * urban-cover )
                                                                                                             set current-suit ( current-suit + tourism-scale * num-tourism + mining-scale * num-mining + other-scale * num-other )
                                                                                                             
                                                                                                             ; tenure based (from planning zones fixed throughout run)
                                                                                                             let tenure-suit matrix:get suitability-tenure counter zone-index
                                                                                                             let compliance-check random-float 1.0
                                                                                                             if (compliance-check > prop-comply) [ set tenure-suit max-suit ]
                                                                                                             
                                                                                                             ; capacity based (from anthropogenic capacity index fixed throughout run)
                                                                                                             let cap-suit matrix:get suitability-cap counter cap-index
                                                                                                             
                                                                                                             ; zoning based
                                                                                                             set forest-scale matrix:get suitability-biozone counter 1
                                                                                                             set mangrove-scale matrix:get suitability-biozone counter 2
                                                                                                             set urban-scale matrix:get suitability-biozone counter 3
                                                                                                             let zone-suit ( forest-cover * forest-scale + mangrove-cover * mangrove-scale + urban-cover * urban-scale )
                                                                                                             
                                                                                                             ; rainfall based
                                                                                                             let rain-suit matrix:get suitability-cap counter rain-index
                                                                                                             
                                                                                                             ; slope based
                                                                                                             let slope-suit matrix:get suitability-slope counter slope-index
                                                                                                             
                                                                                                             ; elevation based
                                                                                                             let elev-suit matrix:get suitability-elev counter elev-index
                                                                                                             
                                                                                                             ; factor weights
                                                                                                             let atlas-scale matrix:get suitability-factor counter 0
                                                                                                             let actual-scale matrix:get suitability-factor counter 1
                                                                                                             let tenure-scale matrix:get suitability-factor counter 2
                                                                                                             let cap-scale matrix:get suitability-factor counter 3
                                                                                                             let zone-scale matrix:get suitability-factor counter 4
                                                                                                             let rain-scale matrix:get suitability-factor counter 5
                                                                                                             let slope-scale matrix:get suitability-factor counter 6
                                                                                                             let elev-scale matrix:get suitability-factor counter 7
                                                                                                             let suit-value ( atlas-scale * atlas-suit + actual-scale * current-suit + tenure-scale * tenure-suit + cap-scale * cap-suit + zone-scale * zone-suit + rain-scale * rain-suit + slope-scale * slope-suit + elev-scale * elev-suit )
                                                                                                             matrix:set suitability-combo counter 0 suit-value
                                                                                                             
                                                                                                             set counter (counter + 1)
                                                                                                             ]
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Get rain-index based on rainfall
                                                                                      to get-rain-index
                                                                                      if (rainfall < rain_thresh1) [ set rain-index 2 ]
                                                                                      if ((rainfall >= rain_thresh1) and (rainfall < rain_thresh2)) [ set rain-index 3 ]
                                                                                      if ((rainfall >= rain_thresh2) and (rainfall < rain_thresh3)) [ set rain-index 4 ]
                                                                                      if ((rainfall >= rain_thresh3) and (rainfall < rain_thresh4)) [ set rain-index 5 ]
                                                                                      if (rainfall >= rain_thresh4) [ set rain-index 6 ]
                                                                                      if (is-land? = false) [ set rain-index 1 ]  ;; as sea gets own index
                                                                                      end
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Get elev-index based on elevation
                                                                                      to get-elev-index
                                                                                      let dcounter 1.0
                                                                                      let counter 0
                                                                                      let elev-levels 11
                                                                                      while [counter < elev-levels ] [
                                                                                                                      let elev-test ( 0.0 + (dcounter - 1.0) * elev-bands )
                                                                                                                      if ( elevation < elev-test )
                                                                                                                      [ set elev-index counter
                                                                                                                       set counter elev-levels ]
                                                                                                                      if (counter = ( elev-levels - 1 )) [ set elev-index counter ]  ;; Set to highest level if not set by the last iteration
                                                                                                                      set dcounter (dcounter + 1.0)
                                                                                                                      set counter (counter + 1)
                                                                                                                      ]
                                                                                      end
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Get weights for each cell based on activities in neighbourhood - called from within land-patches above
                                                                                      ;; This is based on influence curves so can have "attraction" as well as "repulsion"
                                                                                      ;; There are four influence equation types at present - linear, logistic, exponential and lognormal
                                                                                      ;; Assumes uses are
                                                                                      ;;   0: water (not possible on land patches)
                                                                                      ;;   1: beach (only coastal)
                                                                                      ;;   2: mangrove (only coastal)
                                                                                      ;;   3: forest (natural, state1 = grassland)
                                                                                      ;;   4: plantation (forest)
                                                                                      ;;   5: crop
                                                                                      ;;   6: aquaculture (assumed to only occur in marine or coastal locations)
                                                                                      ;;   7: urban
                                                                                      ;;   8: tourism
                                                                                      ;;   9: mining
                                                                                      ;;   10: other
                                                                                      to get-weights
                                                                                      
                                                                                      let cell_width (sqrt cell_area)
                                                                                      let rad ceiling cell_width / 250.0
                                                                                      if (rad < 1) [ set rad 1 ]
                                                                                      
                                                                                      ask patches in-radius rad [
                                                                                                                 let dist distance myself
                                                                                                                 if(is-land? = false) [ matrix:set suitability-weights 1 0 1.0]  ;; water
                                                                                                                 if(is-coastal? = true)
                                                                                                                 [ matrix:set suitability-weights 2 0 1.0                      ;; beach
                                                                                                                   matrix:set suitability-weights 3 0 1.0 ]                    ;; mangrove
                                                                                                                 
                                                                                                                 let counter 3    ; Water, beach and mangrove already done above
                                                                                                                 while [ counter < 11 ][
                                                                                                                                        let curve-type matrix:get suitability-curve counter 0
                                                                                                                                        let curve-a matrix:get suitability-curve counter 1
                                                                                                                                        let curve-b matrix:get suitability-curve counter 2
                                                                                                                                        let curve-c matrix:get suitability-curve counter 3
                                                                                                                                        let curve-d matrix:get suitability-curve counter 4
                                                                                                                                        
                                                                                                                                        let wgt 1.0
                                                                                                                                        if (curve-type = 1) [ set wgt ( curve-a + dist * curve-b ) ] ; linear
                                                                                                                                        if (curve-type = 2) [ set wgt ( curve-c + curve-d * (curve-a / (curve-a + ( 1.0 - curve-a ) * exp(-1.0 * curve-b * dist))) ) ] ; logistic
                                                                                                                                        if (curve-type = 3) [ set wgt ( curve-a + curve-b * exp(curve-c * dist) ) ] ; exponential
                                                                                                                                        if (curve-type = 4) [ set wgt ( curve-c * exp(-1.0 * (( ln(dist) - curve-b) ^ 2.0) / (( 2.0 * curve-a) ^ 2.0)) / (dist * curve-a * sqrt(2.0 * pi))) ] ; lognormal
                                                                                                                                        
                                                                                                                                        matrix:set suitability-weights counter 0 wgt
                                                                                                                                        set counter (counter + 1)
                                                                                                                                        ]
                                                                                                                 
                                                                                                                 ]
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Environment routines
                                                                                      to do-climate-n-forcing
                                                                                      
                                                                                      ;print "Do climate forcing"
                                                                                      
                                                                                      let counter 0
                                                                                      
                                                                                      ifelse (simple-climate? = true)
                                                                                      [
                                                                                       ;; simple climate model from SimLucia, relating temperature change, precipitation and sea-level rise
                                                                                       let this_temp (temp_range * COS(2.0 * PI * (Month * 30 - temp_offset) / 365.0) + base_temp)
                                                                                       set temp_step ( Time_Step * (tot_temp_inc / Run_Length))
                                                                                       set storm_freq_step ( Rain_coefftA * temp_step * temp_step + Rain_coefftB * temp_step + Rain_coefftC )
                                                                                       ask patches [
                                                                                                    set temperature (this_temp + temp_step)
                                                                                                    if ( is-land? = true) [ set temperature (temperature + temp_land_vs_sea) ]   ;; TO DO IN FUTURE - make this a file read in ore more flexible/dynamic
                                                                                                    set rainfall ( rainfall + storm_freq_step * avg_rain_per_storm)
                                                                                                    ]
                                                                                       set avg_rainfall (mean [ rainfall ] of patches)
                                                                                       ]
                                                                                      [
                                                                                       ;; TO DO IN FUTURE allow for changing spatial file
                                                                                       print "The version that reads in time varying file is not ready yet - recode and remove stop command"
                                                                                       stop
                                                                                       
                                                                                       ;; load climate from file based on CMIP5 or other IPCC products
                                                                                       ;; load the temperature data file - assume for now entire areas has same temperature
                                                                                       file-open "climate-spatial-forcing-file"
                                                                                       while [ not file-at-end? ]
                                                                                       [
                                                                                        let next-X file-read
                                                                                        let next-Y file-read
                                                                                        let next-temp file-read
                                                                                        let next-rise file-read
                                                                                        
                                                                                        set counter (counter + 1)
                                                                                        if (counter > last_loaded)
                                                                                        [
                                                                                         ask patch next-X next-Y
                                                                                         [
                                                                                          set temperature next-temp
                                                                                          set elevation (elevation - next-rise)
                                                                                          ifelse(elevation < 0)
                                                                                          [ set is-land? false
                                                                                           ;; TO DO IN FUTURE deal with this transition!! (Reset industries/land-use, is-coastal? etc)
                                                                                           ]
                                                                                          [ set is-land? true ]
                                                                                          
                                                                                          ]
                                                                                         
                                                                                         set last_loaded counter
                                                                                         ]
                                                                                        ]
                                                                                       file-close
                                                                                       ]
                                                                                      
                                                                                      ;; Load disturbance forcing file for climate and economics
                                                                                      set counter 0
                                                                                      set last_loaded (last_loaded + 1)
                                                                                      file-open climate-forcing-file
                                                                                      while [ (not file-at-end?) and (counter < (last_loaded + 1)) ][
                                                                                                                                                     if (counter = last_loaded)
                                                                                                                                                     [ set disturb_rate_climate file-read
                                                                                                                                                      set food-costs file-read
                                                                                                                                                      set C-value file-read
                                                                                                                                                      matrix:set external-demand 0 0 file-read      ; forestry
                                                                                                                                                      matrix:set external-demand 1 0 file-read      ; plantations
                                                                                                                                                      matrix:set external-demand 2 0 file-read      ; crops
                                                                                                                                                      matrix:set external-demand 3 0 file-read      ; aquaculture
                                                                                                                                                      matrix:set external-demand 4 0 file-read      ; tourism
                                                                                                                                                      matrix:set external-demand 5 0 file-read      ; mining
                                                                                                                                                      matrix:set external-demand 6 0 file-read      ; other (services/industries in urban areas)
                                                                                                                                                      matrix:set external-demand 7 0 file-read      ; fisheries
                                                                                                                                                      set interest-rate file-read
                                                                                                                                                      ]
                                                                                                                                                     set counter (counter + 1)
                                                                                                                                                     ]
                                                                                      file-close
                                                                                      
                                                                                      if (use-interest-rate? = false) [ set interest-rate 0.0 ]
                                                                                      set used-blue-econ-thresh (used-blue-econ-thresh * (1.0 + interest-rate))
                                                                                      set used-blue-econ-opt (used-blue-econ-opt * (1.0 + interest-rate))
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;; SEDIMENT PLUMES
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Find the sediment plume due to deforestation
                                                                                      
                                                                                      to do-plumes
                                                                                      ask rivers [
                                                                                                  let current_place self
                                                                                                  let current_cover (sum [forest-cover] of patches with [water_shed = ([shed_id] of current_place)])
                                                                                                  if (current_cover = 0) [ set current_cover 0.0001 ]
                                                                                                  let cover_scalar (orig_cover / current_cover)
                                                                                                  set new_sed (orig_flow * cover_scalar)
                                                                                                  ask patches with [(river_mouth > 0) and (water_shed = ([shed_id] of current_place))] [ set sed_flow ([new_sed] of current_place) ]
                                                                                                  ]
                                                                                      
                                                                                      let dispersal_time (floor((sqrt cell_area) / avg_current_strength ))
                                                                                      if (dispersal_time < 1) [ set dispersal_time 1 ]
                                                                                      repeat dispersal_time [diffuse sed_flow diffuse_strength ]
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;; MARINE ECOLOGY
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Production model for fish biomass
                                                                                      ;;
                                                                                      
                                                                                      to do-ecology
                                                                                      
                                                                                      ;print "Do marine ecology"
                                                                                      
                                                                                      ;; Do the marine ecology
                                                                                      ask water-patches [
                                                                                                         
                                                                                                         ; Find harvest
                                                                                                         let harvest (fishing_effort * catchability * fish-biomass)
                                                                                                         if (fish-biomass < harvest) [ set harvest fish-biomass ]
                                                                                                         set fishcatch harvest
                                                                                                         
                                                                                                         ; Put in climate effect on growth
                                                                                                         let growth_rate_scalar ( 1.0 - ( SST_coefft * ( temperature - SSTbase )))
                                                                                                         
                                                                                                         ; Calculate new biomass
                                                                                                         let capacity_check 1.0
                                                                                                         if ( carrying_capacity > 0.0)
                                                                                                         [ set capacity_check ((fish-biomass / carrying_capacity) ^ fish_production_mu) ]
                                                                                                         let growth (fish_growth_rate * growth_rate_scalar * fish-biomass * ( 1.0 - capacity_check ))
                                                                                                         set fish-biomass (fish-biomass + growth - harvest)
                                                                                                         
                                                                                                         ;; Sanity check
                                                                                                         if (fish-biomass < 0.0) [ set fish-biomass 0.0 ]
                                                                                                         
                                                                                                         ]
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      
                                                                                      to do-mangroves
                                                                                      
                                                                                      ;print "Do mangroves"
                                                                                      
                                                                                      ask coast-patches [
                                                                                                         
                                                                                                         ; Find harvest
                                                                                                         let harvest (mangrove-harvest * mangrove-cover)
                                                                                                         if (harvest > mangrove-cover) [ set harvest mangrove-cover ]
                                                                                                         
                                                                                                         ; Calculate new biomass
                                                                                                         let capacity_check 1.0
                                                                                                         set capacity_check (mangrove-cover ^ mangrove_prod_mu)   ;; As mangrove_cover of 1.0 is max possible you don't need an explicit carrying_capacity
                                                                                                         let growth (mang_growth_rate * mangrove-cover * ( 1.0 - capacity_check ))
                                                                                                         set mangrove-cover (mangrove-cover + growth - harvest)
                                                                                                         
                                                                                                         ;; Sanity check
                                                                                                         if (mangrove-cover < 0.0) [ set mangrove-cover 0.0 ]
                                                                                                         
                                                                                                         set mangrove-above-biom (mangrove-cover * mass_per_area_wood)
                                                                                                         
                                                                                                         ]
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;; SANITY CHECKS
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      to do-sanity-checks
                                                                                      
                                                                                      ask water-patches [
                                                                                                         if ( fish-biomass < 0.0 ) [ set fish-biomass 0.0 ]
                                                                                                         ]
                                                                                      
                                                                                      ask land-patches [
                                                                                                        set fish-biomass 0.0
                                                                                                        
                                                                                                        if (mangrove-above-biom < 0.0) [ set mangrove-above-biom 0.0 ]
                                                                                                        if (mangrove-cover < 0.0) [ set mangrove-cover 0.0 ]
                                                                                                        ]
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;; DEMOGRAPHY
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Employment per sector - for each settlement see if local employment can support the labour force
                                                                                      ;; Note: to minimise numbers of agents there are 2 of each human occupation per settlement
                                                                                      ;; - one employed, one unemployed and members are shuffled between them as jobs turn over
                                                                                      to do-employment
                                                                                      
                                                                                      ;print "Do employment"
                                                                                      
                                                                                      ask settlements [
                                                                                                       let new_jobs 0.0
                                                                                                       let skilled_workers 0.0
                                                                                                       set tot_unemployment 0.0
                                                                                                       set current-place self
                                                                                                       
                                                                                                       ; Deal with tourism jobs
                                                                                                       let this_num_jobs (sum [members] of tourops with [ home-settlement = current-place ]) ; number of people with the skill
                                                                                                       set skilled_workers (skilled_workers + this_num_jobs)
                                                                                                       let this_jobs_avail (sum [num-tourism] of patches with [ my-settlement = current-place ])   ; number of active businesses basd on demand
                                                                                                       let job_diff ( this_jobs_avail - this_num_jobs  )                                ; number of people vs jobs
                                                                                                       set new_jobs ( new_jobs + job_diff )                                                ; total number of jobs  (to drive migration)
                                                                                                       let num_employed (sum [members] of tourops with [(home-settlement = current-place) and (income > 0.0)])  ; find number already employed - so can see if jobs available for unemployed
                                                                                                       ifelse (num_employed > this_jobs_avail)
                                                                                                       [ ask tourops-here with [income = 0.0] [ set members ( members + ( num_employed - this_jobs_avail ))  ]]   ;; move employed to unemployed pool
                                                                                                       [ ask tourops-here with [income > 0.0] [ let num_avail (min list members (this_jobs_avail - num_employed) )
                                                                                                                                               set members ( members + num_avail )  ]]   ;; move unemployed to employed pool
                                                                                                       set this_num_jobs (sum [members] of tourops with [ home-settlement = current-place ])
                                                                                                       let new_positions ( this_jobs_avail - this_num_jobs  )
                                                                                                       matrix:set job-adds 0 0 new_positions
                                                                                                       set tot_unemployment (tot_unemployment + (sum [members] of tourops with [(home-settlement = current-place) and (income = 0.0)]))
                                                                                                       
                                                                                                       ; Deal with fisheries jobs
                                                                                                       set this_num_jobs (sum [members] of fishers with [ home-settlement = current-place ]) ; number of people with the skill
                                                                                                       set skilled_workers (skilled_workers + this_num_jobs)
                                                                                                       set this_jobs_avail (sum [num-fisheries] of patches with [ my-settlement = current-place ])   ; number of active businesses basd on demand
                                                                                                       set job_diff ( this_jobs_avail - this_num_jobs  )                                ; number of people vs jobs
                                                                                                       set new_jobs ( new_jobs + job_diff )                                                ; total number of jobs  (to drive migration)
                                                                                                       set num_employed (sum [members] of fishers with [(home-settlement = current-place) and (income > 0.0)])  ; find number already employed - so can see if jobs available for unemployed
                                                                                                       ifelse (num_employed > this_jobs_avail)
                                                                                                       [ ask fishers-here with [income = 0.0] [ set members ( members + ( num_employed - this_jobs_avail ))  ]]   ;; move employed to unemployed pool
                                                                                                       [ ask fishers-here with [income > 0.0] [ let num_avail (min list members (this_jobs_avail - num_employed) )
                                                                                                                                               set members ( members + num_avail )  ]]   ;; move unemployed to employed pool
                                                                                                       set this_num_jobs (sum [members] of fishers with [ home-settlement = current-place ])
                                                                                                       set new_positions ( this_jobs_avail - this_num_jobs  )
                                                                                                       matrix:set job-adds 1 0 new_positions
                                                                                                       
                                                                                                       ; Deal with farmers jobs
                                                                                                       set this_num_jobs (sum [members] of farmers with [ home-settlement = current-place ]) ; number of people with the skill
                                                                                                       set skilled_workers (skilled_workers + this_num_jobs)
                                                                                                       set this_jobs_avail (sum [num-farming] of patches with [ my-settlement = current-place ])   ; number of active businesses basd on demand
                                                                                                       set job_diff ( this_jobs_avail - this_num_jobs  )                                ; number of people vs jobs
                                                                                                       set new_jobs ( new_jobs + job_diff )                                                ; total number of jobs  (to drive migration)
                                                                                                       set num_employed (sum [members] of farmers with [(home-settlement = current-place) and (income > 0.0)])  ; find number already employed - so can see if jobs available for unemployed
                                                                                                       ifelse (num_employed > this_jobs_avail)
                                                                                                       [ ask farmers-here with [income = 0.0] [ set members ( members + ( num_employed - this_jobs_avail ))  ]]   ;; move employed to unemployed pool
                                                                                                       [ ask farmers-here with [income > 0.0] [ let num_avail (min list members (this_jobs_avail - num_employed) )
                                                                                                                                               set members ( members + num_avail )  ]]   ;; move unemployed to employed pool
                                                                                                       set this_num_jobs (sum [members] of farmers with [ home-settlement = current-place ])
                                                                                                       set new_positions ( this_jobs_avail - this_num_jobs  )
                                                                                                       matrix:set job-adds 2 0 new_positions
                                                                                                       
                                                                                                       ; Deal with fishfarmers jobs
                                                                                                       set this_num_jobs (sum [members] of fishfarmers with [ home-settlement = current-place ]) ; number of people with the skill
                                                                                                       set skilled_workers (skilled_workers + this_num_jobs)
                                                                                                       set this_jobs_avail ((sum [num-pens] of patches with [ my-settlement = current-place ]) / pen_per_worker)  ; number of active businesses basd on demand
                                                                                                       set job_diff ( this_jobs_avail - this_num_jobs  )                                ; number of people vs jobs
                                                                                                       set new_jobs ( new_jobs + job_diff )                                                ; total number of jobs  (to drive migration)
                                                                                                       set num_employed (sum [members] of fishfarmers with [(home-settlement = current-place) and (income > 0.0)])  ; find number already employed - so can see if jobs available for unemployed
                                                                                                       ifelse (num_employed > this_jobs_avail)
                                                                                                       [ ask fishfarmers-here with [income = 0.0] [ set members ( members + ( num_employed - this_jobs_avail ))  ]]   ;; move employed to unemployed pool
                                                                                                       [ ask fishfarmers-here with [income > 0.0] [ let num_avail (min list members (this_jobs_avail - num_employed) )
                                                                                                                                                   set members ( members + num_avail )  ]]   ;; move unemployed to employed pool
                                                                                                       set this_num_jobs (sum [members] of fishfarmers with [ home-settlement = current-place ])
                                                                                                       set new_positions ( this_jobs_avail - this_num_jobs  )
                                                                                                       matrix:set job-adds 3 0 new_positions
                                                                                                       
                                                                                                       ; Deal with forestry jobs
                                                                                                       set this_num_jobs (sum [members] of loggers with [ home-settlement = current-place ]) ; number of people with the skill
                                                                                                       set skilled_workers (skilled_workers + this_num_jobs)
                                                                                                       set this_jobs_avail (sum [num-forestry] of patches with [ my-settlement = current-place ])   ; number of active businesses basd on demand
                                                                                                       set job_diff ( this_jobs_avail - this_num_jobs  )                                ; number of people vs jobs
                                                                                                       set new_jobs ( new_jobs + job_diff )                                                ; total number of jobs  (to drive migration)
                                                                                                       set num_employed (sum [members] of loggers with [(home-settlement = current-place) and (income > 0.0)])  ; find number already employed - so can see if jobs available for unemployed
                                                                                                       ifelse (num_employed > this_jobs_avail)
                                                                                                       [ ask loggers-here with [income = 0.0] [ set members ( members + ( num_employed - this_jobs_avail ))  ]]   ;; move employed to unemployed pool
                                                                                                       [ ask loggers-here with [income > 0.0] [ let num_avail (min list members (this_jobs_avail - num_employed) )
                                                                                                                                               set members ( members + num_avail )  ]]   ;; move unemployed to employed pool
                                                                                                       set this_num_jobs (sum [members] of loggers with [ home-settlement = current-place ])
                                                                                                       set new_positions ( this_jobs_avail - this_num_jobs  )
                                                                                                       matrix:set job-adds 4 0 new_positions
                                                                                                       
                                                                                                       ; Deal with mining jobs
                                                                                                       set this_num_jobs (sum [members] of miners with [ home-settlement = current-place ]) ; number of people with the skill
                                                                                                       set skilled_workers (skilled_workers + this_num_jobs)
                                                                                                       set this_jobs_avail (sum [num-mining] of patches with [ mining-town = current-place ])   ; number of active businesses basd on demand
                                                                                                       set job_diff ( this_jobs_avail - this_num_jobs  )                                ; number of people vs jobs
                                                                                                       set new_jobs ( new_jobs + job_diff )                                                ; total number of jobs  (to drive migration)
                                                                                                       set num_employed (sum [members] of miners with [(home-settlement = current-place) and (income > 0.0)])  ; find number already employed - so can see if jobs available for unemployed
                                                                                                       ifelse (num_employed > this_jobs_avail)
                                                                                                       [ ask miners-here with [income = 0.0] [ set members ( members + ( num_employed - this_jobs_avail ))  ]]   ;; move employed to unemployed pool
                                                                                                       [ ask miners-here with [income > 0.0] [ let num_avail (min list members (this_jobs_avail - num_employed) )
                                                                                                                                              set members ( members + num_avail )  ]]   ;; move unemployed to employed pool
                                                                                                       set this_num_jobs (sum [members] of miners with [ home-settlement = current-place ])
                                                                                                       set new_positions ( this_jobs_avail - this_num_jobs  )
                                                                                                       matrix:set job-adds 5 0 new_positions
                                                                                                       
                                                                                                       ; Deal with plantation workers
                                                                                                       set this_num_jobs (sum [members] of plantworkers with [ home-settlement = current-place ]) ; number of people with the skill
                                                                                                       set skilled_workers (skilled_workers + this_num_jobs)
                                                                                                       set this_jobs_avail (count patches with [ (forest-state = 4) and (my-settlement = current-place) ])   ; number of active businesses basd on demand
                                                                                                       set job_diff ( this_jobs_avail - this_num_jobs  )                                ; number of people vs jobs
                                                                                                       set new_jobs ( new_jobs + job_diff )                                                ; total number of jobs  (to drive migration)
                                                                                                       set num_employed (sum [members] of plantworkers with [(home-settlement = current-place) and (income > 0.0)])  ; find number already employed - so can see if jobs available for unemployed
                                                                                                       ifelse (num_employed > this_jobs_avail)
                                                                                                       [ ask plantworkers-here with [income = 0.0] [ set members ( members + ( num_employed - this_jobs_avail ))  ]]   ;; move employed to unemployed pool
                                                                                                       [ ask plantworkers-here with [income > 0.0] [ let num_avail (min list members (this_jobs_avail - num_employed) )
                                                                                                                                                    set members ( members + num_avail )  ]]   ;; move unemployed to employed pool
                                                                                                       set this_num_jobs (sum [members] of plantworkers with [ home-settlement = current-place ])
                                                                                                       set new_positions ( this_jobs_avail - this_num_jobs  )
                                                                                                       matrix:set job-adds 6 0 new_positions
                                                                                                       
                                                                                                       ; Deal with service industries, shop keepers and other industries
                                                                                                       set this_num_jobs (sum [members] of keepers with [ home-settlement = current-place ]) ; number of people with the skill
                                                                                                       set skilled_workers (skilled_workers + this_num_jobs)
                                                                                                       set this_jobs_avail (sum [num-other] of patches with [ my-settlement = current-place ])   ; number of active businesses basd on demand
                                                                                                       set job_diff ( this_jobs_avail - this_num_jobs  )                                ; number of people vs jobs
                                                                                                       set new_jobs ( new_jobs + job_diff )                                                ; total number of jobs  (to drive migration)
                                                                                                       set num_employed (sum [members] of keepers with [(home-settlement = current-place) and (income > 0.0)])  ; find number already employed - so can see if jobs available for unemployed
                                                                                                       ifelse (num_employed > this_jobs_avail)
                                                                                                       [ ask keepers-here with [income = 0.0] [ set members ( members + ( num_employed - this_jobs_avail ))  ]]   ;; move employed to unemployed pool
                                                                                                       [ ask keepers-here with [income > 0.0] [ let num_avail (min list members (this_jobs_avail - num_employed) )
                                                                                                                                               set members ( members + num_avail )  ]]   ;; move unemployed to employed pool
                                                                                                       set this_num_jobs (sum [members] of keepers with [ home-settlement = current-place ])
                                                                                                       set new_positions ( this_jobs_avail - this_num_jobs  )
                                                                                                       matrix:set job-adds 7 0 new_positions
                                                                                                       
                                                                                                       ; Find other community members
                                                                                                       let pop_diff (population - skilled_workers)
                                                                                                       ask community with [ home-settlement = current-place ][ set members pop_diff ]
                                                                                                       set jobs_avail new_jobs
                                                                                                       set tot_unemployment (tot_unemployment + (sum [members] of turtles with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)]))
                                                                                                       
                                                                                                       ]
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Demographic routines
                                                                                      ;; Base migration on available jobs (if < 0 then they leave)
                                                                                      to do-demography
                                                                                      
                                                                                      ;print "Do demography"
                                                                                      
                                                                                      let migration-rate 1.0
                                                                                      let tot_indig sum [indigenous_population] of settlements
                                                                                      let old_urban_pop (prop_urban * tot_indig)
                                                                                      
                                                                                      ;; Starting sanity check
                                                                                      ask turtles with [(income = 0.0) and (ishuman? = true)][ if (members < 0.0) [ set members 0.0 ]]
                                                                                      ask turtles with [(income > 0.0) and (ishuman? = true)][ if (members < 0.0) [ set members 0.0 ]]
                                                                                      
                                                                                      ;; Human population
                                                                                      ask settlements [
                                                                                                       set jobs_avail_to_fill jobs_avail
                                                                                                       set current-place self
                                                                                                       
                                                                                                       ;type "Starting indig-pop " type indigenous_population type " worker-pop " print worker_population
                                                                                                       
                                                                                                       ; Indigenous population
                                                                                                       ifelse (exp-pop? = true)
                                                                                                       [ set death-rate ( 0.5 * indig-max-death-rate * ( 1.0 + exp (-1.0 * indig-min-death-rate * (indigenous-gdp-per-cap - indigenous-gdp-per-cap-orig)))) ]
                                                                                                       [ set death-rate ( -((indig-max-death-rate - indig-min-death-rate)/ 1) * indigenous-gdp-per-cap + indig-max-death-rate  )
                                                                                                        set death-rate  ( precision death-rate 3 )
                                                                                                        if (death-rate <= indig-min-death-rate) [set death-rate indig-min-death-rate]
                                                                                                        if (death-rate >= indig-max-death-rate) [set death-rate indig-max-death-rate]
                                                                                                        ]
                                                                                                       set tot_indig-death-rate (indig-death-rate + death-rate)
                                                                                                       ifelse (exp-pop? = true)
                                                                                                       [ set migration-rate ( min-mig-rate + ((1.0 - max-mig-rate * exp(indigenous-gdp-per-cap - indigenous-gdp-per-cap-orig)) / (1.0 - max-mig-rate)) - 1.0 ) ]
                                                                                                       [ set migration-rate (-((max-mig-rate - min-mig-rate) / 1) * indigenous-gdp-per-cap + max-mig-rate )
                                                                                                        if (migration-rate > max-mig-rate) [set migration-rate max-mig-rate]
                                                                                                        if (migration-rate < 0.0) [set migration-rate 0.0]  ;; no minium migration rate (beyond a zero bound) for the indigenous population
                                                                                                        set migration-rate  ( precision migration-rate 3 )
                                                                                                        ]
                                                                                                       let indig-out-migration ( migration-rate * indigenous_population )              ;; migration out of model domain
                                                                                                       let pop-change ((indig-birthrate - indig-death-rate - migration-rate) * indigenous_population )
                                                                                                       set indigenous_population int( indigenous_population + pop-change )
                                                                                                       ask patch-here [ set native_population ([indigenous_population] of current-place)]
                                                                                                       
                                                                                                       ; Worker population
                                                                                                       ifelse (exp-pop? = true)
                                                                                                       [ set death-rate ( 0.5 * max-worker-death-rate * ( 1.0 + exp (-1.0 * min-worker-death-rate * (worker-gdp-per-cap - worker-gdp-per-cap-orig)))) ]
                                                                                                       [ set death-rate ( -((max-worker-death-rate - min-worker-death-rate)/ 1) * worker-gdp-per-cap + max-worker-death-rate  )
                                                                                                        set death-rate  ( precision death-rate 3 )
                                                                                                        if (death-rate <= min-worker-death-rate) [set death-rate min-worker-death-rate]
                                                                                                        if (death-rate >= max-worker-death-rate) [set death-rate max-worker-death-rate]
                                                                                                        ]
                                                                                                       ifelse (exp-pop? = true)
                                                                                                       [ set migration-rate ( min-mig-rate + ((1.0 - max-mig-rate * exp(worker-gdp-per-cap - worker-gdp-per-cap-orig)) / (1.0 - max-mig-rate)) - 1.0 ) ]
                                                                                                       [ set migration-rate (-((max-mig-rate - min-mig-rate) / 1) * worker-gdp-per-cap + max-mig-rate )
                                                                                                        if (migration-rate < min-mig-rate) [set migration-rate min-mig-rate]
                                                                                                        if (migration-rate > max-mig-rate) [set migration-rate max-mig-rate]
                                                                                                        set migration-rate  ( precision migration-rate 3 )
                                                                                                        ]
                                                                                                       if (( jobs_avail <= 0 ) or (worker-gdp-per-cap < food-costs)) [set migration-rate (migration-rate * starve_scalar)]
                                                                                                       let worker-out-migration ( migration-rate * worker_population )             ;; migration out of model domain
                                                                                                       set in-migration ( worker-migration * econ-multiplier )              ;; migration from out of model domain
                                                                                                       set pop-change ((worker-birthrate - death-rate - migration-rate) * worker_population + in-migration)
                                                                                                       set worker_population int( worker_population + pop-change )
                                                                                                       set population ( indigenous_population + worker_population )
                                                                                                       set prop_indig 1.0
                                                                                                       if(population > 0) [ set prop_indig (indigenous_population / population)]
                                                                                                       
                                                                                                       ;; Lose long term unemployed
                                                                                                       set tot_unemployment (sum ([members] of turtles with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)]))
                                                                                                       let rel_unemployed 0.0
                                                                                                       if (population > 0) [ set rel_unemployed (tot_unemployment / population) ]
                                                                                                       let unemployed_migration 0.0
                                                                                                       
                                                                                                       if (rel_unemployed > max_unemployment) ; Allow for differential exit rates for indigenous and worker populations
                                                                                                       [ let indig-unemployed_migration ( prop_indig * tot_unemployment * max_indig_unemployed_mig_rate)
                                                                                                        let worker-unemployed_migration ( (1.0 - prop_indig) * tot_unemployment * max_unemployed_mig_rate)
                                                                                                        set indigenous_population (indigenous_population - indig-unemployed_migration)
                                                                                                        set worker_population (worker_population - worker-unemployed_migration )
                                                                                                        set rel_unemployed ((indig-unemployed_migration + worker-unemployed_migration) / tot_unemployment)
                                                                                                        ask turtles with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)] [ set members (members * (1 - rel_unemployed)) ]
                                                                                                        set tot_unemployment (sum ([members] of turtles with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)])) ]
                                                                                                       set tot_unemployment_to_fill tot_unemployment
                                                                                                       set population ( indigenous_population + worker_population )
                                                                                                       let local_pop population
                                                                                                       ask patch-here [ set human-population local_pop ]
                                                                                                       set out-migration (indig-out-migration + worker-out-migration + unemployed_migration)
                                                                                                       
                                                                                                       ; See who leaves
                                                                                                       set people_leaving (out-migration - unemployed_migration)   ; as already sorted unemployed_migration above - TODO IN FUTURE make the unemployed_migration more stochastic
                                                                                                       if (people_leaving > 0) [ see-who-leaves ]
                                                                                                       
                                                                                                       ; Deal with migrant workers and families
                                                                                                       ;print "Allocate jobs for the settlement"
                                                                                                       set new_in_town in-migration
                                                                                                       if (new_in_town < 0) [ set new_in_town 0 ]
                                                                                                       while [new_in_town > 0][ allocate_jobs ]
                                                                                                       ;if (new_in_town > 0) [ allocate_jobs ]
                                                                                                       
                                                                                                       ; Get ready for urban sprawl
                                                                                                       if(population > max-pop-density)
                                                                                                       [ let old-pop population
                                                                                                        let estab-pop (old-pop - max-pop-density)
                                                                                                        let scale_members (estab-pop / old-pop)
                                                                                                        let estab_prop_indig 1.0
                                                                                                        if ((indigenous_population + worker_population) > 0) [ set estab_prop_indig ( indigenous_population / (indigenous_population + worker_population))]
                                                                                                        
                                                                                                        ; Update other settlement to update its stats
                                                                                                        set population (population - estab-pop)
                                                                                                        set indigenous_population (indigenous_population * scale_members)
                                                                                                        set worker_population (worker_population * scale_members)
                                                                                                        set population (indigenous_population + worker_population)
                                                                                                        
                                                                                                        ; Get population to transfer
                                                                                                        let move_tpop1 (scale_members * (sum([members] of tourops with [(home-settlement = current-place) and (ishuman? = true) and (income > 0.0)])))
                                                                                                        let move_tpop2 (scale_members * (sum([members] of tourops with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)])))
                                                                                                        let move_fpop1 (scale_members * (sum([members] of fishers with [(home-settlement = current-place) and (ishuman? = true) and (income > 0.0)])))
                                                                                                        let move_fpop2 (scale_members * (sum([members] of fishers with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)])))
                                                                                                        let move_frpop1 (scale_members * (sum([members] of farmers with [(home-settlement = current-place) and (ishuman? = true) and (income > 0.0)])))
                                                                                                        let move_frpop2 (scale_members * (sum([members] of farmers with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)])))
                                                                                                        let move_ffpop1 (scale_members * (sum([members] of fishfarmers with [(home-settlement = current-place) and (ishuman? = true) and (income > 0.0)])))
                                                                                                        let move_ffpop2 (scale_members * (sum([members] of fishfarmers with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)])))
                                                                                                        let move_lpop1 (scale_members * (sum([members] of loggers with [(home-settlement = current-place) and (ishuman? = true) and (income > 0.0)])))
                                                                                                        let move_lpop2 (scale_members * (sum([members] of loggers with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)])))
                                                                                                        let move_mpop1 (scale_members * (sum([members] of miners with [(home-settlement = current-place) and (ishuman? = true) and (income > 0.0)])))
                                                                                                        let move_mpop2 (scale_members * (sum([members] of miners with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)])))
                                                                                                        let move_ppop1 (scale_members * (sum([members] of plantworkers with [(home-settlement = current-place) and (ishuman? = true) and (income > 0.0)])))
                                                                                                        let move_ppop2 (scale_members * (sum([members] of plantworkers with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)])))
                                                                                                        let move_kpop1 (scale_members * (sum([members] of keepers with [(home-settlement = current-place) and (ishuman? = true) and (income > 0.0)])))
                                                                                                        let move_kpop2 (scale_members * (sum([members] of keepers with [(home-settlement = current-place) and (ishuman? = true) and (income = 0.0)])))
                                                                                                        let move_cpop (scale_members * (sum([members] of community with [(home-settlement = current-place) and (ishuman? = true)])))
                                                                                                        ask turtles with [(home-settlement = current-place) and (ishuman? = true)] [set members (members * (1.0 - scale_members))]
                                                                                                        
                                                                                                        ; Update the new patch
                                                                                                        ask patch-here [
                                                                                                                        let nearby one-of neighbors with [is-urban? = false ]
                                                                                                                        if (nearby != nobody) [
                                                                                                                                               ask nearby [
                                                                                                                                                           set new_city? true
                                                                                                                                                           set new_pop estab-pop
                                                                                                                                                           set new_prop_indig estab_prop_indig
                                                                                                                                                           
                                                                                                                                                           matrix:set transfer_pop 0 0 move_tpop1
                                                                                                                                                           matrix:set transfer_pop 0 1 move_tpop2
                                                                                                                                                           matrix:set transfer_pop 1 0 move_fpop1
                                                                                                                                                           matrix:set transfer_pop 1 1 move_fpop2
                                                                                                                                                           matrix:set transfer_pop 2 0 move_frpop1
                                                                                                                                                           matrix:set transfer_pop 2 1 move_frpop2
                                                                                                                                                           matrix:set transfer_pop 3 0 move_ffpop1
                                                                                                                                                           matrix:set transfer_pop 3 1 move_ffpop2
                                                                                                                                                           matrix:set transfer_pop 4 0 move_lpop1
                                                                                                                                                           matrix:set transfer_pop 4 1 move_lpop2
                                                                                                                                                           matrix:set transfer_pop 5 0 move_mpop1
                                                                                                                                                           matrix:set transfer_pop 5 1 move_mpop2
                                                                                                                                                           matrix:set transfer_pop 6 0 move_ppop1
                                                                                                                                                           matrix:set transfer_pop 6 1 move_ppop2
                                                                                                                                                           matrix:set transfer_pop 7 0 move_kpop1
                                                                                                                                                           matrix:set transfer_pop 7 1 move_kpop2
                                                                                                                                                           matrix:set transfer_pop 8 0 move_cpop
                                                                                                                                                           ]]]
                                                                                                        ]
                                                                                                       
                                                                                                       ]
                                                                                      set tot-indigenous-population (sum [indigenous_population] of settlements)
                                                                                      set tot-worker-population (sum [worker_population] of settlements)
                                                                                      set tot_indig-death-rate (tot_indig-death-rate / (count settlements))
                                                                                      let prop_urban_step ( tot_prop_urban_inc / Run_Length)
                                                                                      set prop_urban (prop_urban + prop_urban_step)
                                                                                      set tot_indig sum [indigenous_population] of settlements
                                                                                      set other-population (( 1.0 - prop_urban ) * tot_indig)
                                                                                      let new_urban_pop (prop_urban * tot_indig)
                                                                                      let new_rural_migrants (new_urban_pop - old_urban_pop)
                                                                                      if (new_rural_migrants < 0.0) [ set new_rural_migrants 0.0 ]
                                                                                      
                                                                                      ;; Migration into/out of domain plus between settlements (especially rural/small -> large) dictated by changing proportion of population being rural
                                                                                      ; Now rural -> urban migration
                                                                                      ;print "Doing rural migration"
                                                                                      set new_rural_migrants ceiling new_rural_migrants
                                                                                      if (new_rural_migrants > 0) [ ask settlements [  
                                                                                                                                     set current-place self
                                                                                                                                     set new_in_town random new_rural_migrants
                                                                                                                                     set prop_indig 1.0
                                                                                                                                     if(population > 0) [ set prop_indig (indigenous_population / population)]  ;; Add new immigrants tot population tally
                                                                                                                                     set indigenous_population (indigenous_population + prop_indig * new_in_town)
                                                                                                                                     set worker_population (worker_population + (1.0 - prop_indig) * new_in_town)
                                                                                                                                     set population (population + new_in_town)
                                                                                                                                     set settled_in_town 0.0
                                                                                                                                     set new_rural_migrants (new_rural_migrants - new_in_town)      
                                                                                                                                     set new_in_town ceiling new_in_town
                                                                                                                                     while [new_in_town > 0] [ allocate_jobs ]
                                                                                                                                     ]]
                                                                                      
                                                                                      ;; Educate general populace into skilled workers
                                                                                      ;print "Educating the population"
                                                                                      ask settlements [
                                                                                                       set current-place self
                                                                                                       let general_community (sum [members] of community with [ home-settlement = current-place ])
                                                                                                       let finished_training random-float prop_maturing
                                                                                                       set new_in_town (finished_training * general_community)
                                                                                                       set new_in_town ceiling new_in_town
                                                                                                       ask community with [ home-settlement = current-place ] [ set members (members - new_in_town) ]
                                                                                                       while [new_in_town > 0][ allocate_jobs ]
                                                                                                       ;if (new_in_town > 0) [ allocate_jobs ]
                                                                                                       ]
                                                                                      
                                                                                      ;; Ending sanity check
                                                                                      ask turtles with [(income = 0.0) and (ishuman? = true)][ if (members < 0.0) [ set members 0.0 ]]
                                                                                      ask turtles with [(income > 0.0) and (ishuman? = true)][ if (members < 0.0) [ set members 0.0 ]]
                                                                                      sort-over-pop
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Allocate job seekers to the different sectors
                                                                                      ;; Assumes job-adds: 0 = tourism, 1 = fisheries, 2 = farmers, 3 = fishfarmers, 4 = forestry, 5 = mining, 6 = plantation workers, 7 = other industries  
                                                                                      to allocate_jobs  
                                                                                      
                                                                                      ;print "Allocating jobs"
                                                                                      
                                                                                      ;type "Allocating jobs for " type self type " new_in_town " type new_in_town type " jobs_avail_to_fill " print jobs_avail_to_fill
                                                                                      
                                                                                      let prop_family random-float (1.0 - 1.0 / avg_family_size)
                                                                                      let extended_family (new_in_town * prop_family)
                                                                                      let job_seekers (new_in_town - extended_family)
                                                                                      if ( job_seekers < 0 ) [ set job_seekers 0.0 ]
                                                                                      ask community with [ home-settlement = current-place ][ set members (members + extended_family) ]  
                                                                                      let type_check random-float 1.0
                                                                                      ifelse (type_check < 0.5) 
                                                                                      [ ask current-place [ set indigenous_population (indigenous_population + extended_family) ]]  ;; Add new community members to total tally (worker added in calling loop)
                                                                                      [ ask current-place [ set worker_population (worker_population + extended_family) ] ]
                                                                                      ask current-place [ set population (population + extended_family) ]
                                                                                      
                                                                                      ; Allocate to a new job - if none available just all add to community member pool
                                                                                      ifelse ( jobs_avail_to_fill <= 0.0 ) 
                                                                                      [ ask community with [ home-settlement = current-place ]
                                                                                       [ set members (members + job_seekers) ] 
                                                                                       set new_in_town 0.0
                                                                                       ]
                                                                                      [ ; get job sector - just fill as many jobs as can in one step to speed things up - TO DO IN FUTURE make it a job at a time (speed implications?)
                                                                                       ; hopefully current sort steps aren't slower than repeated calls
                                                                                       ;; Create list of jobs
                                                                                       let add_0 matrix:get job-adds 0 0
                                                                                       let add_1 matrix:get job-adds 1 0
                                                                                       let add_2 matrix:get job-adds 2 0
                                                                                       let add_3 matrix:get job-adds 3 0
                                                                                       let add_4 matrix:get job-adds 4 0
                                                                                       let add_5 matrix:get job-adds 5 0
                                                                                       let add_6 matrix:get job-adds 6 0
                                                                                       let add_7 matrix:get job-adds 7 0 
                                                                                       let current_adds (list add_0 add_1 add_2 add_3 add_4 add_5 add_6 add_7)
                                                                                       
                                                                                       ;; Find non-zero sectors
                                                                                       let counter 0
                                                                                       while [ counter < 8 ][      
                                                                                                             let add_check item counter current_adds
                                                                                                             ifelse (add_check > 0) 
                                                                                                             [ set current_adds replace-item counter current_adds counter ]  ;; Put in index if non-zero jobs available
                                                                                                             [ set current_adds replace-item counter current_adds -1 ]       ;; Otherwise put in dummy index
                                                                                                             set counter (counter + 1)
                                                                                                             ]
                                                                                       ;; Sort based on index (just to filter out dummy ones to bottom of the list)
                                                                                       let sorted_adds sort-by > current_adds
                                                                                       let max_add_id 0
                                                                                       set counter 0
                                                                                       while [ counter < 8 ][
                                                                                                             ifelse ( item counter sorted_adds > -1 ) 
                                                                                                             [set max_add_id counter ]
                                                                                                             [set counter 8] ; break loop as no more non-dummy cases
                                                                                                             set counter (counter + 1)
                                                                                                             ]
                                                                                       
                                                                                       let new_id random max_add_id  ; get ID to check
                                                                                       let new_job_sector item new_id sorted_adds  ; get matching sector ID
                                                                                       
                                                                                       ifelse (new_job_sector > -1) [
                                                                                                                     let positions_avail matrix:get job-adds new_job_sector 0 ; get actual jobs available
                                                                                                                     let jobs_assigned 0
                                                                                                                     
                                                                                                                     ;type " Looking at seekers " type job_seekers type " positions_avail " type positions_avail type " in sector " print new_job_sector
                                                                                                                     
                                                                                                                     ifelse ( positions_avail < job_seekers )
                                                                                                                     [ matrix:set job-adds new_job_sector 0 0.0
                                                                                                                      set jobs_assigned positions_avail ]
                                                                                                                     [ matrix:set job-adds new_job_sector 0 ( positions_avail - job_seekers )
                                                                                                                      set jobs_assigned job_seekers ]            
                                                                                                                     if (new_job_sector = 0) [ ask tourops with [ (home-settlement = current-place) and (income > 0.0) ][set members (members + jobs_assigned)] ]
                                                                                                                     if (new_job_sector = 1) [ ask fishers with [ (home-settlement = current-place) and (income > 0.0) ][set members (members + jobs_assigned)] ]
                                                                                                                     if (new_job_sector = 2) [ ask farmers with [ (home-settlement = current-place) and (income > 0.0) ][set members (members + jobs_assigned)] ]
                                                                                                                     if (new_job_sector = 3) [ ask fishfarmers with [ (home-settlement = current-place) and (income > 0.0) ][set members (members + jobs_assigned)] ]
                                                                                                                     if (new_job_sector = 4) [ ask loggers with [ (home-settlement = current-place) and (income > 0.0) ][set members (members + jobs_assigned)] ]
                                                                                                                     if (new_job_sector = 5) [ ask miners with [ (home-settlement = current-place) and (income > 0.0) ][set members (members + jobs_assigned)] ]
                                                                                                                     if (new_job_sector = 6) [ ask plantworkers with [ (home-settlement = current-place) and (income > 0.0) ][set members (members + jobs_assigned)] ]
                                                                                                                     if (new_job_sector = 7) [ ask keepers with [ (home-settlement = current-place) and (income > 0.0) ][set members (members + jobs_assigned)] ]
                                                                                                                     set jobs_avail_to_fill (jobs_avail_to_fill - jobs_assigned)
                                                                                                                     set new_in_town (new_in_town - jobs_assigned - extended_family)
                                                                                                                     ]
                                                                                       [ set new_in_town 0.0 ]
                                                                                       ]        
                                                                                      if (new_in_town < 1.0) [ set new_in_town 0.0]  ; otherwise get caught in small deciimal places
                                                                                      
                                                                                      ;type " new_in_town ended " print new_in_town
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; See who are the employed that leave
                                                                                      to see-who-leaves
                                                                                      
                                                                                      ;print "Dealing with migrants"
                                                                                      
                                                                                      let num_iterations 0
                                                                                      while [people_leaving > 0][
                                                                                                                 let prop_family random-float (1.0 - 1.0 / (avg_family_size * prop_family_travelling))
                                                                                                                 if ( prop_family < 0.0) [ set prop_family 0.0 ]
                                                                                                                 let extended_family (people_leaving * prop_family)
                                                                                                                 let job_leavers (people_leaving - extended_family)
                                                                                                                 if ( job_leavers < 0.0) [ set job_leavers 0.0 ]
                                                                                                                 ask community with [ home-settlement = current-place ][
                                                                                                                                                                        let family_leaving min list members extended_family
                                                                                                                                                                        set members (members - family_leaving) 
                                                                                                                                                                        ]
                                                                                                                 
                                                                                                                 ;; Find who leaves
                                                                                                                 ; get job sector - if no unemployed leave a job (for a better offer presumably)
                                                                                                                 ; just fill as many jobs as can in one step to speed things up - TO DO IN FUTURE make it a job at a time (speed implications?)
                                                                                                                 let new_job_sector random 6
                                                                                                                 let jobs_assigned 0
                                                                                                                 ifelse ( tot_unemployment_to_fill <= 0 )
                                                                                                                 [ ; Leave from employed pool
                                                                                                                  if (new_job_sector = 0) [ 
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of tourops with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                           ask tourops with [ (home-settlement = current-place) and (income > 0.0) ][ set members (members - jobs_assigned)] 
                                                                                                                                           ]
                                                                                                                  if (new_job_sector = 1) [
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of fishers with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                           ask fishers with [ (home-settlement = current-place) and (income > 0.0) ][set members (members - jobs_assigned)] 
                                                                                                                                           ]
                                                                                                                  if (new_job_sector = 2) [ 
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of farmers with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                           ask farmers with [ (home-settlement = current-place) and (income > 0.0) ][set jobs_assigned min list members job_leavers set members (members - jobs_assigned)] 
                                                                                                                                           ]
                                                                                                                  if (new_job_sector = 3) [ 
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of fishfarmers with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                           ask fishfarmers with [ (home-settlement = current-place) and (income > 0.0) ][set jobs_assigned min list members job_leavers set members (members - jobs_assigned)] 
                                                                                                                                           ]
                                                                                                                  if (new_job_sector = 4) [ 
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of loggers with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                           ask loggers with [ (home-settlement = current-place) and (income > 0.0) ][set jobs_assigned min list members job_leavers set members (members - jobs_assigned)] 
                                                                                                                                           ]
                                                                                                                  if (new_job_sector = 5) [ 
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of miners with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                           ask miners with [ (home-settlement = current-place) and (income > 0.0) ][set jobs_assigned min list members job_leavers set members (members - jobs_assigned)] 
                                                                                                                                           ]
                                                                                                                  if (new_job_sector = 6) [ 
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of plantworkers with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                           ask plantworkers with [ (home-settlement = current-place) and (income > 0.0) ][set jobs_assigned min list members job_leavers set members (members - jobs_assigned)]    
                                                                                                                                           ]
                                                                                                                  ] 
                                                                                                                 [ ; Leave from unemployed pool
                                                                                                                  if (new_job_sector = 0) [ 
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of tourops with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                           ask tourops with [ (home-settlement = current-place) and (income = 0.0) ][ set members (members - jobs_assigned)] 
                                                                                                                                           ]
                                                                                                                  if (new_job_sector = 1) [
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of fishers with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                           ask fishers with [ (home-settlement = current-place) and (income = 0.0) ][set members (members - jobs_assigned)] 
                                                                                                                                           ]
                                                                                                                  if (new_job_sector = 2) [ 
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of farmers with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                           ask farmers with [ (home-settlement = current-place) and (income = 0.0) ][set jobs_assigned min list members job_leavers set members (members - jobs_assigned)] 
                                                                                                                                           ]
                                                                                                                  if (new_job_sector = 3) [ 
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of fishfarmers with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                           ask fishfarmers with [ (home-settlement = current-place) and (income = 0.0) ][set jobs_assigned min list members job_leavers set members (members - jobs_assigned)] 
                                                                                                                                           ]
                                                                                                                  if (new_job_sector = 4) [ 
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of loggers with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                           ask loggers with [ (home-settlement = current-place) and (income = 0.0) ][set jobs_assigned min list members job_leavers set members (members - jobs_assigned)] 
                                                                                                                                           ]
                                                                                                                  if (new_job_sector = 5) [ 
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of miners with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                           ask miners with [ (home-settlement = current-place) and (income = 0.0) ][set jobs_assigned min list members job_leavers set members (members - jobs_assigned)] 
                                                                                                                                           ]
                                                                                                                  if (new_job_sector = 6) [ 
                                                                                                                                           set jobs_assigned min list job_leavers (sum [members] of plantworkers with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                           ask plantworkers with [ (home-settlement = current-place) and (income = 0.0) ][set jobs_assigned min list members job_leavers set members (members - jobs_assigned)]    
                                                                                                                                           ]
                                                                                                                  set tot_unemployment_to_fill (tot_unemployment_to_fill - jobs_assigned)
                                                                                                                  ]
                                                                                                                 set people_leaving (people_leaving  - jobs_assigned)
                                                                                                                 
                                                                                                                 if (num_iterations > max-iterations ) [  ;; can't wait around forever so allocate proportionally
                                                                                                                                                        let tot-pop-to-alloc 0.0
                                                                                                                                                        let this_alloc 0.0
                                                                                                                                                        let drifters 0.0
                                                                                                                                                        ifelse (tot_unemployment_to_fill < people_leaving )
                                                                                                                                                        [ set drifters ( people_leaving - tot_unemployment_to_fill)
                                                                                                                                                         ; all unemployed leave
                                                                                                                                                         ask tourops with [ (home-settlement = current-place) and (income = 0.0) ][set members 0.0 ]
                                                                                                                                                         ask fishers with [ (home-settlement = current-place) and (income = 0.0) ][set members 0.0 ]
                                                                                                                                                         ask farmers with [ (home-settlement = current-place) and (income = 0.0) ][set members 0.0 ]
                                                                                                                                                         ask fishfarmers with [ (home-settlement = current-place) and (income = 0.0) ][set members 0.0 ]
                                                                                                                                                         ask loggers with [ (home-settlement = current-place) and (income = 0.0) ][set members 0.0 ]
                                                                                                                                                         ask miners with [ (home-settlement = current-place) and (income = 0.0) ][set members 0.0 ]
                                                                                                                                                         ask plantworkers with [ (home-settlement = current-place) and (income = 0.0) ][set members 0.0 ]
                                                                                                                                                         
                                                                                                                                                         ; rest from employed
                                                                                                                                                         set tot-pop-to-alloc (sum [members] of tourops with [ (home-settlement = current-place) and (income > 0.0) ])          
                                                                                                                                                         set tot-pop-to-alloc (tot-pop-to-alloc + sum [members] of fishers with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                                         set tot-pop-to-alloc (tot-pop-to-alloc + sum [members] of farmers with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                                         set tot-pop-to-alloc (tot-pop-to-alloc + sum [members] of fishfarmers with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                                         set tot-pop-to-alloc (tot-pop-to-alloc + sum [members] of loggers with [ (home-settlement = current-place) and (income > 0.0) ]) 
                                                                                                                                                         set tot-pop-to-alloc (tot-pop-to-alloc + sum [members] of miners with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                                         set tot-pop-to-alloc (tot-pop-to-alloc + sum [members] of plantworkers with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                                         
                                                                                                                                                         if (tot-pop-to-alloc > 0.0) [
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of tourops with [ (home-settlement = current-place) and (income > 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask tourops with [ (home-settlement = current-place) and (income > 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of fishers with [ (home-settlement = current-place) and (income > 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask fishers with [ (home-settlement = current-place) and (income > 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of farmers with [ (home-settlement = current-place) and (income > 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask farmers with [ (home-settlement = current-place) and (income > 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of fishfarmers with [ (home-settlement = current-place) and (income > 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask fishfarmers with [ (home-settlement = current-place) and (income > 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of loggers with [ (home-settlement = current-place) and (income > 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask loggers with [ (home-settlement = current-place) and (income > 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of miners with [ (home-settlement = current-place) and (income > 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask miners with [ (home-settlement = current-place) and (income > 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of plantworkers with [ (home-settlement = current-place) and (income > 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask plantworkers with [ (home-settlement = current-place) and (income > 0.0) ][ set members (members - this_alloc)]      
                                                                                                                                                                                      ]                            
                                                                                                                                                         ]
                                                                                                                                                        [ set drifters tot_unemployment_to_fill
                                                                                                                                                         ; all from un-employed
                                                                                                                                                         set tot-pop-to-alloc (sum [members] of tourops with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                                         set tot-pop-to-alloc (tot-pop-to-alloc + sum [members] of fishers with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                                         set tot-pop-to-alloc (tot-pop-to-alloc + sum [members] of farmers with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                                         set tot-pop-to-alloc (tot-pop-to-alloc + sum [members] of fishfarmers with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                                         set tot-pop-to-alloc (tot-pop-to-alloc + sum [members] of loggers with [ (home-settlement = current-place) and (income = 0.0) ]) 
                                                                                                                                                         set tot-pop-to-alloc (tot-pop-to-alloc + sum [members] of miners with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                                         set tot-pop-to-alloc (tot-pop-to-alloc + sum [members] of plantworkers with [ (home-settlement = current-place) and (income = 0.0) ])
                                                                                                                                                         
                                                                                                                                                         if (tot-pop-to-alloc > 0.0) [
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of tourops with [ (home-settlement = current-place) and (income = 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask tourops with [ (home-settlement = current-place) and (income = 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of fishers with [ (home-settlement = current-place) and (income = 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask fishers with [ (home-settlement = current-place) and (income = 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of farmers with [ (home-settlement = current-place) and (income = 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask farmers with [ (home-settlement = current-place) and (income = 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of fishfarmers with [ (home-settlement = current-place) and (income = 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask fishfarmers with [ (home-settlement = current-place) and (income = 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of loggers with [ (home-settlement = current-place) and (income = 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask loggers with [ (home-settlement = current-place) and (income = 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of miners with [ (home-settlement = current-place) and (income = 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask miners with [ (home-settlement = current-place) and (income = 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      set this_alloc (drifters * ((sum [members] of plantworkers with [ (home-settlement = current-place) and (income = 0.0) ]) / tot-pop-to-alloc))
                                                                                                                                                                                      ask plantworkers with [ (home-settlement = current-place) and (income = 0.0) ][ set members (members - this_alloc)]
                                                                                                                                                                                      ]          
                                                                                                                                                         ]
                                                                                                                                                        set people_leaving 0.0
                                                                                                                                                        ] 
                                                                                                                 set num_iterations (num_iterations + 1)
                                                                                                                 if (people_leaving < 1.0) [ set people_leaving 0.0] ; otherwise get caught in small deciimal places
                                                                                                                 ]
                                                                                      
                                                                                      end
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Sort out if population in turtles in cellular automata get out of whack
                                                                                      to sort-over-pop
                                                                                      
                                                                                      ask settlements [
                                                                                                       set current-place self
                                                                                                       let local_listed_pop (sum ([members] of turtles with [ (home-settlement = current-place) and (ishuman? = true) ]))
                                                                                                       let diff 0.0
                                                                                                       let pop_scalar 0.0
                                                                                                       if (local_listed_pop > population) [ set diff (local_listed_pop - population) ]
                                                                                                       ; Try unemployed first
                                                                                                       if (diff > 0) [
                                                                                                                      let unemployed_pop (sum ([members] of turtles with [ (home-settlement = current-place) and (ishuman? = true) and (income = 0.0) ]))
                                                                                                                      let employed_pop (sum ([members] of turtles with [ (home-settlement = current-place) and (ishuman? = true) and (income > 0.0) ]))
                                                                                                                      if (unemployed_pop > 0) 
                                                                                                                      [ ifelse (diff <= unemployed_pop) 
                                                                                                                       [ set pop_scalar (1.0 - (diff / unemployed_pop)) 
                                                                                                                        ask turtles with [ (home-settlement = current-place) and (ishuman? = true) and (income = 0.0) ] [ set members (members * pop_scalar) ] ]
                                                                                                                       [ ask turtles with [ (home-settlement = current-place) and (ishuman? = true) and (income = 0.0) ] [ set members 0.0 ]
                                                                                                                        set diff (diff - unemployed_pop) ] 
                                                                                                                       ]
                                                                                                                      ]
                                                                                                       ; Now adjust the population to reflect the employed populace 
                                                                                                       set pop_scalar (1.0 + (diff / population)) 
                                                                                                       set indigenous_population (indigenous_population * pop_scalar)
                                                                                                       set worker_population (worker_population * pop_scalar)
                                                                                                       set population (worker_population + indigenous_population)
                                                                                                       ]  
                                                                                      
                                                                                      end
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;; LAND USE MAPPING - MACRO ECONOMY BASED
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                      
                                                                                      ;;------------------------------------------------------------------------------------
                                                                                      ;; Do ranking and transition to new state
                                                                                      ;; then in following routines actually do the economic, manufacturing etc associated with that land use
                                                                                      ;; this assumes prob_transition (stochastic_scalar * road_accessibility * suitability * zoning * neighbour_influence)
                                                                                      ;; which is calculated in set-suitabilities
                                                                                      ;; With the types:
                                                                                      ;;   2: mangrove (only coastal)
                                                                                      ;;   3: forest (natural, state1 = grassland)
                                                                                      ;;   4: plantation (forest)
                                                                                      ;;   5: crop
                                                                                      ;;   6: aquaculture (assumed to only occur in marine or coastal locations)
                                                                                      ;;   7: urban
                                                                                      ;;   8: tourism
                                                                                      ;;   9: mining
                                                                                      ;;   10: other
                                                                                      ;;
                                                                                      ;; Order of checking in code indicates imperative - TO DO IN FUTURE make dynamic based on realtive value or something
                                                                                      ;;  with order checked: 
                                                                                      ;;  (1) aquaculture (as doesn't compete with other "land uses" really), also set num-fisheries
                                                                                                           ;;  (2) urban
                                                                                                           ;;  (3) mangrove (as nature can't be resisted in this case - aquaculture can over rule it but nothing else land use wise except perhaps urban)
                                                                                                                             ;;  (4) plantation (as in Borneo this is major new use - and government controlled)
                                                                                                                             ;;  (5) crop - and set num-farming simultaneously
                                                                                                                             ;;  (6) tourism/mining/other - as don't preclude other uses
                                                                                                                             ;;  (7) anything left over gets to be native forest - and set num-forestry accordingly
                                                                                                                             ;;
                                                                                                                             ;; rank cells based on suitabilities and then look for transitions
                                                                                                                             ;; then working from max to min likelihood of transition convert x cells worth 
                                                                                                                             ;; (where x is the number of new cells of type y based on external econ demand)
                                                                                                                             
                                                                                                                             to do-use-transition
                                                                                                                             
                                                                                                                             ;print "Do use mapping"
                                                                                                                             
                                                                                                                             ;; find demand (originally based on tot-sector-demand, but switched to cells_required as allocating cells in reality
                                                                                                                                             let forestry-demand matrix:get cells_required 0 1
                                                                                                                                             let plantation-demand matrix:get cells_required 1 1
                                                                                                                                             let crop-demand matrix:get cells_required 2 1
                                                                                                                                             let aquacult-demand matrix:get cells_required 3 1
                                                                                                                                             let tourism-demand matrix:get cells_required 4 1 
                                                                                                                                             let mining-demand matrix:get cells_required 5 1
                                                                                                                                             let other-demand matrix:get cells_required 6 1
                                                                                                                                             let fisheries-demand matrix:get cells_required 7 1
                                                                                                                                             
                                                                                                                                             let tot-population ( tot-indigenous-population + tot-worker-population )
                                                                                                                                             let urban-demand (tot-population_orig * (tot-population / max-pop-density))
                                                                                                                                             
                                                                                                                                             ;; reset transition check   
                                                                                                                                             ask patches [ set transition-done 0 ]
                                                                                                                                             
                                                                                                                                             ;; check how many cells of each type needed and if enough of that already exist 
                                                                                                                                             let num-aquacult sum [num-pens] of patches
                                                                                                                                             let num-urban count patches with [is-urban? = true]
                                                                                                                                             let num-crop count land-patches with [forest-state = 1]
                                                                                                                                             let num-plantation count land-patches with [forest-state = 4]
                                                                                                                                             let num-forest count land-patches with [(forest-state = 2) or (forest-state = 3)]
                                                                                                                                             let tot-num-tourism sum [num-tourism] of patches       ;; as recorded at place of activities/resorts
                                                                                                                                             let tot-num-mining sum [num-mining] of land-patches    ;; assume terrestrial mining for now - TO DO IN FUTURE allow marine mining
                                                                                                                                             let tot-num-forestry sum [num-forestry] of land-patches
                                                                                                                                             let tot-num-fisheries sum [num-fisheries] of patches       ;; as recorded at place of activities/port
                                                                                                                                             let tot-num-other sum [num-other] of land-patches
                                                                                                                                             ;let tot-num-farming sum [num-farming] of land-patches   ;; not currently needed as covered by num-crop
                                                                                                                                             
                                                                                                                                             ;; rank and assign aquaculture  
                                                                                                                                             foreach sort-on [ suitability-aquacult ] water-patches [
                                                                                                                                                                                                     ask ? [   ; ask the land-patches ordered in descending order based on suitability-aquacult to test for transition
                                                                                                                                                                                                            if ((num-aquacult < aquacult-demand) and (transition-done < 1))
                                                                                                                                                                                                            [ let stochastic_scalar random-float 1.0
                                                                                                                                                                                                             if (stochastic_scalar < suitability-aquacult) 
                                                                                                                                                                                                             [ set is-aquacult? true
                                                                                                                                                                                                              set num-pens (num-pens + 1)
                                                                                                                                                                                                              set transition-done 1
                                                                                                                                                                                                              ]
                                                                                                                                                                                                             ]
                                                                                                                                                                                                            ]   
                                                                                                                                                                                                     ] 
                                                                                                                                             
                                                                                                                                             ;; rank and assign urban  
                                                                                                                                             if (alloc-urban?) [
                                                                                                                                                                foreach sort-on [ suitability-urban ] land-patches [
                                                                                                                                                                                                                    ask ? [   ; ask the land-patches ordered in descending order based on suitability-urban to test for transition
                                                                                                                                                                                                                           if ((num-urban < urban-demand) and (transition-done < 1))
                                                                                                                                                                                                                           [ let stochastic_scalar random-float 1.0
                                                                                                                                                                                                                            if (stochastic_scalar < suitability-urban) 
                                                                                                                                                                                                                            [ set is-urban? true
                                                                                                                                                                                                                             set num-urban (num-urban + 1)
                                                                                                                                                                                                                             set transition-done 1
                                                                                                                                                                                                                             ]
                                                                                                                                                                                                                            ]
                                                                                                                                                                                                                           ]   
                                                                                                                                                                                                                    ] 
                                                                                                                                                                ]
                                                                                                                                             
                                                                                                                                             ;; rank and assign plantations  
                                                                                                                                             foreach sort-on [ suitability-plantation ] land-patches [
                                                                                                                                                                                                      ask ? [   ; ask the land-patches ordered in descending order based on suitability-plantation to test for transition
                                                                                                                                                                                                             if ((num-plantation < plantation-demand) and (transition-done < 1))
                                                                                                                                                                                                             [ let stochastic_scalar random-float 1.0
                                                                                                                                                                                                              if (stochastic_scalar < suitability-plantation) 
                                                                                                                                                                                                              [ set is-forest? true
                                                                                                                                                                                                               set forest-state 4  ; plantation (forest state 1 = crop, forest state 2 and 3 = native forest)
                                                                                                                                                                                                               set num-plantation (num-plantation + 1)
                                                                                                                                                                                                               set transition-done 1
                                                                                                                                                                                                               ]
                                                                                                                                                                                                              ]
                                                                                                                                                                                                             ]   
                                                                                                                                                                                                      ] 
                                                                                                                                             
                                                                                                                                             ;; rank and assign crops  
                                                                                                                                             foreach sort-on [ suitability-crop ] land-patches [
                                                                                                                                                                                                ask ? [   ; ask the land-patches ordered in descending order based on suitability-crop to test for transition
                                                                                                                                                                                                       if ((num-crop < crop-demand) and (transition-done < 1))
                                                                                                                                                                                                       [ let stochastic_scalar random-float 1.0
                                                                                                                                                                                                        if (stochastic_scalar < suitability-crop) 
                                                                                                                                                                                                        [ set is-crop? true
                                                                                                                                                                                                         set forest-state 1  ; crop (forest state 1 = crop, forest state 2 and 3 = native forest)
                                                                                                                                                                                                         set num-crop (num-crop + 1)
                                                                                                                                                                                                         set num-farming (num-farming + 1)
                                                                                                                                                                                                         set transition-done 1
                                                                                                                                                                                                         ]
                                                                                                                                                                                                        ]
                                                                                                                                                                                                       ]   
                                                                                                                                                                                                ] 
                                                                                                                                             
                                                                                                                                             ;; rank and assign tourism  
                                                                                                                                             ifelse (tot-num-tourism < tourism-demand) 
                                                                                                                                             [ set tourism_infrastructure_invest tourism_infrastructure_invest_orig ]
                                                                                                                                             [ set tourism_infrastructure_invest 0.0 ]
                                                                                                                                             foreach sort-on [ suitability-tourism ] land-patches [
                                                                                                                                                                                                   ask ? [   ; ask the land-patches ordered in descending order based on suitability-tourism to test for transition
                                                                                                                                                                                                          if ((tot-num-tourism < tourism-demand) and (transition-done < 1))
                                                                                                                                                                                                          [ let stochastic_scalar random-float 1.0
                                                                                                                                                                                                           if (stochastic_scalar < suitability-tourism) 
                                                                                                                                                                                                           [ let step1 ceiling (tourism-demand - tot-num-tourism)
                                                                                                                                                                                                            if (step1 < 1) [ set step1 1 ]
                                                                                                                                                                                                            let num-new-op random step1
                                                                                                                                                                                                            set num-tourism (num-tourism + num-new-op)
                                                                                                                                                                                                            set tot-num-tourism (tot-num-tourism + num-new-op)              
                                                                                                                                                                                                            set transition-done 1
                                                                                                                                                                                                            ]
                                                                                                                                                                                                           ]
                                                                                                                                                                                                          ]   
                                                                                                                                                                                                   ] 
                                                                                                                                             
                                                                                                                                             ;; rank and assign mining  
                                                                                                                                             foreach sort-on [ suitability-mining ] land-patches [
                                                                                                                                                                                                  ask ? [   ; ask the land-patches ordered in descending order based on suitability-mining to test for transition
                                                                                                                                                                                                         if ((tot-num-mining < mining-demand) and (transition-done < 1))
                                                                                                                                                                                                         [ let stochastic_scalar random-float 1.0
                                                                                                                                                                                                          if (stochastic_scalar < suitability-mining) 
                                                                                                                                                                                                          [ let step1 ceiling (mining-demand - tot-num-mining)
                                                                                                                                                                                                           if (step1 < 1) [ set step1 1 ]
                                                                                                                                                                                                           let num-new-op random step1
                                                                                                                                                                                                           set num-mining (num-mining + num-new-op)
                                                                                                                                                                                                           set tot-num-mining (tot-num-mining + num-new-op)              
                                                                                                                                                                                                           set transition-done 1
                                                                                                                                                                                                           ]
                                                                                                                                                                                                          ]
                                                                                                                                                                                                         ]   
                                                                                                                                                                                                  ] 
                                                                                                                                             
                                                                                                                                             ;; rank and assign other services  
                                                                                                                                             foreach sort-on [ suitability-other ] land-patches [
                                                                                                                                                                                                 ask ? [   ; ask the land-patches ordered in descending order based on suitability-other to test for transition
                                                                                                                                                                                                        if ((tot-num-other < other-demand) and (transition-done < 1))
                                                                                                                                                                                                        [ let stochastic_scalar random-float 1.0
                                                                                                                                                                                                         if (stochastic_scalar < suitability-other) 
                                                                                                                                                                                                         [ let step1 ceiling (other-demand - tot-num-other)
                                                                                                                                                                                                          if (step1 < 1) [ set step1 1 ]
                                                                                                                                                                                                          let num-new-op random step1
                                                                                                                                                                                                          set num-other (num-other + num-new-op)
                                                                                                                                                                                                          set tot-num-other (tot-num-other + num-new-op)              
                                                                                                                                                                                                          set transition-done 1
                                                                                                                                                                                                          ]
                                                                                                                                                                                                         ]
                                                                                                                                                                                                        ]   
                                                                                                                                                                                                 ] 
                                                                                                                                             
                                                                                                                                             ;; rank and assign fisheries 
                                                                                                                                             foreach sort-on [ suitability-fishery ] land-patches [
                                                                                                                                                                                                   ask ? [   ; ask the land-patches ordered in descending order based on suitability-fisheries to test for transition
                                                                                                                                                                                                          if ((tot-num-fisheries < fisheries-demand) and (transition-done < 1))
                                                                                                                                                                                                          [ let stochastic_scalar random-float 1.0
                                                                                                                                                                                                           if (stochastic_scalar < suitability-fishery) 
                                                                                                                                                                                                           [ let step1 ceiling (fisheries-demand - tot-num-fisheries)
                                                                                                                                                                                                            if (step1 < 1) [ set step1 1 ]
                                                                                                                                                                                                            let num-new-op random step1
                                                                                                                                                                                                            set num-fisheries (num-fisheries + num-new-op)
                                                                                                                                                                                                            set tot-num-fisheries (tot-num-fisheries + num-new-op)              
                                                                                                                                                                                                            set transition-done 1
                                                                                                                                                                                                            ]
                                                                                                                                                                                                           ]
                                                                                                                                                                                                          ]   
                                                                                                                                                                                                   ] 
                                                                                                                                             
                                                                                                                                             ;; rank and assign forestry operations 
                                                                                                                                             foreach sort-on [ harvestable-forest ] land-patches [
                                                                                                                                                                                                  ask ? [   ; ask the land-patches ordered in descending order based on suitability-forestry to test for transition
                                                                                                                                                                                                         if ((tot-num-forestry < forestry-demand) and (transition-done < 1))
                                                                                                                                                                                                         [ let stochastic_scalar random-float 1.0
                                                                                                                                                                                                          if ((stochastic_scalar < harvestable-forest) and ((forest-state = 2) or (forest-state = 3)))
                                                                                                                                                                                                          [ let step1 ceiling (forestry-demand - tot-num-forestry)
                                                                                                                                                                                                           if (step1 < 1) [ set step1 1 ]
                                                                                                                                                                                                           let num-new-op random step1
                                                                                                                                                                                                           set num-forestry (num-forestry + num-new-op)
                                                                                                                                                                                                           set tot-num-forestry (tot-num-forestry + num-new-op)              
                                                                                                                                                                                                           set transition-done 1
                                                                                                                                                                                                           ]
                                                                                                                                                                                                          ]
                                                                                                                                                                                                         ]   
                                                                                                                                                                                                  ] 
                                                                                                                                             
                                                                                                                                             ;; theoretically should allocate native forests too - but will they just "grow"? TO DO IN FUTURE - check this assumption
                                                                                                                                             
                                                                                                                                             ;; Do degradation if demand < what's already present
                                                                                                                                             while [ forestry-demand < tot-num-forestry ][
                                                                                                                                                                                          ask one-of patches with [num-forestry > 0] [ set num-forestry (num-forestry - 1)]
                                                                                                                                                                                          set tot-num-forestry (tot-num-forestry - 1)
                                                                                                                                                                                          ]
                                                                                                                                             while [ plantation-demand < num-plantation ][
                                                                                                                                                                                          ask one-of patches with [forest-state = 4] [ set forest-state 2 ]
                                                                                                                                                                                          set num-plantation (num-plantation - 1)
                                                                                                                                                                                          ]
                                                                                                                                             while [ crop-demand < num-crop ][
                                                                                                                                                                              ask one-of patches with [forest-state = 1] [ set is-vacant? true]
                                                                                                                                                                              set num-crop (num-crop - 1)
                                                                                                                                                                              ]
                                                                                                                                             while [ aquacult-demand < num-aquacult ][
                                                                                                                                                                                      ask one-of patches with [num-pens > 0] [ set num-pens (num-pens - 1)]
                                                                                                                                                                                      set num-aquacult (num-aquacult - 1)
                                                                                                                                                                                      ]
                                                                                                                                             while [ tourism-demand < tot-num-tourism ][
                                                                                                                                                                                        ask one-of patches with [num-tourism > 0] [ set num-tourism (num-tourism - 1)]
                                                                                                                                                                                        set tot-num-tourism (tot-num-tourism - 1)
                                                                                                                                                                                        ]
                                                                                                                                             while [ mining-demand < tot-num-mining ][
                                                                                                                                                                                      ask one-of patches with [num-mining > 0] [ set num-mining (num-mining - 1)]
                                                                                                                                                                                      set tot-num-mining (tot-num-mining - 1)
                                                                                                                                                                                      ]
                                                                                                                                             while [ fisheries-demand < tot-num-fisheries ][
                                                                                                                                                                                            ask one-of patches with [num-fisheries > 0] [ set num-fisheries (num-fisheries - 1)]
                                                                                                                                                                                            set tot-num-fisheries (tot-num-fisheries - 1)
                                                                                                                                                                                            ]
                                                                                                                                             while [ other-demand < tot-num-other ][
                                                                                                                                                                                    ask one-of patches with [num-other > 0] [ set num-other (num-other - 1)]
                                                                                                                                                                                    set tot-num-other (tot-num-other - 1)
                                                                                                                                                                                    ]  
                                                                                                                                             
                                                                                                                                             end
                                                                                                                                             
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;; TERRESTRIAL LAND USE
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             
                                                                                                                                             ;;------------------------------------------------------------------------------------
                                                                                                                                             ;; Terrestrial habitat routines (growth, mortality, reproduction etc) for
                                                                                                                                             ;;   growth in native forest-cover, succession and disturbance (taken from/based on MayaSim)
                                                                                                                                             ;;
                                                                                                                                             
                                                                                                                                             to do-landuse
                                                                                                                                             
                                                                                                                                             ;print "Do land use"
                                                                                                                                             
                                                                                                                                             ;; primary production
                                                                                                                                             ask land-patches [
                                                                                                                                                               let npp-rain ( 3000 * ( 1 - exp( -0.000664 * rainfall))  )
                                                                                                                                                               let npp-temp ( 3000 / ( 1 + exp( 1.315 - (0.119 * temperature))))        
                                                                                                                                                               ifelse (npp-rain < npp-temp) 
                                                                                                                                                               [  set npp ( npp-rain ) ]
                                                                                                                                                               [ set npp ( npp-temp ) ] 
                                                                                                                                                               if npp < 500 [set npp 500]
                                                                                                                                                               ]  
                                                                                                                                             let mean-npp (mean [npp] of land-patches)
                                                                                                                                             
                                                                                                                                             ;; forest succession
                                                                                                                                             ask land-patches with [is-crop? = true]
                                                                                                                                             [ set forest-state 1 
                                                                                                                                              set succession-counter 1 ]
                                                                                                                                             ask land-patches with [is-crop? = false][
                                                                                                                                                                                      set succession-counter (succession-counter + 1 )
                                                                                                                                                                                      let npp-multiplier (npp / mean-npp )
                                                                                                                                                                                      
                                                                                                                                                                                      ;type "Time " type ticks type " x " type pxcor type " y " type pycor type " 1st forest-cover " type forest-cover type " forest-state " type forest-state type " succession-counter " print succession-counter
                                                                                                                                                                                      
                                                                                                                                                                                      ; Catastrophic disturbance due to population actions or storms
                                                                                                                                                                                      let real_disturb_rate 0.0
                                                                                                                                                                                      let this_disturb_rate_pop (disturb_rate_pop * (pop-gradient * 2.0 + 1.0 ))
                                                                                                                                                                                      if (real_disturb_rate < disturb_rate_climate) [ set real_disturb_rate disturb_rate_climate ]
                                                                                                                                                                                      if (real_disturb_rate < disturb_rate_pop) [ set real_disturb_rate this_disturb_rate_pop ]
                                                                                                                                                                                      let disturb_check random-float 100
                                                                                                                                                                                      if (disturb_check < real_disturb_rate) [
                                                                                                                                                                                                                              
                                                                                                                                                                                                                              ;type "Time " type ticks type " x " type pxcor type " y " type pycor type " disturb_check " type disturb_check type " real_disturb_rate " type real_disturb_rate
                                                                                                                                                                                                                              ;type " disturb_rate_climate " type disturb_rate_climate type " disturb_rate_pop " type disturb_rate_pop type " pop-gradient " print pop-gradient
                                                                                                                                                                                                                              
                                                                                                                                                                                                                              if (forest-state = 2) 
                                                                                                                                                                                                                              [ set succession-counter ceiling ( succession-counter * (disturb_check / real_disturb_rate))
                                                                                                                                                                                                                               if ( succession-counter < forest-state-change2) [ set forest-state 1 ]]
                                                                                                                                                                                                                              if (forest-state = 3)
                                                                                                                                                                                                                              [ set succession-counter ceiling ( succession-counter * (disturb_check / real_disturb_rate))
                                                                                                                                                                                                                               if ( succession-counter < forest-state-change3) [ set forest-state 3 ]
                                                                                                                                                                                                                               if ( succession-counter < forest-state-change2) [ set forest-state 1 ] ]
                                                                                                                                                                                                                              ]
                                                                                                                                                                                      
                                                                                                                                                                                      ;type "Time " type ticks type " x " type pxcor type " y " type pycor type " 2nd forest-cover " type forest-cover type " forest-state " type forest-state type " succession-counter " print succession-counter
                                                                                                                                                                                      
                                                                                                                                                                                      ; Do growth succession
                                                                                                                                                                                      set plantation-cover 0.0
                                                                                                                                                                                      if ((forest-state = 1) and (forest-state-change2 <= succession-counter * npp-multiplier)) 
                                                                                                                                                                                      [  set forest-state 2  
                                                                                                                                                                                       if (forest-cover = 0.0) [ set forest-cover min-forest-cover ]
                                                                                                                                                                                       set succession-counter forest-state-change2 ]
                                                                                                                                                                                      ifelse (forest-state > 1) 
                                                                                                                                                                                      [ ; grow forest
                                                                                                                                                                                       set forest-cover (forest-cover + ((1.0 - forest-cover) * forest-growth-rate - forest-mort-rate) * Time_Step) 
                                                                                                                                                                                       if (forest-cover > 1.0) [ set forest-cover 1.0 ]
                                                                                                                                                                                       ]
                                                                                                                                                                                      [ ; grow meadow instead - as distinct from crops
                                                                                                                                                                                       set crop-cover (ag-suit-npp * npp / max-ag-suit)        
                                                                                                                                                                                       ]
                                                                                                                                                                                      
                                                                                                                                                                                      ; Older forests don't grow spatially just vertically - i.e. to later succession stage
                                                                                                                                                                                      if ((forest-state = 2) and (forest-state-change3 <= succession-counter * npp-multiplier ) and (count neighbors with [forest-state = 3 ] >= state3-num-neigh-thresh)) [  set forest-state 3  ] 
                                                                                                                                                                                      if (forest-state = 4) [ set plantation-cover forest-cover ]
                                                                                                                                                                                      
                                                                                                                                                                                      ; Damage due to tourism
                                                                                                                                                                                      let forest_degrade (tourism-damage-rate * Time_Step)
                                                                                                                                                                                      set forest-cover (forest-cover - forest_degrade)
                                                                                                                                                                                      if (forest-cover < 0.0) [ set forest-cover 0.0 ]
                                                                                                                                                                                      
                                                                                                                                                                                      set succession-counter floor ( succession-counter - forest_degrade )
                                                                                                                                                                                      if (succession-counter < 1) [ set succession-counter 1 ]
                                                                                                                                                                                      
                                                                                                                                                                                      ;type "Time " type ticks type " x " type pxcor type " y " type pycor type " 3rd forest-cover " type forest-cover type " forest-state " type forest-state
                                                                                                                                                                                      ;type " succession-counter " type succession-counter type " npp-multiplier " type npp-multiplier type " forest_degrade " type forest_degrade type " tourism-damage-rate " print tourism-damage-rate
                                                                                                                                                                                      
                                                                                                                                                                                      ] 
                                                                                                                                             
                                                                                                                                             ;; soil state
                                                                                                                                             ask settlements [  ask my-edge-patches [ set use-impact (use-impact + soil-deg-rate) ]]
                                                                                                                                             ask land-patches [  
                                                                                                                                                               if (forest-state > 2) [ set use-impact use-impact - soil-regen-rate ]
                                                                                                                                                               if (use-impact < 0.01) [ set use-impact 0.01 ] 
                                                                                                                                                               set soil-prod (soil-prod-orig / use-impact)
                                                                                                                                                               ] 
                                                                                                                                             
                                                                                                                                             ;;;;;;;;;;;;;; Indicators ;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;; ecosystem services
                                                                                                                                             let flow 1.0 ;; TO DO IN FUTURE - in systems where don't get saturating rains then make this meaningful
                                                                                                                                             ask land-patches [  
                                                                                                                                                               set cropping-value (ag-value * ag-suit - use-impact)
                                                                                                                                                               set forest-value (wood-value * (forest-state - 1))
                                                                                                                                                               set env-degrade (pop-gradient * ecoservice-deg-factor)
                                                                                                                                                               set water-value water-value-param * flow  
                                                                                                                                                               set rain-value 1.0  ;; TO DO IN FUTURE - in systems where don't get saturating rains then make this meaningful
                                                                                                                                                               set ecosystem-services-value ( cropping-value + rain-value + water-value + forest-value - env-degrade ) 
                                                                                                                                                               ;if (ecosystem-services-value > 200) [ set ecosystem-services-value 200 ]   
                                                                                                                                                               ;if (ecosystem-services-value < 1) [ set ecosystem-services-value 1 ]     
                                                                                                                                                               ] 
                                                                                                                                             
                                                                                                                                             
                                                                                                                                             end
                                                                                                                                             
                                                                                                                                             ;;------------------------------------------------------------------------------------
                                                                                                                                             ;; Do living human industries
                                                                                                                                             ;; which in this case are cropping, plantation forestry and aquaculture/fish farming
                                                                                                                                             to do-forestry-farming
                                                                                                                                             
                                                                                                                                             ;print "Do forestry and farming"
                                                                                                                                             
                                                                                                                                             let area_per_farmer (1 / farmers-per-area)
                                                                                                                                             ask land-patches 
                                                                                                                                             [ set foregone-logging 0.0 
                                                                                                                                              set restore_num 0.0 ] ; initialise the trackers
                                                                                                                                             
                                                                                                                                             ask land-patches [  
                                                                                                                                                               set forest-state round forest-state ;; So forest-state is an integer value to test against
                                                                                                                                                               
                                                                                                                                                               ;; Agriculture - need to tend crops so don't transition into forest
                                                                                                                                                               ; get local farming population
                                                                                                                                                               let farm-workers (count farmers with [ home-settlement = my-settlement ])
                                                                                                                                                               set agricult_profit 0
                                                                                                                                                               ifelse ( is-crop? = true) 
                                                                                                                                                               [ set forest-state 1
                                                                                                                                                                let flow rainfall / 30.0  ;; may want to replace this with actual water flow as in original Maya model - so now just doing it based on averagedaily rainfall
                                                                                                                                                                set ag-suit ( ag-suit-npp * npp - ag-suit-slope * slope - ag-suit-flow * flow + ag-suit-soils * soil-prod - use-impact)  
                                                                                                                                                                if (ag-suit > max-ag-suit) [ set ag-suit max-ag-suit]
                                                                                                                                                                if ( ag-suit < 0.0 ) [ set ag-suit 0.0 ]
                                                                                                                                                                set crop-cover ((ag-suit / max-ag-suit) * area_per_farmer * farm-workers / cell_area)
                                                                                                                                                                if (crop-cover > 1.0) [ set crop-cover 1.0 ]
                                                                                                                                                                set ag-yield (max-yield * crop-cover * prop_land_harvested * ( 1 - processing_loss ) * (1 - origin-shift * ( exp (slope-yield * ag-suit)  )))
                                                                                                                                                                if (ag-yield < 0) [set ag-yield 0]
                                                                                                                                                                set agricult_profit (cropping-value * ag-yield - estab-cost)
                                                                                                                                                                ]
                                                                                                                                                               [ if ( forest-state > 1 ) [ set crop-cover 0 ]
                                                                                                                                                                set ag-yield 0
                                                                                                                                                                set agricult_profit 0
                                                                                                                                                                ]
                                                                                                                                                               
                                                                                                                                                               ;type "Time " type ticks type " x " type pxcor type " y " type pycor type " 4th forest-cover " type forest-cover type " forest-state " print forest-state
                                                                                                                                                               
                                                                                                                                                               ;; Forestry of native forests - only harvest if stage 3 (stage 2 immature)
                                                                                                                                                               set logging-prod 0.0     
                                                                                                                                                               let forestry-workers (count loggers with [ home-settlement = my-settlement ])
                                                                                                                                                               if ((forest-state = 3) and (forest-cover > 0.0))
                                                                                                                                                               [ let blue-econ 0.0
                                                                                                                                                                if ( mangrove-cover > 0.0 ) [   
                                                                                                                                                                                             let blueC-footprint (sum [mangrove-above-biom] of water-patches with [distance myself <= cruise_distance ])
                                                                                                                                                                                             set blueC-footprint (blueC-footprint / (10 ^ 9))
                                                                                                                                                                                             set blue-econ (blueC-footprint * C-value)
                                                                                                                                                                                             ]
                                                                                                                                                                let old-cover forest-cover
                                                                                                                                                                let harvest_check random-float 1.0
                                                                                                                                                                if (blue-econ-on = true) 
                                                                                                                                                                [ if ((blue-econ / used-blue-econ-thresh) > 1.0) 
                                                                                                                                                                 [ set harvest_check ( harvest_check * blue-econ / used-blue-econ-opt ) 
                                                                                                                                                                  set foregone-logging (foregone-logging + (blue-econ / used-blue-econ-opt))]
                                                                                                                                                                 ]   
                                                                                                                                                                
                                                                                                                                                                let do_harvest? true
                                                                                                                                                                if (stochastic_harvest? = true) [
                                                                                                                                                                                                 ifelse (harvest_check <= prop_harvest) 
                                                                                                                                                                                                 [ set do_harvest? true ]
                                                                                                                                                                                                 [ set do_harvest? false ]
                                                                                                                                                                                                 ]
                                                                                                                                                                
                                                                                                                                                                if (do_harvest? = true) 
                                                                                                                                                                [
                                                                                                                                                                 let harvest_area cell_area
                                                                                                                                                                 let needed_loggers ( loggers-per-area * cell_area * forest-cover )
                                                                                                                                                                 ifelse ( forestry-workers >= needed_loggers ) 
                                                                                                                                                                 [ set harvest_area cell_area ]
                                                                                                                                                                 [ set harvest_area ( cell_area * forestry-workers / needed_loggers) ]
                                                                                                                                                                 let area_reduction ( harvest_area / cell_area )
                                                                                                                                                                 let hr 0.0
                                                                                                                                                                 ifelse ( selective_logging? = false)
                                                                                                                                                                 [ set logging-prod ( harvest_area * harvest_per_area_wood * forest-cover * rel_trunk_density )
                                                                                                                                                                  set loggging-profit (logging-prod * wood-value - logging-cost * forest-cover)
                                                                                                                                                                  set forest-state 1
                                                                                                                                                                  set succession-counter 1
                                                                                                                                                                  set forest-cover (forest-cover - area_reduction)
                                                                                                                                                                  if (forest-cover < 0.0) [ set forest-cover 0.0 ]
                                                                                                                                                                  set hr area_reduction
                                                                                                                                                                  
                                                                                                                                                                  ;type "Time " type ticks type " logging-prod " type logging-prod type " harvest_area " type harvest_area
                                                                                                                                                                  ;type " harvest_per_area_wood " type  harvest_per_area_wood type " forest-cover " type forest-cover type " rel_density " print rel_trunk_density
                                                                                                                                                                  
                                                                                                                                                                  ]
                                                                                                                                                                 [ set logging-prod ( harvest_area * harvest_per_area_wood * forest-cover * rel_trunk_density * prop_selective )
                                                                                                                                                                  set loggging-profit (wood-value * logging-prod - logging-cost * forest-cover * prop_selective)
                                                                                                                                                                  set forest-state  2  
                                                                                                                                                                  set area_reduction ( area_reduction * prop_selective )
                                                                                                                                                                  set succession-counter forest-state-change2
                                                                                                                                                                  set forest-cover (forest-cover - area_reduction)
                                                                                                                                                                  if (forest-cover < 0.0) [ set forest-cover 0.0 ]
                                                                                                                                                                  set hr area_reduction
                                                                                                                                                                  ]
                                                                                                                                                                 set mangrove-harvest hr
                                                                                                                                                                 ]            
                                                                                                                                                                ]
                                                                                                                                                               
                                                                                                                                                               ;; Plantation forestry
                                                                                                                                                               if (forest-state = 4) 
                                                                                                                                                               [ set plantation-prod 0.0 
                                                                                                                                                                ifelse (non_lethal_harvest = true )
                                                                                                                                                                [  ; Collecting rubber or palm oil
                                                                                                                                                                 if ( forest-use-age > age_harvest ) 
                                                                                                                                                                 [ let prod_per_area (min-prod-per-area + forest-use-age * (max-prod-per-area - min-prod-per-area) / ( age-fully-mature - age_harvest))
                                                                                                                                                                  if (prod_per_area > max-prod-per-area) [ set prod_per_area max-prod-per-area ]
                                                                                                                                                                  set plantation-prod ( cell_area * prod_per_area * forest-cover * processing_efficiency )
                                                                                                                                                                  set plantation-profit (plantation-value * plantation-prod - oil-prod-cost * plantation-prod)
                                                                                                                                                                  ]
                                                                                                                                                                 ]
                                                                                                                                                                [ ; Logging plantations
                                                                                                                                                                 if ( forest-use-age > age_harvest ) 
                                                                                                                                                                 [ set forest-use-age 0  ; as all just cut down 
                                                                                                                                                                  set plantation-prod ( cell_area * harvest_per_area_wood * forest-cover * rel_trunk_density )
                                                                                                                                                                  set plantation-profit (plantation-value * plantation-prod - logging-cost * forest-cover)
                                                                                                                                                                  set forest-cover 0.0
                                                                                                                                                                  ]]
                                                                                                                                                                set forest-use-age (forest-use-age + Time_Step)    
                                                                                                                                                                
                                                                                                                                                                ;file-open "log.txt"
                                                                                                                                                                ;file-type "Time: " file-type Year file-type " x: " file-type pxcor file-type " y: " file-type pycor file-type " plantation-prod " file-type plantation-prod
                                                                                                                                                                ;file-type " cell_area " file-type cell_area file-type " harvest_per_area_wood " file-type harvest_per_area_wood file-type " forest-cover " file-type forest-cover
                                                                                                                                                                ;file-type " rel_density " file-type rel_density file-type " forest-state " file-type forest-state file-type " forest-use-age " file-type forest-use-age 
                                                                                                                                                                ;file-type " age_harvest " file-print age_harvest
                                                                                                                                                                ;file-close
                                                                                                                                                                
                                                                                                                                                                ]       
                                                                                                                                                               ] 
                                                                                                                                             matrix:set sector-prod 0 0 (sum [logging-prod] of land-patches)
                                                                                                                                             matrix:set sector-prod 1 0 (sum [plantation-prod] of land-patches)
                                                                                                                                             matrix:set sector-prod 2 0 (sum [ag-yield] of land-patches)
                                                                                                                                             
                                                                                                                                             ;; Aquaculture
                                                                                                                                             ask patches with [is-aquacult? = false] [ set aquacult-prod 0.0 ]
                                                                                                                                             ask patches with [is-aquacult? = true] [
                                                                                                                                                                                     ;; Use logistic growth function to represent grow out pond production - with fixed cost of feed 
                                                                                                                                                                                     let FFworkers (sum [members] of fishfarmers with [ (home-settlement = my-settlement) and (income > 0.0) ])
                                                                                                                                                                                     let new-num-pens (FFworkers * pen_per_worker)
                                                                                                                                                                                     let pen-loss (num-pens * pen-degrade-rate * Time_Step)
                                                                                                                                                                                     ifelse (new-num-pens >= num-pens) 
                                                                                                                                                                                     [ set num-pens new-num-pens - pen-loss ]
                                                                                                                                                                                     [ set num-pens (num-pens - pen-loss) ]
                                                                                                                                                                                     set aquacult-cover ( num-pens * pen-area / cell_area )
                                                                                                                                                                                     if (aquacult-cover > 1.0)  ;; As can't exceed the available area
                                                                                                                                                                                     [ set aquacult-cover 1.0
                                                                                                                                                                                      let step1 ( num-pens * pen-area / cell_area )
                                                                                                                                                                                      let step2 aquacult-cover / step1
                                                                                                                                                                                      set num-pens (num-pens * step2)
                                                                                                                                                                                      ]
                                                                                                                                                                                     let this_pen_capacity (pen_capacity * aquacult-cover)     
                                                                                                                                                                                     if ((this_pen_capacity > 0.0) and (farmedfish-biomass = 0)) [ set pen-use-age 0 ]
                                                                                                                                                                                     
                                                                                                                                                                                     let FFgrow 0.0
                                                                                                                                                                                     if (aquacult-cover > 0.0) [ set FFgrow ( farmedfish-biomass * growrate_farmedfish * ( 1.0 - farmedfish-biomass / this_pen_capacity)  * ( 0.6 + random-float 0.6)) ]
                                                                                                                                                                                     if ( FFgrow < 0.0) [ set FFgrow 0.0 ]
                                                                                                                                                                                     let FFmort ( farmedfish_mort * farmedfish-biomass ) * ( 0.8 + random-float 0.2)
                                                                                                                                                                                     let FFstock 0.0
                                                                                                                                                                                     if (pen-use-age = 0) 
                                                                                                                                                                                     [ set FFstock stocking_rate ] ; not a per time rate as once off event
                                                                                                                                                                                     
                                                                                                                                                                                     set farmedfish-biomass (farmedfish-biomass + ( FFgrow - FFmort ) * Time_Step + FFstock)
                                                                                                                                                                                     if (farmedfish-biomass < 0) [ set farmedfish-biomass 0 ]    
                                                                                                                                                                                     let startff farmedfish-biomass 
                                                                                                                                                                                     
                                                                                                                                                                                     let harvested? false     
                                                                                                                                                                                     
                                                                                                                                                                                     ifelse (pen-use-age >= age_harvest_pen) ; ready to harvest
                                                                                                                                                                                     [ set aquacult-prod (farmedfish-biomass * (1.0 - prop_guts))
                                                                                                                                                                                      set aquacult-profit (aquacult-value * farmedfish-biomass - aquacult-cost * num-pens)
                                                                                                                                                                                      set pen-use-age 0
                                                                                                                                                                                      set farmedfish-biomass 0.0
                                                                                                                                                                                      set harvested? true
                                                                                                                                                                                      ]
                                                                                                                                                                                     [ set aquacult-prod 0.0
                                                                                                                                                                                      set aquacult-profit 0.0
                                                                                                                                                                                      set pen-use-age (pen-use-age + Time_Step)
                                                                                                                                                                                      ]
                                                                                                                                                                                     
                                                                                                                                                                                     if (harvested? = false ) [
                                                                                                                                                                                                               ifelse (farmedfish-biomass >= (harvest_buffer * this_pen_capacity))  ; ready to harvest
                                                                                                                                                                                                               [ set aquacult-prod ((farmedfish-biomass - this_pen_capacity) * (1.0 - prop_guts))
                                                                                                                                                                                                                set aquacult-profit (aquacult-value * farmedfish-biomass - aquacult-cost * num-pens)
                                                                                                                                                                                                                set farmedfish-biomass this_pen_capacity
                                                                                                                                                                                                                set pen-use-age (pen-use-age + Time_Step)
                                                                                                                                                                                                                set harvested? true
                                                                                                                                                                                                                ]
                                                                                                                                                                                                               [ set aquacult-prod 0.0
                                                                                                                                                                                                                set aquacult-profit 0.0
                                                                                                                                                                                                                set pen-use-age (pen-use-age + Time_Step)
                                                                                                                                                                                                                ]
                                                                                                                                                                                                               ]       
                                                                                                                                                                                     ]
                                                                                                                                             matrix:set sector-prod 3 0 (sum [aquacult-prod] of patches)
                                                                                                                                             
                                                                                                                                             ask patches with [is-aquacult? = false] [ ; just to be careful - helps degrade old pens
                                                                                                                                                                                      set num-pens 0.0
                                                                                                                                                                                      ]
                                                                                                                                             
                                                                                                                                             ask patches with [num-pens = 0.0] [  ; abandoned pens mean no local aquaculture
                                                                                                                                                                                set is-aquacult? false
                                                                                                                                                                                ]
                                                                                                                                             
                                                                                                                                             
                                                                                                                                             
                                                                                                                                             end
                                                                                                                                             
                                                                                                                                             ;;------------------------------------------------------------------------------------
                                                                                                                                             ;; Do tourism activities (and pressure on living resources as a result). Based on tourism NetLogo model of Casagrandi, R. and S. Rinaldi. 2002. (by Fabio Boschetti and Nicky Grigg)
                                                                                                                                             to do-tourism
                                                                                                                                             
                                                                                                                                             ;print "Do tourism"
                                                                                                                                             
                                                                                                                                             ask patches [ set tourism_effort 0.0 ]
                                                                                                                                             
                                                                                                                                             ;; Deal with tourism numbers, infrastructure and economics
                                                                                                                                             ask settlements [
                                                                                                                                                              set current-place self
                                                                                                                                                              ;; do damage from visitors
                                                                                                                                                              let this_num_tourops (sum [members] of tourops with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                                              if (this_num_tourops > 0) [
                                                                                                                                                                                         ask patches with [distance current-place <= tour_distance ][ 
                                                                                                                                                                                                                                                     let home_dist distance current-place
                                                                                                                                                                                                                                                     if (home_dist = 0) [ set home_dist 1 ]
                                                                                                                                                                                                                                                     set tourism_effort ( tourism_effort + effort_per_operator * this_num_tourops / home_dist )  ;; so effort decays with distance from home settlement
                                                                                                                                                                                                                                                     ]
                                                                                                                                                                                         ]
                                                                                                                                                              set tourism-damage-rate (tourism_infrastruct_damage_rate * tourism-infrastructure + tour_op_damage_rate * tourism_effort + tourism_damage_rate * tourism-visits)
                                                                                                                                                              
                                                                                                                                                              let visits-per-operator 0.0
                                                                                                                                                              let crowding_factor 0.0
                                                                                                                                                              if (tourism-state = 1) 
                                                                                                                                                              [ set visits-per-operator visits-per-op-eco
                                                                                                                                                               set crowding_factor crowding_factor_eco ] 
                                                                                                                                                              if (tourism-state = 2) 
                                                                                                                                                              [ set visits-per-operator visits-per-op-van
                                                                                                                                                               set crowding_factor crowding_factor_van ] 
                                                                                                                                                              if (tourism-state = 3) 
                                                                                                                                                              [ set visits-per-operator visits-per-op-mass
                                                                                                                                                               set crowding_factor crowding_factor_mass ] 
                                                                                                                                                              
                                                                                                                                                              ;; adjust investment and infrastructure
                                                                                                                                                              let depreciate (depreciation_rate * tourism-infrastructure * Time_Step)
                                                                                                                                                              let invest ( tourism_infrastructure_invest * tourism-visits * Time_Step)
                                                                                                                                                              let incoming_tourists (( tourism-visits * (tourism_env_coefft * local-enviro / (local-enviro + expectation_on_env) + tourism_infrastruct_coefft * tourism-infrastructure / (tourism-infrastructure + expectation_on_infrastruct * tourism-visits + expectation_on_infrastruct))) * Time_Step)
                                                                                                                                                              let crowding ( tourism-visits * (tourism_competition_coefft - tourism-visits * crowding_factor) * Time_Step)
                                                                                                                                                              if (crowding < 0.0) [ set crowding 0.0 ]
                                                                                                                                                              
                                                                                                                                                              ;; update stock values
                                                                                                                                                              set tourism-infrastructure (tourism-infrastructure - depreciate + invest )
                                                                                                                                                              set tourism-visits ( tourism-visits + incoming_tourists - crowding )
                                                                                                                                                              
                                                                                                                                                              let scalar1 (random-float tourism_CV)
                                                                                                                                                              let scalar2 random-float (-1.0 * tourism_CV)
                                                                                                                                                              let random_factor (scalar1 + scalar2)    
                                                                                                                                                              if (tourism-visits > (visits-per-operator * this_num_tourops * Time_Step * 365.0 * random_factor)) ;; Going from per night to per Time_Step
                                                                                                                                                              [ set tourism-visits (visits-per-operator * this_num_tourops) 
                                                                                                                                                               set max_beds_hit max_beds_hit + 1 ]
                                                                                                                                                              if (tourism-visits < 0.0) [ set tourism-visits 0.0 ]
                                                                                                                                                              
                                                                                                                                                              if ((tourism-state < 3) and (max_beds_hit >= tourism-state-change ))
                                                                                                                                                              [ set max_beds_hit 0
                                                                                                                                                               set tourism-state (tourism-state + 1)]
                                                                                                                                                              ]
                                                                                                                                             set total_visits (sum [tourism-visits] of settlements)
                                                                                                                                             matrix:set sector-prod 4 0 total_visits  
                                                                                                                                             
                                                                                                                                             end
                                                                                                                                             
                                                                                                                                             ;;------------------------------------------------------------------------------------
                                                                                                                                             ;; Work out fishing effort levels to apply on fish stocks
                                                                                                                                             to do-fishing
                                                                                                                                             
                                                                                                                                             ;print "Do fishing"
                                                                                                                                             
                                                                                                                                             ;; Tally up last catch
                                                                                                                                             set total_catch (sum [ fishcatch ] of patches)
                                                                                                                                             set total_value ( total_catch * fish_price )
                                                                                                                                             let mgmt_scalar 1.0
                                                                                                                                             
                                                                                                                                             ; Check management actions - if in place
                                                                                                                                             if (Use_quota? = true) [
                                                                                                                                                                     let num_water count (patches with [is-land? = false])
                                                                                                                                                                     let Bmsy ((( 1.0 / ( 1.0 + fish_production_mu)) ^ ( 1.0 / fish_production_mu)) * carrying_capacity * num_water)
                                                                                                                                                                     let Cmsy ((fish_growth_rate * carrying_capacity * num_water) / 4.0)  ; analytic solution for yield y = F(B) at maximum (turning point) F'(B) = 0 assuming schafer logistic model for population form
                                                                                                                                                                     let scalar 1.0
                                                                                                                                                                     if ( total_catch > 0 ) [  ; Trying to get to a sustainable point
                                                                                                                                                                                             set scalar ( Cmsy / total_catch )
                                                                                                                                                                                             ]
                                                                                                                                                                     if ( scalar > 1.0 ) [ set scalar 1.0 ]
                                                                                                                                                                     if (( total_catch = 0 ) and ( sum ([fish-biomass] of water-patches) > 0.0)) [ set scalar 1.0 ]   ; In case the fishery was closed previously
                                                                                                                                                                     set mgmt_scalar scalar
                                                                                                                                                                     ]
                                                                                                                                             
                                                                                                                                             
                                                                                                                                             ; Deal with last time steps efforts
                                                                                                                                             ask settlements [
                                                                                                                                                              set catch-prod 0.0
                                                                                                                                                              set current-place self
                                                                                                                                                              ; Sum up past catch and profit
                                                                                                                                                              let val-prod (sum [fishcatch] of water-patches with [distance current-place <= cruise_distance ]) 
                                                                                                                                                              let fished_cells (count water-patches with [distance current-place <= cruise_distance ]) 
                                                                                                                                                              let tot_fishing_effort (sum [fishing_effort] of water-patches with [distance current-place <= cruise_distance ])
                                                                                                                                                              set catch-prod ( val-prod )
                                                                                                                                                              ask patch-here [ set patch-catch-prod ([catch-prod] of current-place) ]
                                                                                                                                                              set catch-profit (( val-prod * fish_price ) - (tot_fishing_effort * effort_cost))
                                                                                                                                                              set cpue 0.0
                                                                                                                                                              if (tot_fishing_effort > 0.0) [ set cpue (catch-prod / tot_fishing_effort) ]
                                                                                                                                                              ]
                                                                                                                                             
                                                                                                                                             ; Re-initialise
                                                                                                                                             ask water-patches 
                                                                                                                                             [ set fishing_effort 0.0 
                                                                                                                                              set foregone_effort 0.0 ]
                                                                                                                                             
                                                                                                                                             ask settlements [
                                                                                                                                                              set current-place self
                                                                                                                                                              let effort_scalar 1.0
                                                                                                                                                              if (cpue < min_cpue) [ set effort_scalar (1.0 - prop_effort_shift)]
                                                                                                                                                              if (cpue > max_cpue) [ set effort_scalar (1.0 + prop_effort_shift)]   
                                                                                                                                                              
                                                                                                                                                              ; Do new effort calculations
                                                                                                                                                              let this_num_fishers (sum [members] of fishers with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                                              ifelse (this_num_fishers > 0) 
                                                                                                                                                              [ set fishing_village? true
                                                                                                                                                               ; Find potential blue C value
                                                                                                                                                               let blueC-footprint 1.0  ;; TO DO - mangrove-cover?
                                                                                                                                                               let blue-econ (C-value * ((blueC-footprint * C-value) / 10 ^ 4))
                                                                                                                                                               
                                                                                                                                                               ; Find base fishing effort level
                                                                                                                                                               ask water-patches with [distance current-place <= cruise_distance ][ 
                                                                                                                                                                                                                                   let home_dist distance current-place
                                                                                                                                                                                                                                   if (home_dist = 0) [ set home_dist 1 ]
                                                                                                                                                                                                                                   set fishing_effort ( fishing_effort + effort_per_fisher * this_num_fishers * effort_scalar / (home_dist * fuel_effect))  ;; so effort decays with distance from home settlement
                                                                                                                                                                                                                                   
                                                                                                                                                                                                                                   ; Down scale effort if have other options
                                                                                                                                                                                                                                   if ((blue-econ-on = true) and ( blue-econ > used-blue-econ-thresh)) [ 
                                                                                                                                                                                                                                                                                                        let start_effort fishing_effort
                                                                                                                                                                                                                                                                                                        set fishing_effort (fishing_effort * (1.0 - blue-econ / used-blue-econ-opt)) 
                                                                                                                                                                                                                                                                                                        if (fishing_effort < 0.0) [ set fishing_effort 0.0]
                                                                                                                                                                                                                                                                                                        let end_effort fishing_effort
                                                                                                                                                                                                                                                                                                        set foregone_effort (foregone_effort + (start_effort - end_effort))
                                                                                                                                                                                                                                                                                                        ]
                                                                                                                                                                                                                                   
                                                                                                                                                                                                                                   ; Take into account fisheries management (quotas)
                                                                                                                                                                                                                                   if (Use_quota? = true) [ set fishing_effort ( fishing_effort * mgmt_scalar )  ]         
                                                                                                                                                                                                                                   ]  
                                                                                                                                                               ]
                                                                                                                                                              [ set fishing_village? false ]
                                                                                                                                                              
                                                                                                                                                              ;; Recognise the adjustment in fishers
                                                                                                                                                              if (effort_scalar < 1.0) 
                                                                                                                                                              [ let lost_fishers (this_num_fishers * prop_effort_shift)
                                                                                                                                                               let fishers_present (sum ([members] of fishers with [ (home-settlement = current-place) and (income > 0.0) ]))
                                                                                                                                                               ifelse (lost_fishers < fishers_present) 
                                                                                                                                                               [ ask fishers with [ (home-settlement = current-place) and (income > 0.0) ] [ set members (members - lost_fishers) ]  ;; As only losing some of them
                                                                                                                                                                ask fishers with [ (home-settlement = current-place) and (income = 0.0) ] [ set members (members + lost_fishers) ]] 
                                                                                                                                                               [ ask fishers with [ (home-settlement = current-place) and (income > 0.0) ] [ set members 0.0 ]  ;; As losing all of them
                                                                                                                                                                ask fishers with [ (home-settlement = current-place) and (income = 0.0) ] [ set members (members + fishers_present) ]]
                                                                                                                                                               ]
                                                                                                                                                              if (effort_scalar > 1.0) 
                                                                                                                                                              [ let gain_fishers (this_num_fishers * prop_effort_shift)
                                                                                                                                                               let extra_present (sum([members] of fishers with [ (home-settlement = current-place) and (income = 0.0) ]))
                                                                                                                                                               ask fishers with [ (home-settlement = current-place) and (income > 0.0) ] [ set members (members + gain_fishers) ]
                                                                                                                                                               ifelse (extra_present >= gain_fishers) 
                                                                                                                                                               [ ask fishers with [ (home-settlement = current-place) and (income = 0.0) ] [ set members (members - gain_fishers) ]]
                                                                                                                                                               [ ask fishers with [ (home-settlement = current-place) and (income = 0.0) ] [ set members 0.0 ]
                                                                                                                                                                let pop_diff (gain_fishers - extra_present)
                                                                                                                                                                set worker_population (worker_population + pop_diff)
                                                                                                                                                                set population (population + pop_diff) ]
                                                                                                                                                               ]  
                                                                                                                                                              
                                                                                                                                                              ]
                                                                                                                                             matrix:set sector-prod 7 0 (sum [catch-prod] of settlements)
                                                                                                                                             
                                                                                                                                             end
                                                                                                                                             
                                                                                                                                             ;;------------------------------------------------------------------------------------
                                                                                                                                             ;; Do industrial activity
                                                                                                                                             to do-industries
                                                                                                                                             let potential_prod 0.0
                                                                                                                                             let step3 0.0
                                                                                                                                             let resource_use_rate 0.0
                                                                                                                                             
                                                                                                                                             ;print "Do mining"
                                                                                                                                             
                                                                                                                                             ;; mining - TO DO IN FUTURE allow for variable extraction_rate, prices and costs
                                                                                                                                             ask settlements [
                                                                                                                                                              set current-place self
                                                                                                                                                              let mine_workers (sum [members] of miners with [ (home-settlement = current-place) and (income > 0.0) ])
                                                                                                                                                              let num_sites (count patches with [ mining-town = current-place])
                                                                                                                                                              let mine_check (sum [num-mining] of patches)    
                                                                                                                                                              ifelse (mine_workers > 0.0) [
                                                                                                                                                                                           ask patches with [ mining-town = current-place] [
                                                                                                                                                                                                                                            set resource_use_rate (mine_workers * extraction_rate * Time_Step / num_sites)        
                                                                                                                                                                                                                                            let reserve_contrib (nonrenewable_resources ^ mine_reserve_coefft)
                                                                                                                                                                                                                                            let value_contrib (resource_price ^ mine_price_coefft)
                                                                                                                                                                                                                                            set potential_prod (exp(short_run_coefft) * reserve_contrib * value_contrib)
                                                                                                                                                                                                                                            if (resource_use_rate > potential_prod) [ set resource_use_rate potential_prod ]
                                                                                                                                                                                                                                            let step1 random-float 1.0
                                                                                                                                                                                                                                            let step2 random-float 1.0
                                                                                                                                                                                                                                            set step3 (sqrt(-2.0 * (log step1 10 )) * cos(2.0 * 3.1415926 * step2))
                                                                                                                                                                                                                                            set mining-prod (step3 * sqrt(mining-var) + potential_prod)
                                                                                                                                                                                                                                            set nonrenewable_resources ( nonrenewable_resources -  mining-prod )
                                                                                                                                                                                                                                            if (nonrenewable_resources < 0.0) [ set nonrenewable_resources 0.0 ]
                                                                                                                                                                                                                                            set mining-profit (mining-prod * resource_price - mining-cost * mining-prod)
                                                                                                                                                                                                                                            ]
                                                                                                                                                                                           ]
                                                                                                                                                              [ set potential_prod 0.0
                                                                                                                                                               set step3 0.0
                                                                                                                                                               set resource_use_rate 0.0 ]    
                                                                                                                                                              ]    
                                                                                                                                             matrix:set sector-prod 5 0 (sum [mining-prod] of patches)
                                                                                                                                             
                                                                                                                                             ;; do spread of mining of resources dwindle
                                                                                                                                             ask patches with [ num-mining > 0 ][ 
                                                                                                                                                                                 if (nonrenewable_resources < (dwindling_mineral_level * init_nonrenewable_resources)) 
                                                                                                                                                                                 [ let mine-extent (sum [ num-mining ] of neighbors)
                                                                                                                                                                                  if (mine-extent = 0) [ ask one-of neighbors 
                                                                                                                                                                                                        [ set num-mining ( num-mining + 1) ]
                                                                                                                                                                                                        set mining-town current-place ]
                                                                                                                                                                                  ]
                                                                                                                                                                                 ]
                                                                                                                                             
                                                                                                                                             ;; Other industries
                                                                                                                                             ask settlements [
                                                                                                                                                              set current-place self
                                                                                                                                                              set prop_indig 0.0
                                                                                                                                                              if ( population > 0.0 ) [ set prop_indig (indigenous_population / population) ]
                                                                                                                                                              
                                                                                                                                                              set indust-prod ( sum [logging-prod] of patches with [my-settlement = current-place])
                                                                                                                                                              set indust-prod ( indust-prod + (sum [plantation-prod] of patches with [my-settlement = current-place]))
                                                                                                                                                              set indust-prod ( indust-prod + (sum [mining-prod] of patches with [my-settlement = current-place])) 
                                                                                                                                                              set indust-prod ( indust-prod + (sum [aquacult-prod] of patches with [my-settlement = current-place])) 
                                                                                                                                                              set indust-prod ( indust-prod + catch-prod) 
                                                                                                                                                              
                                                                                                                                                              let service_capital_depreciation ( service_capital / avg_life_service_capital )
                                                                                                                                                              let service_capital_invest ( indust-prod * prop_indust_output_alloc_services )
                                                                                                                                                              set service_capital ( service_capital + Time_Step * ( service_capital_invest - service_capital_depreciation ))
                                                                                                                                                              set service_output ( service_capital * prop_capacity_util / service_capital_output_ratio )
                                                                                                                                                              if ( service_output < 0.0 ) [ set service_output 0.0 ]
                                                                                                                                                              
                                                                                                                                                              ;file-open "log.txt"
                                                                                                                                                              ;file-type "Time: " file-type Year file-type " settlement: " file-type self file-type " service_output " file-type service_output
                                                                                                                                                              ;file-type " service_capital " file-type service_capital file-type " prop_capacity_util " file-type prop_capacity_util 
                                                                                                                                                              ;file-type " service_capital_output_ratio " file-print service_capital_output_ratio
                                                                                                                                                              ;file-close
                                                                                                                                                              
                                                                                                                                                              ;; GDP / GPI     
                                                                                                                                                              let weight_contribution (trades_weighting * (1.0 - prop_indig))
                                                                                                                                                              if (weight_contribution > 1.0) [ set weight_contribution 1.0 ]
                                                                                                                                                              set indust-prod ( sum [logging-prod] of patches with [my-settlement = current-place])
                                                                                                                                                              set indust-prod ( indust-prod + (sum [plantation-prod] of patches with [my-settlement = current-place]))
                                                                                                                                                              set indust-prod ( indust-prod + (sum [mining-prod] of patches with [mining-town = current-place])) ; indust is in charge of logging, plantations and mining
                                                                                                                                                              
                                                                                                                                                              set trade-GDP (wood-value * ( sum [logging-prod] of patches with [my-settlement = current-place]))
                                                                                                                                                              set trade-GDP ( trade-GDP + (plantation-value * (sum [plantation-prod] of patches with [my-settlement = current-place])))
                                                                                                                                                              set trade-GDP ( trade-GDP + (resource_price * (sum [mining-prod] of patches with [mining-town = current-place])))
                                                                                                                                                              let indig-trade-GDP ((1.0 - weight_contribution) * trade-GDP)
                                                                                                                                                              let worker-trade-GDP (weight_contribution * trade-GDP)
                                                                                                                                                              
                                                                                                                                                              let service-GDP service_output * service-value
                                                                                                                                                              let indig-service-GDP ((1.0 - weight_contribution) * service-GDP)
                                                                                                                                                              let worker-service-GDP (weight_contribution * service-GDP)   
                                                                                                                                                              
                                                                                                                                                              set ecoserv-benefit (mean [ecosystem-services-value] of my-influence-patches )
                                                                                                                                                              set ecoserv-GDP ecoserv-benefit * ecoserv-value 
                                                                                                                                                              let indig-ecoserv-GDP indig-C-payout
                                                                                                                                                              let worker-ecoserv-GDP worker-C-payout
                                                                                                                                                              let realised-ecoserv-GDP (indig-ecoserv-GDP + worker-ecoserv-GDP)
                                                                                                                                                              
                                                                                                                                                              set ag-yield-GDP settlement-ag-yield * ag-value
                                                                                                                                                              set tourism-GDP tourism-visits * visit-value 
                                                                                                                                                              
                                                                                                                                                              let indig-tourism-GDP ((1.0 - weight_contribution) * tourism-GDP)
                                                                                                                                                              let worker-tourism-GDP (weight_contribution * tourism-GDP)
                                                                                                                                                              
                                                                                                                                                              let aquacult-GDP (aquacult-value * (sum [farmedfish-biomass] of patches with [my-settlement = current-place]))
                                                                                                                                                              let val-prod (sum [fishcatch] of water-patches with [distance current-place <= cruise_distance ]) 
                                                                                                                                                              let fishing-GDP ( val-prod * fish_price )
                                                                                                                                                              set blue-GDP (aquacult-GDP + fishing-GDP)
                                                                                                                                                              
                                                                                                                                                              ifelse ( population = 0 ) [ set gdp-per-cap 0.0 ]
                                                                                                                                                              [ set gdp-per-cap (( ag-yield-GDP + trade-GDP + tourism-GDP + blue-GDP + realised-ecoserv-GDP )  / population ) ]
                                                                                                                                                              ifelse ( indigenous_population = 0 ) [ set indigenous-gdp-per-cap 0.0 ]
                                                                                                                                                              [ set indigenous-gdp-per-cap  (( ag-yield-GDP + fishing-GDP + indig-tourism-GDP + indig-service-GDP + indig-trade-GDP + indig-ecoserv-GDP ) / indigenous_population ) ]
                                                                                                                                                              ifelse ( worker_population = 0 ) [ set worker-gdp-per-cap 0.0 ]
                                                                                                                                                              [ set worker-gdp-per-cap (( aquacult-GDP + worker-tourism-GDP + worker-service-GDP + worker-trade-GDP + worker-ecoserv-GDP) / worker_population) ]
                                                                                                                                                              
                                                                                                                                                              ;file-open "log.txt"
                                                                                                                                                              ;file-type "Time: " file-type Year file-type " settlement " file-type current-place file-type " indigenous-gdp-per-cap " file-type indigenous-gdp-per-cap file-type " ag-yield-GDP " file-type ag-yield-GDP
                                                                                                                                                              ;file-type " fishing-GDP " file-type fishing-GDP file-type " indig-tourism-GDP " file-type indig-tourism-GDP file-type " indig-service-GDP " file-type indig-service-GDP
                                                                                                                                                              ;file-type " indig-trade-GDP " file-type indig-trade-GDP file-type " indig-ecoserv-GDP " file-type indig-ecoserv-GDP file-type " indigenous_population " file-print indigenous_population
                                                                                                                                                              ;file-type "Time: " file-type Year file-type " settlement " file-type current-place file-type " worker-gdp-per-cap " file-type worker-gdp-per-cap
                                                                                                                                                              ;file-type " aquacult-GDP " file-type aquacult-GDP file-type " worker-tourism-GDP " file-type worker-tourism-GDP file-type " worker-service-GDP " file-type worker-service-GDP
                                                                                                                                                              ;file-type " worker-trade-GDP " file-type worker-trade-GDP file-type " worker-ecoserv-GDP " file-type worker-ecoserv-GDP file-type " worker_population " file-print worker_population
                                                                                                                                                              ;file-close
                                                                                                                                                              
                                                                                                                                                              set local-income (catch-profit + (sum [agricult_profit] of land-patches with [my-settlement = current-place]))  ; locals focus on fishing and farming
                                                                                                                                                              set indust-income (sum [aquacult-profit] of land-patches with [my-settlement = current-place])  ; incoming migrants focus on aquaculture and share plantations, forestry, mining, services and tourism
                                                                                                                                                              set local-income (local-income + (1.0 - weight_contribution) * (service_output * service-value + tourism-GDP + (sum [loggging-profit] of land-patches with [my-settlement = current-place]))) ; tourism, services and logging split between them
                                                                                                                                                              set indust-income (indust-income + weight_contribution * (service_output * service-value + tourism-GDP + (sum [loggging-profit] of land-patches with [my-settlement = current-place])))
                                                                                                                                                              set indust-income (indust-income + weight_contribution * ((sum [plantation-profit] of land-patches with [my-settlement = current-place]) + (sum [mining-profit] of land-patches with [mining-town = current-place])))  ; locals focus on plantations, aquaculture and mining
                                                                                                                                                              ]  
                                                                                                                                             matrix:set sector-prod 6 0 (sum [service_output] of settlements)
                                                                                                                                             
                                                                                                                                             end
                                                                                                                                             
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;; DEVELOPMENT AND MACRO-ECONOMICS
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;;------------------------------------------------------------------------------------
                                                                                                                                             ;; Do urban areas
                                                                                                                                             
                                                                                                                                             to do-development
                                                                                                                                             
                                                                                                                                             ;print "Do development"
                                                                                                                                             
                                                                                                                                             ;; Urban 
                                                                                                                                             ; Expansion of urban areas
                                                                                                                                             ask land-patches [ 
                                                                                                                                                               if (new_city? = true) [
                                                                                                                                                                                      set is-urban? true 
                                                                                                                                                                                      set new_city? false
                                                                                                                                                                                      set num_cities (num_cities + 1)          
                                                                                                                                                                                      set human-population new_pop
                                                                                                                                                                                      let local_new_pop new_pop
                                                                                                                                                                                      let local_prop_indig new_prop_indig
                                                                                                                                                                                      
                                                                                                                                                                                      ; Create urban sprawl
                                                                                                                                                                                      sprout-settlements 1 [
                                                                                                                                                                                                            set color grey 
                                                                                                                                                                                                            set jobs_avail 0
                                                                                                                                                                                                            set tot_unemployment 0
                                                                                                                                                                                                            set jobs_avail_to_fill 0
                                                                                                                                                                                                            set tot_unemployment_to_fill 0
                                                                                                                                                                                                            set out-migration 0
                                                                                                                                                                                                            set in-migration 0           
                                                                                                                                                                                                            set job-adds matrix:make-constant 8 1 0.0
                                                                                                                                                                                                            
                                                                                                                                                                                                            set population local_new_pop
                                                                                                                                                                                                            set prop_indig local_prop_indig
                                                                                                                                                                                                            set indigenous_population (prop_indig * population)
                                                                                                                                                                                                            set worker_population ((1.0 - prop_indig) * population)
                                                                                                                                                                                                            
                                                                                                                                                                                                            set current-place self
                                                                                                                                                                                                            area-of-influence
                                                                                                                                                                                                            create-populations
                                                                                                                                                                                                            populate-sprawl             
                                                                                                                                                                                                            
                                                                                                                                                                                                            ]
                                                                                                                                                                                      ] 
                                                                                                                                                               ]
                                                                                                                                             ; Initialise for next time step 
                                                                                                                                             ask land-patches [ set new_city? false ]
                                                                                                                                             
                                                                                                                                             ; Decay of urban areas
                                                                                                                                             ask settlements with [population < min_pop_density][ 
                                                                                                                                                                                                 set current-place self
                                                                                                                                                                                                 ask patch-here 
                                                                                                                                                                                                 [set human-population 0.0
                                                                                                                                                                                                  set is-vacant? true ]
                                                                                                                                                                                                 ask patches with [my-settlement = current-place] 
                                                                                                                                                                                                 [ set my-settlement 0
                                                                                                                                                                                                  set mapped? false ]
                                                                                                                                                                                                 
                                                                                                                                                                                                 ; All leave the ghost town
                                                                                                                                                                                                 ask community-here [ die ]
                                                                                                                                                                                                 ask farmers-here [ die ]
                                                                                                                                                                                                 ask fishers-here [ die ]
                                                                                                                                                                                                 ask fishfarmers-here [ die ]
                                                                                                                                                                                                 ask tourops-here [ die ]
                                                                                                                                                                                                 ask loggers-here [ die ]
                                                                                                                                                                                                 ask plantworkers-here [ die ]
                                                                                                                                                                                                 ask miners-here [ die ]
                                                                                                                                                                                                 ask keepers-here [ die ]    
                                                                                                                                                                                                 
                                                                                                                                                                                                 ]
                                                                                                                                             
                                                                                                                                             ; Renew mapping  
                                                                                                                                             ask settlements [ 
                                                                                                                                                              set current-place self
                                                                                                                                                              area-of-influence  
                                                                                                                                                              set settlement-ag-yield (( sum [ag-yield] of my-edge-patches ) * cell_area )   
                                                                                                                                                              ask my-influence-patches [
                                                                                                                                                                                        set is-vacant? false
                                                                                                                                                                                        let dist (sqrt cell_area * distance current-place)
                                                                                                                                                                                        set pop-gradient (pop-gradient + [population] of current-place / (dist + 1) / pop-grad-denom )
                                                                                                                                                                                        if (pop-gradient > influence_dist) [set pop-gradient influence_dist]
                                                                                                                                                                                        ]
                                                                                                                                                              ]
                                                                                                                                             
                                                                                                                                             ask land-patches with [(is-crop? = true) and (my-settlement = 0)] [set is-crop? false ]  ;; So if settlements shrink can allow for forest regeneration - unlikely to occur, need to allow for intention release too
                                                                                                                                             
                                                                                                                                             end  
                                                                                                                                             
                                                                                                                                             ;;------------------------------------------------------------------------------------
                                                                                                                                             ; Areas of influnce for urban areas
                                                                                                                                             to area-of-influence
                                                                                                                                             let pop-scaled-dist (population / pop-grad-denom)  
                                                                                                                                             if (pop-scaled-dist > influence_dist) [set pop-scaled-dist influence_dist] 
                                                                                                                                             if (pop-scaled-dist < 1) [ set pop-scaled-dist sqrt cell_area ]
                                                                                                                                             set my-influence-patches ( patches with [ sqrt cell_area * distance current-place <= pop-scaled-dist]) 
                                                                                                                                             ask my-influence-patches 
                                                                                                                                             [ set my-settlement current-place
                                                                                                                                              set mapped? true ]
                                                                                                                                             set pop-scaled-dist (pop-scaled-dist * prop_edge)
                                                                                                                                             if (pop-scaled-dist < 1) [ set pop-scaled-dist 1 ]
                                                                                                                                             set my-edge-patches ( land-patches with [ sqrt cell_area * distance current-place <= pop-scaled-dist]) 
                                                                                                                                             
                                                                                                                                             ask patches with [distance current-place <= mining-truck-radius ][ 
                                                                                                                                                                                                               if (num-mining > 0) [ set mining-town current-place ]    
                                                                                                                                                                                                               ]
                                                                                                                                             
                                                                                                                                             end  
                                                                                                                                             
                                                                                                                                             ;;------------------------------------------------------------------------------------
                                                                                                                                             ;; Do macroeconomic demand and economics
                                                                                                                                             ;   0 = forestry
                                                                                                                                             ;   1 = plantations
                                                                                                                                             ;   2 = crops
                                                                                                                                             ;   3 = aquaculture
                                                                                                                                             ;   4 = tourism
                                                                                                                                             ;   5 = mining
                                                                                                                                             ;   6 = other (services/industries in urban areas)
                                                                                                                                             ;   7 = fisheries
                                                                                                                                             to do-macro-econ
                                                                                                                                             
                                                                                                                                             ;print "Do macroeconomics"
                                                                                                                                             
                                                                                                                                             let tot-population ( tot-indigenous-population + tot-worker-population )
                                                                                                                                             
                                                                                                                                             ;; do existing employment
                                                                                                                                             let step1 (count loggers)
                                                                                                                                             ifelse (step1 = 0) [ matrix:set rel-employed 0 0 0 ]
                                                                                                                                             [ matrix:set rel-employed 0 0 ((count loggers with [income > 0.0]) / step1) ]
                                                                                                                                             set step1 (count plantworkers)
                                                                                                                                             ifelse (step1 = 0) [ matrix:set rel-employed 1 0 0 ]
                                                                                                                                             [ matrix:set rel-employed 1 0 ((count plantworkers with [income > 0.0]) / step1) ]
                                                                                                                                             set step1 (count farmers)
                                                                                                                                             ifelse (step1 = 0) [ matrix:set rel-employed 2 0 0 ]
                                                                                                                                             [ matrix:set rel-employed 2 0 ((count farmers with [income > 0.0]) / step1) ]
                                                                                                                                             set step1 (count fishfarmers)
                                                                                                                                             ifelse (step1 = 0) [ matrix:set rel-employed 3 0 0 ]
                                                                                                                                             [ matrix:set rel-employed 3 0 ((count fishfarmers with [income > 0.0]) / step1) ]
                                                                                                                                             set step1 (count tourops)
                                                                                                                                             ifelse (step1 = 0) [ matrix:set rel-employed 4 0 0 ]
                                                                                                                                             [ matrix:set rel-employed 4 0 ((count tourops with [income > 0.0]) / step1) ]
                                                                                                                                             set step1 (count miners)
                                                                                                                                             ifelse (step1 = 0) [ matrix:set rel-employed 5 0 0 ]
                                                                                                                                             [ matrix:set rel-employed 5 0 ((count miners with [income > 0.0]) / step1) ]
                                                                                                                                             set step1 (count community)
                                                                                                                                             ifelse (step1 = 0) [ matrix:set rel-employed 6 0 0 ]
                                                                                                                                             [ matrix:set rel-employed 6 0 ((count community with [income > 0.0]) / step1) ]
                                                                                                                                             set step1 (count fishers)
                                                                                                                                             ifelse (step1 = 0) [ matrix:set rel-employed 7 0 0 ]
                                                                                                                                             [ matrix:set rel-employed 7 0 ((count fishers with [income > 0.0]) / step1) ]
                                                                                                                                             set tot-indigenous-gdp-per-cap (mean [indigenous-gdp-per-cap] of settlements)
                                                                                                                                             set tot-worker-gdp-per-cap (mean [worker-gdp-per-cap] of settlements)
                                                                                                                                             
                                                                                                                                             ;; tourism
                                                                                                                                             set num_marine_spot (count patches with [beach-cover > 0])
                                                                                                                                             let gross_temp_change ( temp_step * Year )
                                                                                                                                             let temp_effect (gross_temp_change * tourism_temp_coefft)
                                                                                                                                             let denom ( 1.0 + 0.001 * exp(-0.033 * (avg_rainfall - 695.0)))  
                                                                                                                                             set denom ( denom ^ (1.0 / 0.95 ))
                                                                                                                                             let rain_effect ( 0.2 / ( 0.2 + (( 1.0 - 0.2 ) / denom )) ) ;; this is based on rainfall in Sabah vs rainfall in Cairns in combo with data from Coghlan & Prideaux (2009) Cairns tourism-weather data
                                                                                                                                             let storm_effect ( 1.0 ) ;; currently covered in rain_effect, but may want to bring in cyclones here
                                                                                                                                             let tourism-demand (base_tourism * ((1.0 - beach_beta * exp(-1.0 * beach_alpha * num_marine_spot) ) / (1.0 - exp (-1.0 * beach_alpha * num_marine_spot_orig))) * (1.0 + temp_effect + rain_effect + storm_effect))  
                                                                                                                                             
                                                                                                                                             ;; do overall/regional economics
                                                                                                                                             ;; for tourism, fisheries, forestry, farming, mining, other-indust where
                                                                                                                                             set tot_nf matrix:get tot_suitability 3 0
                                                                                                                                             set tot_nf_orig matrix:get tot_suitability 3 1
                                                                                                                                             if (tot_nf > max-tot-suit) [ set tot_nf 0.0 ]
                                                                                                                                             
                                                                                                                                             let num_sectors 7
                                                                                                                                             let counter1 0
                                                                                                                                             while [ counter1 < num_sectors ][
                                                                                                                                                                              let counter2 0
                                                                                                                                                                              let tot-demand 0.0
                                                                                                                                                                              while [ counter2 < num_sectors ][
                                                                                                                                                                                                               let demand-coefft matrix:get econ-coeffts counter1 counter2
                                                                                                                                                                                                               let sector-output matrix:get sector-prod counter2 0
                                                                                                                                                                                                               set tot-demand (tot-demand + demand-coefft * sector-output )
                                                                                                                                                                                                               set counter2 (counter2 + 1) 
                                                                                                                                                                                                               ]    
                                                                                                                                                                              let wealth-influences matrix:get wealth-coeffts counter1 0
                                                                                                                                                                              let domestic_k matrix:get domestic-coeffts counter1 0
                                                                                                                                                                              let domestic-demand 0.0
                                                                                                                                                                              ifelse (gdp_demand = false)
                                                                                                                                                                              [ set domestic-demand (domestic_k * exp(wealth-influences * ( tot-rel-employment - tot-rel-employment-orig )) * tot-population) ]
                                                                                                                                                                              [ let indig-consump-coefft matrix:get indig-consumption-coefft counter1 0
                                                                                                                                                                               let worker-consump-coefft matrix:get worker-consumption-coefft counter1 0
                                                                                                                                                                               let indig-domestic-demand ( domestic_k * exp( indig-consump-coefft * (tot-indigenous-gdp-per-cap - tot-indigenous-gdp-per-cap-orig)) * tot-indigenous-population )
                                                                                                                                                                               let worker-domestic-demand ( domestic_k * exp( worker-consump-coefft * (tot-worker-gdp-per-cap - tot-worker-gdp-per-cap-orig)) * tot-worker-population )
                                                                                                                                                                               set domestic-demand (indig-domestic-demand + worker-domestic-demand)
                                                                                                                                                                               ]
                                                                                                                                                                              
                                                                                                                                                                              let outside-demand matrix:get external-demand counter1 0
                                                                                                                                                                              set tot-demand (tot-demand + domestic-demand + outside-demand)   
                                                                                                                                                                              if (counter1 = 4) [ set tot-demand tourism-demand]
                                                                                                                                                                              let tot-demand-old matrix:get tot-sector-demand counter1 0
                                                                                                                                                                              let demand-change (tot-demand - tot-demand-old)
                                                                                                                                                                              let rel_demand_change demand-change / tot-demand-old
                                                                                                                                                                              if (rel_demand_change > max-econ-growth-rate) 
                                                                                                                                                                              [ set tot-demand ((1.0 + max-econ-growth-rate) * tot-demand-old)  ; constrain growth to plausible levels
                                                                                                                                                                               set demand-change (tot-demand - tot-demand-old) ]               ; recalculate resulting new demand
                                                                                                                                                                              matrix:set tot-sector-demand counter1 0 tot-demand    
                                                                                                                                                                              let import_k matrix:get import-coeffts counter1 0
                                                                                                                                                                              let sector_imports matrix:get tot-imports counter1 0
                                                                                                                                                                              let new_imports (import_k * demand-change)
                                                                                                                                                                              let tot_sector_imports (sector_imports + new_imports)
                                                                                                                                                                              
                                                                                                                                                                              let job_k matrix:get employment-coeffts counter1 0
                                                                                                                                                                              let tot_jobs matrix:get num-jobs counter1 0
                                                                                                                                                                              let new_jobs (demand-change * job_k)
                                                                                                                                                                              let final_jobs (tot_jobs + new_jobs)
                                                                                                                                                                              if (final_jobs < 0.0) [ set final_jobs 0.0 ]
                                                                                                                                                                              
                                                                                                                                                                              matrix:set tot-sector-demand counter1 0 tot-demand
                                                                                                                                                                              matrix:set tot-imports counter1 0 tot_sector_imports
                                                                                                                                                                              matrix:set avail-jobs counter1 0 new_jobs
                                                                                                                                                                              matrix:set num-jobs counter1 0 final_jobs
                                                                                                                                                                              
                                                                                                                                                                              ;; land-use densities
                                                                                                                                                                              let this_sectorid matrix:get sectorid counter1 0
                                                                                                                                                                              let tot_suit_orig matrix:get tot_suitability this_sectorid 1
                                                                                                                                                                              let land_density_sensitivity matrix:get sector_land_density_sensitivity counter1 0
                                                                                                                                                                              let land_qual_sensitivity matrix:get sector_land_qual_sensitivity counter1 0
                                                                                                                                                                              let use-density matrix:get sector-use-density counter1 0
                                                                                                                                                                              let cells_required_orig matrix:get cells_required counter1 0
                                                                                                                                                                              let this_cells_required cells_required_orig
                                                                                                                                                                              if (use-density > 0) [ set this_cells_required ( final_jobs / use-density )]
                                                                                                                                                                              let this-tot-suit matrix:get tot_suitability this_sectorid 0
                                                                                                                                                                              if ( tot_suit_orig > max-tot-suit) [set tot_suit_orig max-tot-suit ] 
                                                                                                                                                                              if ( this-tot-suit > max-tot-suit) [set this-tot-suit max-tot-suit ]
                                                                                                                                                                              let step3 (tot_nf * tot_suit_orig)
                                                                                                                                                                              if ( step3 = 0.0 ) [ set step3 1.0 ]
                                                                                                                                                                              let step4 ( this_cells_required * tot_suit_orig )
                                                                                                                                                                              if ( step4 = 0.0 ) [ set step4 1.0 ]
                                                                                                                                                                              
                                                                                                                                                                              set step1 (( (this-tot-suit * tot_nf_orig) / step3) ^ land_density_sensitivity)  ;; TO DO FIX - bound this explicitly so can't get ridiculous numbers - then can remove kludge catch based on max-density-inc-rate
                                                                                                                                                                              let step2 (( (this-tot-suit * cells_required_orig) / step4) ^ land_qual_sensitivity)  ;; TO DO FIX - bound this so can't get ridiculous numbers - then can remove kludge catch based on max-density-inc-rate
                                                                                                                                                                              if ((step1 * step2) > (1.0 + max-density-inc-rate)) 
                                                                                                                                                                              [ set step1 1.0 
                                                                                                                                                                               set step2 (1.0 + max-density-inc-rate) ]
                                                                                                                                                                              set use-density 1.0
                                                                                                                                                                              if (this_cells_required > 0.0) [ set use-density ( final_jobs / this_cells_required ) * step1 * step2 ]
                                                                                                                                                                              
                                                                                                                                                                              matrix:set sector-use-density counter1 0 use-density
                                                                                                                                                                              matrix:set cells_required counter1 1 this_cells_required
                                                                                                                                                                              
                                                                                                                                                                              set counter1 (counter1 + 1) 
                                                                                                                                                                              ]
                                                                                                                                             set urban_cells_required ( tot-population / urban-use-density)
                                                                                                                                             
                                                                                                                                             end
                                                                                                                                             
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;; CALCULATE INDICATORS FOR OUTPUT
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             
                                                                                                                                             ;;------------------------------------------------------------------------------------
                                                                                                                                             ;; Get Blue carbon indices
                                                                                                                                             to get-C
                                                                                                                                             ;print "Calculate C"
                                                                                                                                             
                                                                                                                                             let max_mangrove_level (cell_area * mass_per_area_wood * 10000000000) ; converting from cm-2 to km-2
                                                                                                                                             let mass_tree 0.0
                                                                                                                                             
                                                                                                                                             ask patches [
                                                                                                                                                          if ( forest-state = 2 ) [ set mass_tree (mass_per_area_wood * rel_small_tree_size) ]
                                                                                                                                                          if ( forest-state = 3 ) [ set mass_tree mass_per_area_wood ]
                                                                                                                                                          
                                                                                                                                                          ;; biomass C-pool - mobile living biomass too volatile so don't count toward the Blue-C pool (except for corals, seagrass, mangroves, forest etc)
                                                                                                                                                          set bluebiom-C (mangrove-above-biom / prop_C)
                                                                                                                                                          set bluebiom-C (bluebiom-C / 1000)  ; so in t/km2
                                                                                                                                                          set forest-C ((( forest-cover * mass_tree * rel_trunk_density) / prop_C) / 1000)  ; so in t/km2
                                                                                                                                                          set plantation-C (( plantation-cover * mass_per_area_wood * rel_trunk_density) / prop_C)
                                                                                                                                                          let cover-biomass ((( bluebiom-C + forest-C ) * prop_C) / 1000)  ; so in t/km2
                                                                                                                                                          
                                                                                                                                                          ;; piggy back on some other ecoloigically related indicators
                                                                                                                                                          set coastal-protection-rating ((mangrove-above-biom / max_mangrove_level))  
                                                                                                                                                          let forest-step 0.0
                                                                                                                                                          if ((forest-state = 2) or (forest-state = 3)) [ set forest-step ( forest-cover * mass_tree * rel_trunk_density ) ]
                                                                                                                                                          let plantation-step 0.0
                                                                                                                                                          if (forest-state = 4) [ set plantation-step (harvest_per_area_wood * forest-cover * rel_trunk_density ) ]
                                                                                                                                                          let fish-step ( fish-biomass * sel_fish )
                                                                                                                                                          set harvestable-resources (forest-step + plantation-step + fish-step )
                                                                                                                                                          set blueC-value ( bluebiom-C * C-value)
                                                                                                                                                          set harvestable-forest forest-step
                                                                                                                                                          
                                                                                                                                                          set ecosystem-state (cover-biomass + fish-biomass )  ;; as these are the groups important to tourists
                                                                                                                                                          
                                                                                                                                                          ]
                                                                                                                                             set total_C (sum [soil-C] of patches)
                                                                                                                                             set total_C ( total_C + sum [bluebiom-C] of patches) 
                                                                                                                                             set total_C ( total_C + sum [forest-C] of patches) 
                                                                                                                                             set total_C ( total_C + sum [plantation-C] of patches) 
                                                                                                                                             
                                                                                                                                             end
                                                                                                                                             
                                                                                                                                             ;;------------------------------------------------------------------------------------
                                                                                                                                             ;; Reporting routines
                                                                                                                                             to calc-new-indicators
                                                                                                                                             
                                                                                                                                             ;print "Calculate new indicators"
                                                                                                                                             
                                                                                                                                             ;; find relative totoal emplyment
                                                                                                                                             let sum_emplyment 0.0
                                                                                                                                             let counter 0
                                                                                                                                             while [counter < 8][
                                                                                                                                                                 let employ_increment matrix:get rel-employed counter 0
                                                                                                                                                                 set sum_emplyment (sum_emplyment + employ_increment)
                                                                                                                                                                 set counter (counter + 1)
                                                                                                                                                                 ]
                                                                                                                                             set sum_emplyment (sum_emplyment / 8.0)  ;; normalise
                                                                                                                                             set tot-rel-employment sum_emplyment
                                                                                                                                             
                                                                                                                                             set tot_biodiversity (mean [biodiversity] of patches) ;; TO DO in FUTURE - use relationship building off patch diversity to give overall diversity (beta or gamma or something)
                                                                                                                                             set tot_mangrove (mean [mangrove-cover] of patches)
                                                                                                                                             
                                                                                                                                             set tot_coastal-protection (mean [coastal-protection-rating] of water-patches)
                                                                                                                                             set tot_coastal-protection (tot_coastal-protection + mean [coastal-protection-rating] of coast-patches)
                                                                                                                                             
                                                                                                                                             set tot_harvest (sum [catch-prod] of settlements)
                                                                                                                                             set tot_harvest (tot_harvest + (sum [logging-prod] of land-patches))
                                                                                                                                             set tot_harvestable (sum [harvestable-resources] of patches)
                                                                                                                                             set tot_local-income (sum [local-income] of settlements)
                                                                                                                                             set tot_indust-income (sum [indust-income] of settlements)
                                                                                                                                             
                                                                                                                                             set tot-C-bluebiom (sum [bluebiom-C] of patches)
                                                                                                                                             set tot-C-forest (sum [forest-C] of patches)
                                                                                                                                             set tot-C-plantation (sum [plantation-C] of patches)
                                                                                                                                             set tot-C-soil (sum [soil-C] of patches)
                                                                                                                                             
                                                                                                                                             set tot_blueC-value (tot-C-bluebiom * C-value)
                                                                                                                                             set tot_forestC-value (tot-C-forest * C-value)
                                                                                                                                             set tot_plantationC-value (tot-C-plantation * C-value)
                                                                                                                                             set tot_C-value ( total_C * C-value)
                                                                                                                                             
                                                                                                                                             end
                                                                                                                                             
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;; OUTPUT VISUALISATION ROUTINES
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                                                                                                                                             
                                                                                                                                             ;------------------------------------------------------------------------------------------------
                                                                                                                                             ;; Handle output file
                                                                                                                                             to set-up-output-file
                                                                                                                                             
                                                                                                                                             ;; Create output file
                                                                                                                                             ; First delete it if it already exists
                                                                                                                                             if (file-exists? output-filename)
                                                                                                                                             [ carefully [
                                                                                                                                                          file-close
                                                                                                                                                          file-delete output-filename ]
                                                                                                                                              [print error-message] ]
                                                                                                                                             file-open output-filename    ;; create the file
                                                                                                                                             
                                                                                                                                             ;; put in headers
                                                                                                                                             ; time
                                                                                                                                             file-type "time " 
                                                                                                                                             ; C related
                                                                                                                                             file-type "total_C " file-type "total-C-soil " file-type "tot-C-plantation " file-type "tot-C-forest " file-type "tot-C-bluebiom "
                                                                                                                                             ; Production related
                                                                                                                                             file-type "Logging " file-type "Plantations " file-type "Crops " file-type "Aquaculture " file-type "Fisheries " file-type "Tourism " file-type "Mining " file-type "Services "
                                                                                                                                             ; Ecological
                                                                                                                                             file-type "Fish " file-type "Mangroves " file-type "Biodiversity "
                                                                                                                                             ; Social and economic
                                                                                                                                             file-type "Employment " file-type "Indigenous_Pop " file-type "Worker_Pop " file-type "Indigenous_GDP " file-type "Worker_GDP "
                                                                                                                                             file-type "Num_TourOps " file-type "Num_Fishers " file-type "Num_Farmers " file-type "Num_FishFarmers " file-type "Num_Miners " 
                                                                                                                                             file-type "Num_Loggers " file-type "Num_Plantation_Workers " file-type "Num_Grocers " file-type "Community " file-type "Unemployed "
                                                                                                                                             file-type "Tot_Tourism " file-type "Tot_Fisheries " file-type "Tot_Crops " file-type "Tot_Pens " file-type "Tot_Mines " 
                                                                                                                                             file-type "Tot_Loggers " file-type "Tot_Plantations " file-type "Tot_services "
                                                                                                                                             ; Other indicators
                                                                                                                                             file-type "Tot-in-mig "
                                                                                                                                             file-type "Tot-out-mig "
                                                                                                                                             file-type "Avg_Aquacult_Cover "
                                                                                                                                             file-type "Avg_CPUE "
                                                                                                                                             file-type "Tot_Val_Catch "
                                                                                                                                             file-type "NonRenewables "
                                                                                                                                             file-type "ForegoneLogging "
                                                                                                                                             file-type "ForegoneFishing "
                                                                                                                                             ; Profit related
                                                                                                                                             file-type "ProfitLogging " file-type "ProfitPlantations " file-type "ProfitCrops " file-type "ProfitAquaculture " 
                                                                                                                                             file-type "ProfitFisheries " file-type "ProfitTourism " file-type "ProfitMining " file-type "ProfitServices "
                                                                                                                                             file-print "BlueEconC " 
                                                                                                                                             file-close
                                                                                                                                             
                                                                                                                                             end
                                                                                                                                             
                                                                                                                                             to set-up-log-file
                                                                                                                                             ;; Initialise log file
                                                                                                                                             if (file-exists? "log.txt")
                                                                                                                                             [ carefully [
                                                                                                                                                          file-close
                                                                                                                                                          file-delete output-filename ]
                                                                                                                                              [print error-message] ]
                                                                                                                                             file-open "log.txt"
                                                                                                                                             file-type "Log file for CORSA run " file-print date-and-time
                                                                                                                                             file-close
                                                                                                                                             
                                                                                                                                             end
                                                                                                                                             
                                                                                                                                             ;------------------------------------------------
                                                                                                                                             ;; Update output file - per cell write out ice state, biomass per group, catch and effort
                                                                                                                                             to write-output
                                                                                                                                             
                                                                                                                                             ; Write the value of corridor-width
                                                                                                                                             file-open output-filename
                                                                                                                                             
                                                                                                                                             ; Put in latest values
                                                                                                                                             file-type Year file-type " "
                                                                                                                                             ; C related
                                                                                                                                             file-type (total_C / (10 ^ 6)) file-type " " file-type (tot-C-soil / (10 ^ 6)) file-type " " file-type (tot-C-plantation  / (10 ^ 6)) file-type " " file-type (tot-C-forest  / (10 ^ 6))  file-type " " file-type (tot-C-bluebiom  / (10 ^ 6))
                                                                                                                                             ; Sector production
                                                                                                                                             file-type " " file-type matrix:get sector-prod 0 0 file-type " " file-type matrix:get sector-prod 1 0 file-type " " file-type matrix:get sector-prod 2 0 file-type " " file-type matrix:get sector-prod 3 0
                                                                                                                                             file-type " " file-type matrix:get sector-prod 7 0 file-type " " file-type matrix:get sector-prod 4 0 file-type " " file-type matrix:get sector-prod 5 0 file-type " " file-type matrix:get sector-prod 6 0
                                                                                                                                             ; Biomasses
                                                                                                                                             file-type " " file-type (sum [fish-biomass] of water-patches) / 1000000 file-type " " file-type tot_mangrove file-type " " file-type tot_biodiversity
                                                                                                                                             ; Social and economic
                                                                                                                                             file-type " " file-type (tot-rel-employment * ( tot-indigenous-population + tot-worker-population))
                                                                                                                                             file-type " " file-type tot-indigenous-population file-type " " file-type tot-worker-population 
                                                                                                                                             file-type " " file-type tot-indigenous-gdp-per-cap file-type " " file-type tot-worker-gdp-per-cap
                                                                                                                                             ; Population and labour force breakdown
                                                                                                                                             file-type " " file-type (sum [members] of tourops with [income > 0.0])
                                                                                                                                             file-type " " file-type (sum [members] of fishers with [income > 0.0])
                                                                                                                                             file-type " " file-type (sum [members] of farmers with [income > 0.0])
                                                                                                                                             file-type " " file-type (sum [members] of fishfarmers with [income > 0.0])
                                                                                                                                             file-type " " file-type (sum [members] of miners with [income > 0.0])
                                                                                                                                             file-type " " file-type (sum [members] of loggers with [income > 0.0]) 
                                                                                                                                             file-type " " file-type (sum [members] of plantworkers with [income > 0.0])
                                                                                                                                             file-type " " file-type (sum [members] of keepers with [income > 0.0]) 
                                                                                                                                             file-type " " file-type (sum [members] of community)
                                                                                                                                             file-type " " file-type (sum [members] of turtles with [income = 0.0]) 
                                                                                                                                             file-type " " file-type (sum [num-tourism] of patches)
                                                                                                                                             file-type " " file-type (sum [num-fisheries] of patches)
                                                                                                                                             file-type " " file-type (count patches with [forest-state = 1])
                                                                                                                                             file-type " " file-type (sum [num-pens] of patches)
                                                                                                                                             file-type " " file-type (sum [num-mining] of patches)
                                                                                                                                             file-type " " file-type (sum [num-forestry] of patches)
                                                                                                                                             file-type " " file-type (count patches with [forest-state = 4])
                                                                                                                                             file-type " " file-type (sum [num-other] of patches)  
                                                                                                                                             ; Other indicators
                                                                                                                                             file-type " " file-type (sum [in-migration] of settlements)
                                                                                                                                             file-type " " file-type (sum [out-migration] of settlements)
                                                                                                                                             file-type " " file-type (mean [aquacult-cover] of patches with [aquacult-cover > 0])
                                                                                                                                             file-type " " file-type (mean [cpue] of settlements with [fishing_village? = true])
                                                                                                                                             file-type " " file-type (sum [fishcatch] of water-patches)
                                                                                                                                             file-type " " file-type (sum [nonrenewable_resources] of patches)
                                                                                                                                             file-type " " file-type (sum [foregone-logging] of land-patches)
                                                                                                                                             file-type " " file-type (sum [foregone_effort] of water-patches)
                                                                                                                                             ; Profit related
                                                                                                                                             file-type " " file-type (sum [loggging-profit] of land-patches)
                                                                                                                                             file-type " " file-type (sum [plantation-profit] of land-patches)
                                                                                                                                             file-type " " file-type (sum [agricult_profit] of land-patches)
                                                                                                                                             file-type " " file-type (sum [aquacult-profit] of patches)
                                                                                                                                             file-type " " file-type (sum [catch-profit] of settlements) 
                                                                                                                                             file-type " " file-type ((sum [tourism-visits] of settlements) * visit-value)
                                                                                                                                             file-type " " file-type (sum [mining-profit] of patches)
                                                                                                                                             file-type " " file-type ((sum [service_output] of settlements) * service-value)
                                                                                                                                             file-type " " file-print tot_blueC-value
                                                                                                                                             
                                                                                                                                             ; CLose the file
                                                                                                                                             file-close
                                                                                                                                             end
