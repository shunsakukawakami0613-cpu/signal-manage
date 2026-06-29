#include <stdio.h>
#include <stdlib.h>
#include <math.h>


void DFT_x(double a[][100][2], int N, double b[][100][2], int y)
{
    int i, j;
    double ans[2];
    double t;

    for(i = 0; i < N; ++i){
        ans[0] = 0;
        ans[1] = 0;
        for(j = 0; j < N; ++j){
            t = ((double)2 * M_PI * j * i) / N;
            ans[0] += (a[y][j][0] * cos(t)) + (a[y][j][1] * sin(t));
            ans[1] += (a[y][j][1] * cos(t)) - (a[y][j][0] * sin(t)); 
        }
        b[y][i][0] = ans[0];
        b[y][i][1] = ans[1];
    }
}


void DFT_y(double a[][100][2], int N, double b[][100][2], int x)
{
    int i, j;
    double ans[2];
    double t;

    for(i = 0; i < N; ++i){
        ans[0] = 0;
        ans[1] = 0;
        for(j = 0; j < N; ++j){
            t = ((double)2 * M_PI * j * i) / N;
            ans[0] += (a[j][x][0] * cos(t)) + (a[j][x][1] * sin(t));
            ans[1] += (a[j][x][1] * cos(t)) - (a[j][x][0] * sin(t)); 
        }
        b[i][x][0] = ans[0];
        b[i][x][1] = ans[1];
    }
}



int main(void)
{
    int x, y;

    printf("x = ");
    scanf("%d", &x);

    printf("y = ");
    scanf("%d", &y);


    int i, j;
    double a[100][100][2];
    double b[100][100][2];
    double c[100][100][2];

    FILE* fp = fopen("signal2.txt", "r");
    for(i = 0; i < y; ++i){
        for(j = 0; j < x; ++j){
            // printf("[%d][%d] = ", i, j);
            fscanf(fp, "%lf", &a[i][j][0]);
            a[i][j][1] = 0;
        }
    }

    for(i = 0; i < y; ++i){
        DFT_x(a, x, b, i);
    }

    for(i = 0; i < x; ++i){
        DFT_y(b, y, c, i);
    }

    printf("\n");

    for(i = 0; i < y; ++i){
        for(j = 0; j < x; ++j){
            printf("%f %f | ", c[i][j][0], c[i][j][1]);
        }
        printf("\n");
    }

    return 0;
}