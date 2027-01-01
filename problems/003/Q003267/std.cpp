#include <bits/stdc++.h>
using namespace std;
const int N = 24010;
long long f[N], g[N], c[10];
int v[10];
int main()
{
    int n, d = 0;
    long long b, sum = 0;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
    {
        int m, hi = 0, lo = 1000000000;
        cin >> m;
        for (int j = 1; j <= m; ++j)
        {
            cin >> c[j] >> v[j];
            hi = max(hi, v[j]);
            lo = min(lo, v[j]);
        }
        sum += hi;
        fill(g, g + (d + hi - lo) + 1, 1LL << 60);
        for (int j = 1; j <= m; ++j)
        {
            int x = hi - v[j];
            for (int k = 0; k <= d; ++k)
                g[k + x] = min(g[k + x], f[k] + c[j]);
        }
        d += hi - lo;
        copy(g, g + d + 1, f);
    }
    for (int j = 0; j <= d; ++j)
    {
        if (f[j] <= b)
        {
            cout << sum - j;
            return 0;
        }
    }
    cout << -1;
}
