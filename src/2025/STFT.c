#include <stdio.h>
#include <stdlib.h>
#include <math.h>



void DFT(double a[][2], int N, double b[][2], int head)
{
    int i, j;
    double ans[2];
    double x;

    for(i = head; i < N + head; ++i){
        ans[0] = 0;
        ans[1] = 0;
        for(j = head; j < N + head; ++j){
            x = ((double)2 * M_PI * (j % 2048) * (i % 2048)) / N;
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

    N = (int)n * Hz;

    int i, j;
    double a[4096][2];
    double b[4096][2];
    int tmp;
    int max;
    int max_A;

    FILE* fp = fopen("signal4.txt", "r");
    
    for(j = 0; j < 512; ++j){
        for(i = 0; i < 2048; ++i){
            fscanf(fp, "%lf", &a[i][0]);
            a[i][1] = 0;
        }
        
        // for(i = 0; i < N; i += 512){
            DFT(a, 2048, b, 0);
            // }
    
        //     FILE* fp1 = fopen("STFT_result.txt", "w");
        //     if(fp1 == NULL){
        //         return 1;
        //     }
        // for(i = 0; i < 2048; ++i){
        //     fprintf(fp1, "%d %f %f\n", i, b[i][0], b[i][1]);
        // }
        // fclose(fp1);
    
        
        max_A = 0;
        max = 0;
        for(int i = 180; i < 220; ++i){
            
        int A;
        // for(int j = i; j < (2048 / 2) + i; ++j){
            A = b[i][0] * b[i][0] + b[i][1] * b[i][1];
            if(max_A < A){
                max_A = A;
                max = i;
            
                // printf("\n");
            }
        }
        printf("%f\n", max * ((double)Hz / 2048));
}
fclose(fp);
    
        // for(i = 0; i < 2048; ++i){
        //     fscanf(fp, "%lf", &a[i][0]);
        // }


    return 0;
}