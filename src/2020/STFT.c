#include <stdio.h>
#include <stdlib.h>
#include <math.h>



void DFT(double a[][2], int N, double b[][2], int head, int X)
{
    int i, j;
    double ans[2];
    double x;

    for(i = head; i < N + head; ++i){
        ans[0] = 0;
        ans[1] = 0;
        for(j = head; j < N + head; ++j){
            x = ((double)2 * M_PI * (j % X) * (i % X)) / N;
            ans[0] += (a[j][0] * cos(x)) + (a[j][1] * sin(x));
            ans[1] += (a[j][1] * cos(x)) - (a[j][0] * sin(x)); 
        }
        b[i][0] = ans[0];
        b[i][1] = ans[1];
    }

}

int main(void)
{
    int X = 512;
    double n, Hz;
    int N;
    
    printf("Hz = ");
    scanf("%lf", &Hz);
    
    printf("n = ");
    scanf("%lf", &n);

    N = (int)n * Hz;

    int i;
    double a[20480][2];
    double b[20480][2];

    FILE* fp = fopen("signal5a.txt", "r");
    for(i = 0; i < N; ++i){
        fscanf(fp, "%lf", &a[i][0]);
        a[i][1] = 0;
    }
    fclose(fp);

    for(i = 0; i < N; i += X){
        DFT(a, X, b, i, X);
    }

    FILE* fp1 = fopen("STFT_result.txt", "w");
    if(fp1 == NULL){
        return 1;
    }
    for(i = 0; i < N; ++i){
        fprintf(fp1, "%d %f %f\n", i, b[i][0], b[i][1]);
    }
    fclose(fp1);


    for(int i = 0; i < N; i += X){
    
    int max_A = 0;
    int max = 0;
    int A;
    for(int j = i; j < (X / 2) + i; ++j){
        A = b[j][0] * b[j][0] + b[j][1] * b[j][1];
        if(max_A < A){
            max_A = A;
            max = j % X;
        }
    }
    printf("%f\n", max * ((double)Hz / X));
  }


    return 0;
}