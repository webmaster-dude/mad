#include <stdio.h>
int main()
{
    int a, b, c, min, max;
    printf("Enter three numbers: ");
    scanf("%d%d%d", &a, &b, &c);
    min = max = a;
    if(b < min) min = b;
    if(c < min) min = c;
    if(b > max) max = b;
    if(c > max) max = c;
    printf("Minimum = %d\nMaximum = %d", min, max);
    return 0;
}
