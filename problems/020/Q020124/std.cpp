#include <bits/stdc++.h>
using namespace std;
const int N = 2005, mod = 998244353;
int pre[N], nxt[N], c[N][N];
bool vis[N];
long long f[N], g[N], fac[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        pre[v] = u;
        nxt[u] = v;
    }
    fac[0] = 1;
    c[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        fac[i] = fac[i - 1] * i % mod;
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % mod;
    }
    for (int i = 1; i <= n; ++i)
        if (!pre[i])
            for (int j = i; j; j = nxt[j])
                vis[j] = true;
    vector<int> cycles;
    int b = m;
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
        {
            int d = 0;
            for (int j = i; !vis[j]; j = nxt[j])
            {
                vis[j] = true;
                ++d;
            }
            cycles.push_back(d);
            b -= d;
        }
    for (int i = 0; i <= b; ++i)
        f[i] = c[b][i];
    for (int d : cycles)
    {
        vector<long long> h(m + 1);
        for (int s = 0; s <= b; ++s)
            for (int j = 0; j < d; ++j)
                h[s + j] = (h[s + j] + f[s] * c[d][j]) % mod;
        b += d - 1;
        copy(h.begin(), h.end(), f);
    }
    for (int s = m; s >= k; --s)
    {
        long long z = f[s] * fac[n - s] % mod;
        for (int j = s + 1; j <= m; ++j)
            z = (z - g[j] * c[j][s]) % mod;
        g[s] = (z + mod) % mod;
    }
    cout << g[k] << "\n";
}
