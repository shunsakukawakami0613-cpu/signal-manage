#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>


int power(int a, int b)
{
  int res = 1;
  for ( int i = 0; i < b; ++i) res *= a;
  return res;
}


int reverse_bynary(int num, int n){
  
  if(num == 0){
    return 0;
  }
  
  bool a[1000];
  int i;
  for(i = 0; i < n; ++i)  {
    a[i] = 0;
  }
  int size = 0;
  
  while(num != 1){
    a[size] = num % 2;
    num = num / 2;
    ++size;
  }
  a[size] = 1;
  
  int byn = 0;
  for(i = 0; i < size + 1; ++i){
    if(a[i] == 1){
      byn = byn + power(2, size - i);
    }
  }

  return byn;
}


void FFT_sort(double input[][2], int N, int tmp)
{
    int i;
    double data[32768][2];
    for(i = 0; i < N; ++i){
      data[i][0] = input[reverse_bynary(i, tmp)][0];
      data[i][1] = input[reverse_bynary(i, tmp)][1];
    }

    for(i = 0; i < N; ++i){
      input[i][0] = data[i][0];
      input[i][1] = data[i][1];
    }
}

void turn(double a[][2], double b[], int i, int m, int N)
{
    double x;
    x = (double)(2 * M_PI * m) / N;
    b[0] = (a[i][0] * cos(x)) + (a[i][1] * sin(x));
    b[1] = (a[i][1] * cos(x)) - (a[i][0] * sin(x)); 
}


void batterfly(double input[][2], double output[][2], int N, int MAX_N)
{
    int i, j;
    double tmp1[2];
    double tmp2[2];
    for(j = 0; j < MAX_N; j += N){
      for(i = j; i < (N / 2) + j; ++i){
        turn(input, tmp1, i + (N / 2), i % N, N);
        output[i][0] = input[i][0] + tmp1[0];
        output[i][1] = input[i][1] + tmp1[1];

        turn(input, tmp1, i + (N / 2), i % N + (N / 2), N);
        turn(input, tmp2, i, 0, N);
        output[i + (N / 2)][0] = tmp2[0] + tmp1[0];
        output[i + (N / 2)][1] = tmp2[1] + tmp1[1];
      }
    }
  }


void FFT(double input[][2], double output[][2], int count, int N)
{
  int i, j;

  // FFT_sort(input, N, count);
  
  for(i = 1; i <= count; ++i){
  
    batterfly(input, output, pow(2, i), N);

    for(j = 0; j < N; ++j){
      input[j][0] = output[j][0];
      input[j][1] = output[j][1];
    }

  }
}


int main(void)
{
    // int Hz, N;
    // double n;
    // printf("Hz = ");
    // scanf("%d", &Hz);
    // printf("n = ");
    // scanf("%lf", &n);
    // N = (int)Hz * n;

    int i;
    double input[32768][2];
    double output[32768][2];

    // FILE* fp = fopen("FFT_a.txt", "r");
    // if(fp == NULL){
    //   printf("can't find file\n");
    //   return 0;
    // }

    for(i = 0; i < 32768; ++i){
        input[i][0] = 0.0;
        input[i][1] = 0.0;
    }
    // fclose(fp);

    
    // printf("count = %d\n", count);
    // printf("N = %d\n", N);
    
    double time1, time2;
    struct timeval tv1, tv2;
    
    FILE* fp = fopen("FFT_result2.txt", "w");
    
    for(i = 2; i <= 32768; i = i * 2){
        int tmp = 1, count = 0;
        while(tmp < i){
            tmp = tmp * 2;
            ++count;
        }

        gettimeofday(&tv1, NULL);
        time1 = tv1.tv_sec + (tv1.tv_usec / 1000000.0);
        // printf("%d.%d\n", tv1.tv_sec, tv1.tv_usec);
        // printf("%f\n", time1);
      
        FFT(input, output, count, i);

        gettimeofday(&tv2, NULL);
        time2 = tv2.tv_sec + (tv2.tv_usec / 1000000.0);
        // printf("%d.%d\n", tv2.tv_sec, tv2.tv_usec);
        // printf("%f\n", time2);

        printf("%d %f\n", i, time2 - time1);
        fprintf(fp, "%d %f\n", i, time2 - time1);
    }

    fclose(fp);

    // FILE* fp1 = fopen("FFT_a_amswer.txt", "w");
    // if(fp1 == NULL){
    //   printf("can't find file\n");
    //   return 0;
    // }

    // for(int j = 0; j < N; ++j){
    //     fprintf(fp1, "%d %f %f\n", j, output[j][0], output[j][1]);
    // }
      
    // fclose(fp1);

    return 0;
}