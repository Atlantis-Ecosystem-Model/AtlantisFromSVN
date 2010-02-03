void DetritalSilicaROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux,
		FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo);
void RefractoryDetritusROC(MSEBoxModel *bm, FILE *llogfp, int processType, FPTYPE *localWCTracers, FPTYPE *localSEDTracers, FPTYPE *localEPITracers,
		FPTYPE *localWCFlux, FPTYPE *localSEDFlux, FPTYPE *localEPIFlux,
		FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo);
void LabileDetritusROC(MSEBoxModel *bm, FILE *llogfp, int processType, FPTYPE *localWCTracers, FPTYPE *localSEDTracers,
		FPTYPE *localEPITracers, FPTYPE *localWCFlux, FPTYPE *localSEDFlux,
		FPTYPE *localEPIFlux,
		FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo);
void CarrionROC(MSEBoxModel *bm, FILE *llogfp, int processType, FPTYPE *localWCTracers, FPTYPE *localSEDTracers,
		FPTYPE *localEPITracers, FPTYPE *localWCFlux, FPTYPE *localSEDFlux,
		FPTYPE *localEPIFlux,
		FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo);

void AmmoniumROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers,
		FPTYPE *localEPITracers, FPTYPE *localWCFlux, FPTYPE *localSEDFlux,
		FPTYPE *localEPIFlux,
		FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo);
void NitrateROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers,
		FPTYPE *localEPITracers, FPTYPE *localWCFlux, FPTYPE *localSEDFlux,
		FPTYPE *localEPIFlux,
		FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo);
void MicronutrientROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers,
		FPTYPE *localEPITracers, FPTYPE *localWCFlux, FPTYPE *localSEDFlux,
		FPTYPE *localEPIFlux,
		FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo);
void DONROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers,
		FPTYPE *localEPITracers, FPTYPE *localWCFlux, FPTYPE *localSEDFlux,
		FPTYPE *localEPIFlux,
		FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo);
void OxygenROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers,
		FPTYPE *localEPITracers, FPTYPE *localWCFlux, FPTYPE *localSEDFlux,
		FPTYPE *localEPIFlux,
		FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo);
void DissolvedSilicaROC(MSEBoxModel *bm, FILE *llogfp, int processType, int index, FPTYPE *localWCTracers, FPTYPE *localSEDTracers,
		FPTYPE *localEPITracers, FPTYPE *localWCFlux, FPTYPE *localSEDFlux,
		FPTYPE *localEPIFlux,
		FPTYPE ***DebugInfo, FPTYPE ***DebugFluxInfo);
