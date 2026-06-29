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

int main(void)
{
    int i, j, N;
    double a[4096];
    double b[4096];
    printf("N = ");
    scanf("%d", &N);
    for(i = 0; i < N; ++i){
        scanf("%lf", &a[i]);    
    }

    for(i = 0; i < N ; ++i){
        b[i] = DCT(a, N, i);
    }

    for(i = 0; i < N; ++i){
        printf("%f\n", b[i]);
    }

    return 0;
}