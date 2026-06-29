#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>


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
  
  bool a[10000];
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
  for(i = 0; i <= n - 1; ++i){
    if(a[i] == 1){
      byn = byn + power(2, n - 1 - i);
    }
  }

  return byn;
}


void FFT_sort(double input[][2], int N, int tmp, int head)
{
    int i;
    double data[4096][2];
    for(i = 0; i < N; ++i){
      data[head + i][0] = input[head + reverse_bynary(i, tmp)][0];
      data[head + i][1] = input[head + reverse_bynary(i, tmp)][1];
    }

    for(i = 0; i < N; ++i){
      input[head + i][0] = data[head + i][0];
      input[head + i][1] = data[head + i][1];
    }
}

void turn(double a[][2], double b[], int i, int m, int N)
{
    double x;
    x = (double)(2 * M_PI * m) / N;
    b[0] = (a[i][0] * cos(x)) + (a[i][1] * sin(x));
    b[1] = (a[i][1] * cos(x)) - (a[i][0] * sin(x)); 
}


void batterfly(double input[][2], double output[][2], int N, int MAX_N, int head)
{
    int i, j;
    double tmp1[2];
    double tmp2[2];
    for(j = head; j < MAX_N + head; j += N){
      for(i = j; i < N / 2 + j; ++i){
        turn(input, tmp1, i + (N / 2), i, N);
        output[i][0] = input[i][0] + tmp1[0];
        output[i][1] = input[i][1] + tmp1[1];

        turn(input, tmp1, i + (N / 2), i + (N / 2), N);
        turn(input, tmp2, i, 0, N);
        output[i + (N / 2)][0] = tmp2[0] + tmp1[0];
        output[i + (N / 2)][1] = tmp2[1] + tmp1[1];
      }
    }
  }


void FFT(double input[][2], double output[][2], int count, int N, int head)
{
  int i, j;
  
  double input_sort[4096][2];
  
  FFT_sort(input, N, count, head);
  
  for(i = 1; i <= count; ++i){
    
    batterfly(input, output, pow(2, i), N, head);
    
    for(j = 0; j < N; ++j){
      input[j][0] = output[j][0];
      input[j][1] = output[j][1];
    }
    
  }
}


int show


int main(void)
{
  int Hz, N;
  double n;
  printf("Hz = ");
  scanf("%d", &Hz);
  printf("n = ");
  scanf("%lf", &n);
  N = (int)Hz * n;
  
  int i;
  double input[4096][2];
  double output[4096][2];
  
  FILE* fp = fopen("FFT_a.txt", "r");
  if(fp == NULL){
    printf("can't find file\n");
    return 0;
  }
  
  for(i = 0; i < N; ++i){
    fscanf(fp, "%lf", &input[i][0]);
    input[i][1] = 0.0;
  }
  fclose(fp);
  
  int tmp = 1, count = 0;
  while(tmp < 256){
    tmp = tmp * 2;
    ++count;
  }
  
  // printf("count = %d\n", count);
  // printf("N = %d\n", N);
  
  
  for(i = 0; i < N; i += 256){
    FFT(input, output, count, 256, i);
  }
    
    FILE* fp1 = fopen("STFT_a_amswer.txt", "w");
    if(fp1 == NULL){
      printf("can't find file\n");
      return 0;
    }

    for(int j = 0; j < N; ++j){
        fprintf(fp1, " %d %d %f %f\n", j / 256, j % 256, output[j][0], output[j][1]);
    }
      
    fclose(fp1);

  for(int i = 0; i < N; i += 256){
    
    int max_A = 0;
    int max = 0;
    int A;
    for(int j = i; j < (256 / 2) + i; ++j){
        A = output[j][0] * output[j][0] + output[j][1] * output[j][1];
        if(max_A < A){
            max_A = A;
            max = j % 256;
        }
    }
    printf("%f\n", max * ((double)Hz / N));
  }

    return 0;
}