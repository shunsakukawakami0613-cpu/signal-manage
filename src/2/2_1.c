#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void cul(int *ans, int k)
{
    int i;
    int tmp[2];

    for(i = 1; i <= k; ++i){
        tmp[0] = ans[0];
        tmp[1] = ans[1];

        ans[0] = tmp[0] - 2 * tmp[1];
        ans[1] = tmp[1] + 2 * tmp[0];
    }
}

int main(void)
{
    int k;

    printf("k = ");
    scanf("%d", &k);

    int ans[2];
    ans[0] = 2;
    ans[1] = 1;

    cul(ans, k);

    printf("%d + %d i ", ans[0], ans[1]);

    return 0;
}