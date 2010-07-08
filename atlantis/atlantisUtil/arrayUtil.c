/**
 * \file
 * \brief Array utility functions. These functions output, initialise and allocate
 * arrays.
 *
 * \ingroup atUtil
 *
 *
 *	Revisions:
 *	Changed the fprintf statements to use 20 dp precision.
 *
 */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atlantisboxmodel.h>

void output1DArray(FILE *fp, FPTYPE *array, int dim1, char *name)
{
	int param;

	for(param = 0; param < dim1; param++)
	{
		fprintf(fp, "%s %d %.15e\n",
			name,
			param,
			array[param]);
	}
}

void output1DArrayInt(FILE *fp, int *array, int dim1, char *name)
{
	int param;

	for(param = 0; param < dim1; param++)
	{
		fprintf(fp, "%s %d %d\n",
			name,
			param,
			array[param]);
	}
}

void output2DArray(FILE *fp, FPTYPE **array, int dim1, int dim2, char *name)
{
	int i, param;

	for(i=0; i<dim2; i++){
		for(param = 0; param < dim1; param++)
		{
			fprintf(fp, "%s %d %d %.15e\n",

				name,
				i,
				param,
				array[i][param]);
		}
	}
}

void output2DArrayInt(FILE *fp, int **array, int dim1, int dim2, char *name)
{
	int i, param;

	for(i=0; i<dim2; i++){
		for(param = 0; param < dim1; param++)
		{
			fprintf(fp, "%s %d %d %d\n",
				name,
				i,
				param,
				array[i][param]);
		}
	}
}

//bm->TACamt = (FPTYPE ***)alloc3d(2, nfleets, nfishedtacsp);
void output3DArray(FILE *fp, FPTYPE ***array, int dim1, int dim2, int dim3, char *name)
{
	int index, param, i;

	for(index = 0; index < dim3; index++){
		for(i=0; i<dim2; i++){
			for(param = 0; param < dim1; param++)
			{
				fprintf(fp, "%s %d %d %d %.15e\n",
					name,
					index,
					i,
					param,
					array[index][i][param]);
			}
		}
	}
}

void output3DArrayInt(FILE *fp, int ***array, int dim1, int dim2, int dim3, char *name)
{
	int index, param, i;

	for(index = 0; index < dim3; index++){
		for(i=0; i<dim2; i++){
			for(param = 0; param < dim1; param++)
			{
				fprintf(fp, "%s %d %d %d %d\n",
					name,
					index,
					i,
					param,
					array[index][i][param]);
			}
		}
	}
}

void output4DArray(FILE *fp, FPTYPE ****array, int dim1, int dim2, int dim3, int dim4, char *name)
{
	int index, param, i, j;

	for(j = 0; j < dim4; j++)
	{
		for(index = 0; index < dim3; index++){
			for(i=0; i<dim2; i++){
				for(param = 0; param < dim1; param++)
				{
					fprintf(fp, "%s %d %d %d %d %.15e\n",
						name,
						j,
						index,
						i,
						param,
						array[j][index][i][param]);
				}
			}
		}
	}
}

void output5DArray(FILE *fp, FPTYPE *****array, int dim1, int dim2, int dim3, int dim4, int dim5, char *name)
{
	int index, param, i, j, h;

	for(h = 0; h < dim5; h++)
	{
	for(j = 0; j < dim4; j++)
	{
		for(index = 0; index < dim3; index++){
			for(i=0; i<dim2; i++){
				for(param = 0; param < dim1; param++)
				{
					fprintf(fp, "%s %d %d %d %d %d %.15e\n",
						name,
						h,
						j,
						index,
						i,
						param,
						array[h][j][index][i][param]);
				}
			}
		}
	}
	}
}

void Init5DArrayDouble(FPTYPE *****array, int dim1, int dim2, int dim3, int dim4, int dim5, FPTYPE value)
{
	int i, j, k, l, m;

	for(i = 0; i < dim1; i++){
		for(j = 0; j < dim2; j++){
			for(k = 0; k < dim3; k++){
				for(l = 0; l < dim4; l++){
					for(m= 0; m < dim5; m++){
						array[i][j][k][l][m] = value;
					}
				}
			}
		}
	}
}

void Init4DArrayDouble(FPTYPE ****array, int dim1, int dim2, int dim3, int dim4, FPTYPE value)
{
	int i, j, k, l;

	for(i = 0; i < dim1; i++){
		for(j = 0; j < dim2; j++){
			for(k = 0; k < dim3; k++){
				for(l = 0; l < dim4; l++){
					array[i][j][k][l] = value;
				}
			}
		}
	}
}

void Init3DArrayDouble(FPTYPE ***array, int dim1, int dim2, int dim3,  FPTYPE value)
{
	int i,j, k;

	for(i = 0; i < dim1; i++){
		for(j = 0; j < dim2; j++){
			for(k = 0; k < dim3; k++){
				array[i][j][k] = value;
			}
		}
	}
}

