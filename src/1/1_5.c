#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double DCT(double *a, int N, int k)
{
    int i;
    double ans = 0;
    for(i = 0; i < N; ++i){
        ans += a[i] * cos(((double)(2 * i + 1) * k * M_PI) / ((double)2 * N));
    }

    return ans;
}

double iDCT(double *a, int N, int k)
{
    int i;
    double sigma = 0, ans = 0;
    for(i = 1; i < N; ++i){
        sigma += a[i] * cos(((double)(2 * k + 1) * i * M_PI) / ((double)2 * N));
    }

    ans = ((double)2 / N) * (((double)a[0] / 2) + sigma);

    return ans;
}

void quantization(double *a, int N)
{
    int i;
    for(i = 0; i < N; ++i){
        a[i] = floor(a[i] / 20.0 + 0.5) * 20;
    }
}

int main(void)
{
    int i, j, N = 100;
    double a[4096];
    double b[4096];
    double c[4096];

    FILE* fp1 = fopen("DCT_a.txt", "r");
    if(fp1 ==NULL){
        printf("can't find file");
        return 0;
    }
    for(i = 0; i < N; ++i){
        fscanf(fp1, "%lf", &a[i]);    
    }
    fclose(fp1);

    for(i = 0; i < N ; ++i){
        b[i] = DCT(a, N, i);
    }

    
    quantization(b, N);

    for(i = 0; i < N ; ++i){
        c[i] = iDCT(b, N, i);
    }

    FILE *fp;
    fp = fopen("1_5_result.txt", "w");

    for(i = 0; i < N; ++i){
        fprintf(fp, "%d, %f\n", i, c[i]);
    }

    fclose(fp);

    return 0;
}