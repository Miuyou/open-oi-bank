#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    long double a = 0, b = 0;
    while (n--)
    {
        int w, x, y;
        scanf("%d%d%d", &w, &x, &y);
        if (!x)
            continue;
        long double t = (long double)w * x / (x + y);
        a += t;
        b += t * (x - 1) / (x + y - 1);
    }
    if (!a)
        puts("NA");
    else
        printf("%.15Lf\n", b / a);
}
