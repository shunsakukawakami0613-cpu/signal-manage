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

int main(void)
{
    double n, Hz;
    int N;
    
    printf("Hz = ");
    scanf("%lf", &Hz);
    
    printf("n = ");
    scanf("%lf", &n);

    N = n * Hz;

    int i;
    double a[4096][2];
    double b[4096][2];

    FILE* fp = fopen("Signal3.txt", "r");
    for(i = 0; i < N; ++i){
        fscanf(fp, "%lf", &a[i][0]);
        a[i][1] = 0;
    }
    fclose(fp);

    DFT(a, N, b);

    int max_A = 0;
    int max = 0;
    int s_max_A = 0;
    int s_max = 0;
    int A;
    int tmp;
    for(i = 0; i < (N / 2); ++i){
        A = b[i][0] * b[i][0] + b[i][1] * b[i][1];
        if(s_max_A < A){
            s_max_A = A;
            s_max = i;
        }
        if(max_A < s_max_A){
            tmp = max_A;
            max_A = s_max_A;
            s_max_A = tmp;
            tmp = max;
            max = s_max;
            s_max = tmp;
        }
    }

    FILE* fp1 = fopen("show_Hz_result.txt", "w");
    if(fp1 == NULL){
        return 1;
    }
    for(i = 0; i < N; ++i){
        fprintf(fp1, "%d %f %f\n", i, b[i][0], b[i][1]);
    }
    fclose(fp1);

    printf("%f\n", max * ((double)Hz / N));
    printf("%f\n", s_max * ((double)Hz / N));

    return 0;
}