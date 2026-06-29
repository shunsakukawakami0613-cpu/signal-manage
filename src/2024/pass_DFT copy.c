#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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

void highpass(double a[][2], int N, int k)
{
    int i, j;
    for(i = 0; i < k; ++i){
        a[i][0] = 0;
        a[i][1] = 0;
    }
    for(i = N - k + 1; i < N; ++i){
        a[i][0] = 0;
        a[i][1] = 0;
    }
    return;
}

void lowpass(double a[][2], int N, int k)
{
    int i, j;
    for(i = k + 1; i < N - k; ++i){
        a[i][0] = 0;
        a[i][1] = 0;
    }
}

int main(void)
{
    int n, N, Hz;

    printf("Hz = ");
    scanf("%d", &Hz);

    printf("n = ");
    scanf("%d", &n);

    N = n * Hz;

    int i, j;
    double a[4096][2];
    double b[4096][2];
    double c[4096][2];

    FILE* fp = fopen("signal4.txt", "r");
    for(i = 0; i < N; ++i){
        fscanf(fp, "%lf", &a[i][0]);
        a[i][1] = 0;
    }
    fclose(fp);

    DFT(a, N, b);
    
    for(i = 0; i < N; ++i){
        a[i][1] = b[i][1];
        a[i][0] = b[i][0];
    }
    
    highpass(a, N, (double)45 * N / Hz);


    lowpass(b, N, (double)20 * N / Hz);

    
    for(i = 0; i < N; ++i){
        b[i][1] += a[i][1];
        b[i][0] += a[i][0];
    }
    
    iDFT(b, N, c);
    
    FILE* fp1 = fopen("pass_DFT_result.txt", "w");
    if(fp1 == NULL){
        return 1;
    }

    // for(i = 0; i < N; ++i){
    //     printf("%d %f %f\n", i, a[i][0], a[i][1]);
    // }
    // for(i = 0; i < N; ++i){
    //     printf("%d %f %f\n", i, b[i][0], b[i][1]);
    // }
    for(i = 0; i < N; ++i){
        fprintf(fp1, "%d %f %f\n", i, c[i][0], c[i][1]);
    }
    fclose(fp1);

    return 0;
}