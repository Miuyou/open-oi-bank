#include <bits/stdc++.h>
using namespace std;
long long best(long long s, int n)
{
    long long k = s / n;
    if (s % n < 0)
        --k;
    return k + (2 * (s - k * n) > n);
}
int main()
{
    int n;
    long long u, v;
    cin >> n >> u >> v;
    long long sx = 0, sy = 0, t = 0;
    for (int i = 1; i < n; ++i)
    {
        long long x, y;
        scanf("%lld%lld", &x, &y);
        x -= u;
        y -= v;
        sx += x;
        sy += y;
        t += x * x + y * y;
    }
    long long a = best(sx, n), b = best(sy, n);
    long long ans = t + n * (a * a + b * b) - 2 * (sx * a + sy * b);
    cout << ans << ' ' << u + a << ' ' << v + b;
}
