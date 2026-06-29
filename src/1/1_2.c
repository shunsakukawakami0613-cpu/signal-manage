#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(void)
{
    int i, k;
    double ans = 0;
    printf("k = ");
    scanf("%d", &k);

    for(i = 0; i < k; ++i){
        ans += sin(((double)i / 100) * M_PI);
    }

    printf("%f", ans);

    return 0;
}
