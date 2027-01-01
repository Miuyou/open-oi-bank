#include <bits/stdc++.h>
using namespace std;
const long long neg = -(1LL << 60);
long long a[1810], f[1024], g[1024];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n * m; ++i)
        cin >> a[i];
    int lim = 1 << (m + 1);
    fill(f + 1, f + lim, neg);
    for (int i = 0; i < n * m; ++i)
    {
        fill(g, g + lim, neg);
        for (int s = 0; s < lim; ++s)
            if (f[s] != neg)
            {
                int t = s >> 1;
                g[t] = max(g[t], f[s]);
                if ((s & 1) || i % m == m - 1 || i / m == n - 1)
                    continue;
                long long z = f[s] + a[i] + a[i + m + 1];
                int x = t | (1 << m) | 1, y = t | (1 << m) | (1 << (m - 1));
                if (!(s & 2))
                    g[x] = max(g[x], z + a[i + 1]);
                if (!(s >> m & 1))
                    g[y] = max(g[y], z + a[i + m]);
            }
        copy(g, g + lim, f);
    }
    cout << f[0];
}
