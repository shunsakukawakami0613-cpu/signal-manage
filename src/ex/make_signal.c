#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(void)
{
    int i, j;
    FILE* fp = fopen("maked_signal.txt", "w");

    for(i = 0; i < 127; ++i){
        if(i < 64){
            fprintf(fp, "-1\n");
        }else{
            fprintf(fp, "1\n");
        }

    }

    for(i = 0; i < 4096; ++i){
        for(j = 0; j < 4096; ++j){
            fprintf("%f ", sin())
        }
        printf("\n");
    }

    fclose(fp);
}