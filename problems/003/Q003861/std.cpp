#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k, r;
    cin >> n >> k >> r;
    long double s = 0, v = 0;
    while (n--)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        if (a < r || b < k - r)
            continue;
        long double w = 1;
        for (int j = 0; j < k; ++j)
        {
            int x = j < r ? a - j : b - (j - r);
            w = w * 256 * x / (a + b - j);
        }
        s += w;
        v += w * (a - r) / (a + b - k);
    }
    if (!s)
        puts("NA");
    else
        printf("%.15Lf\n", v / s);
}
