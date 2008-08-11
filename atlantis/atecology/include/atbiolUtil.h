int getCurrentStockID(MSEBoxModel *bm, int sp, int boxNumber, int relk);

void setInitalVertVectors(MSEBoxModel *bm);

void buildTracerArray(MSEBoxModel *bm);
void buildDdiagnamelist(MSEBoxModel *bm);
void allocateDiagArrays(MSEBoxModel *bm);
void InitInvertProperties(MSEBoxModel *bm, int guild);
