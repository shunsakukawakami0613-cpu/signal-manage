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

int sum_power(double a[][2], int k, int l, int N, int Hz)
{
    int i, sum = 0;
    for(i = k * ((double)Hz / N); i <= l * ((double)Hz / N); ++i){
        sum += a[i][0] * a[i][0] + a[i][1] * a[i][1];
    }
    return sum;
}

int main(void)
{
    int n, N, Hz;

    printf("Hz = ");
    scanf("%d", &Hz);

    printf("n = ");
    scanf("%d", &n);

    N = n * Hz;

    int i;
    double a[4096][2];
    double b[4096][2];
    double c[4096][2];

    FILE* fp = fopen("DFT_c.txt", "r");
    for(i = 0; i < N; ++i){
        fscanf(fp, "%lf", &a[i][0]);
        a[i][1] = 0;
    }
    fclose(fp);

    DFT(a, N, b);
    
    int max = 0, tmp;
    
    int a1 = 2;
    int a2 = 4;
    int b1 = 15;
    int b2 = 17;
    int c1 = 61;
    int c2 = 63;
    
    
    if(max < sum_power(b, a1, a2, N, Hz)){
        max = sum_power(b, a1, a2, N, Hz);
        tmp = 1;
    }

    if(max < sum_power(b, b1, b2, N, Hz)){
        max = sum_power(b, b1, b2, N, Hz);
        tmp = 2;
    }

    if(max < sum_power(b, c1, c2, N, Hz)){
        max = sum_power(b, c1, c2, N, Hz);
        tmp = 3;
    }

    switch(tmp){
        case 1:
            printf("%d ~ %d", a1, a2);
            break;
        
        case 2:
            printf("%d ~ %d", b1, b2);
            break;
    
        case 3:
            printf("%d ~ %d", c1, c2);
            break;
    }
    
    return 0;
}