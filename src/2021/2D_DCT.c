#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double DCT_x(double a[][100], int N, int k, int y)
{
    int i;
    double ans = 0;
    for(i = 0; i < N; ++i){
        ans += a[y][i] * cos(((double)(2 * i + 1) * k * M_PI) / ((double)2 * N));
    }

    return ans;
}

double DCT_y(double a[][100], int N, int k, int x)
{
    int i;
    double ans = 0;
    for(i = 0; i < N; ++i){
        ans += a[i][x] * cos(((double)(2 * i + 1) * k * M_PI) / ((double)2 * N));
    }

    return ans;
}


int main(void)
{
    int i, j, N = 100;

    double a[100][100];
    double b[100][100];
    double c[100][100];

    int x,y;

    printf("x = ");
    scanf("%d", &x);
    printf("y = ");
    scanf("%d", &y);

    FILE* fp = fopen("signal2.txt", "r");
    for(i = 0; i < y; ++i){
        for(j = 0; j < x; ++j){
            // printf("[%d][%d] = ", i, j);
            fscanf(fp, "%lf", &a[i][j]);
        }
    }

    for(i = 0; i < y; ++i){
        for(j = 0; j < x; ++j){
            b[i][j] = DCT_x(a, x, j, i);
        }
    }

    for(i = 0; i < x; ++i){
        for(j = 0; j < y; ++j){
            c[j][i] = DCT_y(b, y, i, j);
        }
    }

    printf("\n");

    for(j = 0; j < x; ++j){
        for(i = 0; i < y; ++i){
            printf("%lf | ",c[i][j]);
        }
        printf("\n");
    }

    return 0;
}