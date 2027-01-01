#include <bits/stdc++.h>
using namespace std;
long long x[200005], w[200005];
int main()
{
    int n;
    cin >> n;
    __int128 s = 0;
    long long t = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%lld", &x[i], &w[i]);
        s += (__int128)(x[i] - x[1]) * w[i];
        t += w[i];
    }
    long double v = 0;
    for (int i = 1; i <= n; ++i)
    {
        long double d = (long double)((__int128)(x[i] - x[1]) * t - s) / t;
        v += d * d * w[i];
    }
    printf("%.15Lf\n", v / t);
}
