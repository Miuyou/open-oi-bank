#include <bits/stdc++.h>
using namespace std;
const int N = 10010;
long long f[N], g[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        int p, k;
        long long v, d;
        cin >> p >> v >> d >> k;
        for (int j = 0; j <= c; ++j)
        {
            g[j] = f[j];
            for (int t = 1; t <= k && t * p <= j; ++t)
            {
                long long x = t * v - d * t * (t - 1) / 2;
                g[j] = max(g[j], f[j - t * p] + x);
            }
        }
        copy(g, g + c + 1, f);
    }
    cout << f[c];
}
