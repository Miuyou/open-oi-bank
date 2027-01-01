#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int M = 100010, mod = 1000000007;
const ll inf = 1LL << 60;
int b[M], p[M], c[M], g[M];
ll f[M];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> b[i] >> p[i] >> c[i];
    fill(f + 1, f + n + 1, inf);
    f[1] = 0;
    g[1] = 1;
    for (int d = 1; d <= n; ++d)
    {
        if (n % d || f[d] == inf)
            continue;
        int left = n / d;
        for (int i = 1; i <= m; ++i)
        {
            if (left % b[i])
                continue;
            int x = d * b[i];
            ll z = f[d] + p[i] + 1LL * d * c[i];
            if (z < f[x])
                f[x] = z, g[x] = g[d];
            else if (z == f[x])
                g[x] = (g[x] + g[d]) % mod;
        }
    }
    if (f[n] == inf)
        cout << "-1 0";
    else
        cout << f[n] << " " << g[n];
}
