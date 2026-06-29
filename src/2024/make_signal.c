#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(void)
{
    int i;
    FILE* fp = fopen("maked_signal.txt", "w");

    for(i = 0; i < 240; ++i){
        // if(i < 64){
            fprintf(fp, "%f\n", 2 * sin(160 * M_PI * i));
        // }else{
        //     fprintf(fp, "1\n");
        // }

    }

    fclose(fp);
}