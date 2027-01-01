#include <bits/stdc++.h>
using namespace std;
long long u[200005], w[200005], z[200005];
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &u[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &w[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &z[i]);
    long long x = 0, y = 0, s = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long d, v = a * u[i] + b * w[i] - z[i];
        scanf("%lld", &d);
        x += v * d;
        y += d * d;
        s += v * v;
    }
    __int128 r = (__int128)y * s - (__int128)x * x;
    printf("%.15Lf %.15Lf\n", (long double)x / y, (long double)r / y);
}