void Init2DArrayDouble(FPTYPE **array, int dim1, int dim2,  FPTYPE value)
{
	int i, j;

	for(i = 0; i < dim1; i++){
		for(j = 0; j < dim2; j++){
			array[i][j]= value;
		}
	}
}

void Init1DArrayDouble(FPTYPE *array, int dim1, FPTYPE value)
{
	int i;

	for(i = 0; i < dim1; i++){
		array[i]= value;
	}
}

FPTYPE ***AllocInit3DArrayDouble(int dim1, int dim2, int dim3, FPTYPE value)
{
	FPTYPE ***array;

	array = (FPTYPE ***)alloc3d(dim1, dim2, dim3);
	Init3DArrayDouble(array, dim3, dim2, dim1, value);

	return array;
}

FPTYPE **AllocInit2DArrayDouble(int dim1, int dim2,  FPTYPE value)
{
	FPTYPE **array;

	array = (FPTYPE **)alloc2d(dim1, dim2);
	Init2DArrayDouble(array, dim2, dim1, value);

	return array;
}

FPTYPE ****AllocInit4DArrayDouble(int dim1, int dim2, int dim3, int dim4, FPTYPE value)
{
	FPTYPE ****array;

	array = (FPTYPE ****)alloc4d(dim1, dim2, dim3, dim4);
	Init4DArrayDouble(array, dim4, dim3, dim2, dim1, value);

	return array;
}
FPTYPE *****AllocInit5DArrayDouble(int dim1, int dim2, int dim3, int dim4, int dim5, FPTYPE value)
{
	FPTYPE *****array;
	array = (FPTYPE *****)d_alloc5d(dim1, dim2, dim3, dim4, dim5);
	Init5DArrayDouble(array, dim5, dim4, dim3, dim2, dim1, value);
	return array;
}
FPTYPE *AllocInit1DArrayDouble(int dim1, FPTYPE value)
{
	FPTYPE *array;

	array = (FPTYPE *)alloc1d(dim1);
	Init1DArrayDouble(array, dim1, value);

	return array;
}


void Init5DArrayInt(int *****array, int dim1, int dim2, int dim3, int dim4, int dim5, int value)
{
	int i, j, k, l, m;

	for(i = 0; i < dim1; i++){
		for(j = 0; j < dim2; j++){
			for(k = 0; k < dim3; k++){
				for(l = 0; l < dim4; l++){
					for(m= 0; m < dim5; m++){
						array[i][j][k][l][m] = value;
					}
				}
			}
		}
	}
}

void Init4DArrayInt(int ****array, int dim1, int dim2, int dim3, int dim4, int value)
{
	int i, j, k, l;

	for(i = 0; i < dim1; i++){
		for(j = 0; j < dim2; j++){
			for(k = 0; k < dim3; k++){
				for(l = 0; l < dim4; l++){
					array[i][j][k][l] = value;
				}
			}
		}
	}
}

void Init3DArrayInt(int ***array, int dim1, int dim2, int dim3,  int value)
{
	int i, j, k;

	for(i = 0; i < dim1; i++){
		for(j = 0; j < dim2; j++){
			for(k = 0; k < dim3; k++){
				array[i][j][k]= value;
			}
		}
	}
}

void Init2DArrayInt(int **array, int dim1, int dim2,  int value)
{
	int i, j;

	for(i = 0; i < dim1; i++){
		for(j = 0; j < dim2; j++){
			array[i][j]= value;
		}
	}
}

void Init1DArrayInt(int *array, int dim1, int value)
{
	int i;

	for(i = 0; i < dim1; i++){
		array[i]= value;
	}
}

int ***AllocInit3DArrayInt(int dim1, int dim2, int dim3, int value)
{
	int ***array;

	array = (int ***)alloc3d(dim1, dim2, dim3);
	if(array == NULL)
		quit("AllocInit3DArrayInt: Could not allocate array\n");
	Init3DArrayInt(array, dim3, dim2, dim1, value);

	return array;
}

int **AllocInit2DArrayInt(int dim1, int dim2,  int value)
{
	int **array;

	array = (int **)alloc2d(dim1, dim2);
	Init2DArrayInt(array, dim2, dim1, value);

	return array;
}

int ****AllocInit4DArrayInt(int dim1, int dim2, int dim3, int dim4, int value)
{
	int ****array;

	array = (int ****)alloc4d(dim1, dim2, dim3, dim4);
	Init4DArrayInt(array, dim4, dim3, dim2, dim1, value);

	return array;
}
int *****AllocInit5DArrayInt(int dim1, int dim2, int dim3, int dim4, int dim5, int value)
{
	int *****array;

	array = (int *****)d_alloc5d(dim1, dim2, dim3, dim4, dim5);
	Init5DArrayInt(array, dim5, dim4, dim3, dim2, dim1, value);

	return array;
}
int *AllocInit1DArrayInt(int dim1, int value)
{
	int *array;

	array = (int *)alloc1d(dim1);
	Init1DArrayInt(array, dim1, value);

	return array;
}
