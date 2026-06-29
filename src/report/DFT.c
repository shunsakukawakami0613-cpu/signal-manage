#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>


void iDFT(double a[][2], int N, double b[][2])
{
    int i, j;
    double ans[2];
    double x;

    for(i = 0; i < N; ++i){
        ans[0] = 0;
        ans[1] = 0;
        for(j = 0; j < N; ++j){
            x = ((double)2 * M_PI * j * i) / N;
            ans[0] += (a[j][0] * cos(x)) - (a[j][1] * sin(x));
            ans[1] += (a[j][0] * sin(x)) + (a[j][1] * cos(x)); 
        }
        b[i][0] = ans[0] / N;
        b[i][1] = ans[1] / N;
    }

}

void DFT(double a[][2], int N, double b[][2])
{
    int i, j;
    double ans[2];
    double x;

    for(i = 0; i < N; ++i){
        ans[0] = 0;
        ans[1] = 0;
        for(j = 0; j < N; ++j){
            x = ((double)2 * M_PI * j * i) / N;
            ans[0] += (a[j][0] * cos(x)) + (a[j][1] * sin(x));
            ans[1] += (a[j][1] * cos(x)) - (a[j][0] * sin(x)); 
        }
        b[i][0] = ans[0];
        b[i][1] = ans[1];
    }

}

int main(void)
{
    // double n, Hz;
    int N;
    
    // printf("Hz = ");
    // scanf("%lf", &Hz);
    
    // printf("n = ");
    // scanf("%lf", &n);

    // N = (int)n * Hz;

    int i;
    double a[32768][2];
    double b[32768][2];

    // FILE* fp = fopen("FFT_a.txt", "r");
    for(i = 0; i < 32768; ++i){
        a[i][0] = 1;
        a[i][1] = 0;
    }
    // fclose(fp);

    double time1, time2;
    struct timeval tv1, tv2;

    FILE* fp = fopen("DFT_result.txt", "w");

    for(i = 2; i <= 32768; i = i * 2){
        gettimeofday(&tv1, NULL);
        time1 = tv1.tv_sec + (tv1.tv_usec / 1000000.0);
        // printf("%d.%d\n", tv1.tv_sec, tv1.tv_usec);
        // printf("%f\n", time1);
        
        DFT(a, i, b);

        gettimeofday(&tv2, NULL);
        time2 = tv2.tv_sec + (tv2.tv_usec / 1000000.0);
        // printf("%d.%d\n", tv2.tv_sec, tv2.tv_usec);
        // printf("%f\n", time2);

        printf("%d %f\n", i, time2 - time1);
        fprintf(fp, "%d %f\n", i, time2 - time1);
    }

    fclose(fp);

    // FILE* fp1 = fopen("DFT_result.txt", "w");
    // if(fp1 == NULL){
    //     return 1;
    // }
    // for(i = 0; i < N; ++i){
    //     fprintf(fp1, "%d %f %f\n", i, b[i][0], b[i][1]);
    // }
    // fclose(fp1);

    return 0;
}