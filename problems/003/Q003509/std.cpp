#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[5005], g[5005], w[15005];
int q[15005];
int main()
{
    int n, m, s, v, last = 0;
    cin >> n >> m >> s >> v;
    fill(f + 1, f + m + 1, -inf);
    f[s] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int t, a, b;
        cin >> t >> a >> b;
        int d = min(1LL * m / 2, 1LL * v * (t - last));
        last = t;
        for (int j = 1; j <= m; ++j)
            w[j] = w[j + m] = w[j + 2 * m] = f[j];
        int l = 0, r = 0, p = m + 1 - d;
        for (int j = 1; j <= m; ++j)
        {
            while (p <= j + m + d)
            {
                if (w[p] != -inf)
                {
                    while (l < r && w[q[r - 1]] <= w[p])
                        --r;
                    q[r++] = p;
                }
                ++p;
            }
            while (l < r && q[l] < j + m - d)
                ++l;
            int x = abs(j - a);
            g[j] = l < r ? w[q[l]] + b - min(x, m - x) : -inf;
        }
        for (int j = 1; j <= m; ++j)
            f[j] = g[j];
    }
    cout << *max_element(f + 1, f + m + 1);
}
