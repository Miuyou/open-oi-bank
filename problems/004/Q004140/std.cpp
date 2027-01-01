#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 16, mod = 1000000007;
bool ok[N];
int f[N], ways[N], g[20];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        g[x - 1] |= 1 << (y - 1);
        g[y - 1] |= 1 << (x - 1);
    }
    ok[0] = true;
    ways[0] = 1;
    for (int s = 1; s < (1 << n); ++s)
    {
        int bit = s & -s, t = s ^ bit;
        ok[s] = ok[t] && !(g[__builtin_ctz(s)] & t);
        f[s] = n + 1;
        for (int u = s; u; u = (u - 1) & s)
        {
            if (!(u & bit) || !ok[u])
                continue;
            int val = f[s ^ u] + 1;
            if (val < f[s])
            {
                f[s] = val;
                ways[s] = ways[s ^ u];
            }
            else if (val == f[s])
            {
                ways[s] = (ways[s] + ways[s ^ u]) % mod;
            }
        }
    }
    cout << f[(1 << n) - 1] << " " << ways[(1 << n) - 1];
}
