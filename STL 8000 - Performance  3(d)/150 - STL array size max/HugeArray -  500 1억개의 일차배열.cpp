#include <stdio.h>
#include <time.h>
#define  N  300000000  // 1억 개의 일차원 배열
#define  M  100000000  // 1억 개의 일차원 배열  double의 경우 2억에서 오류가 발생.

static float  farr[ N ];
static double darr[ M ];

int main(void) {
    clock_t start, end;
    double elapsed;
    float fsum = 0.0f;

    start = clock();
        for (int i = 0; i < N ; i++) {
            farr[i] = (float)i * (i+2) ;
        }
        for (int i = 0; i < N; i++) {
            fsum += farr[i];
        }
    end = clock();
    elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\n> farr[N] 시간: %.6f 초", elapsed);
    printf("\n> farr[N] sum = %.5g", fsum);

    fsum = 0.0 ;
    start = clock();
        for (int i = 0; i < M ; i++) {
            darr[i] = (float)i * (i+2) ;
        }

        for (int i = 0; i < M; i++) {
            fsum += darr[i];
        }
    end = clock();

    elapsed = (double)(end - start) / CLOCKS_PER_SEC;


    printf("\n> darr[M]: %.6f 초", elapsed);
    printf("\n> darr[M] sum = %.5g", fsum);

    return 0;

} // end of main( )
