#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long n, l, r, f[125][2][205];
int k;
bool vis[125];
int dfs(long long x, int d)
{
    int u = 2 * d + (x > (n >> d));
    if (vis[u])
        return u;
    vis[u] = 1;
    bool ok = l <= x && x <= r;
    if (x == 1)
    {
        f[u][0][0] = 1;
        if (ok && k)
            f[u][1][1] = 1;
        return u;
    }
    int a = dfs(x / 2, d + 1), b = dfs(x - x / 2, d + 1);
    for (int i = 0; i <= k; ++i)
    {
        long long p = (f[a][0][i] + f[a][1][i]) % mod;
        for (int j = 0; i + j <= k; ++j)
        {
            long long q = (f[b][0][j] + f[b][1][j]) % mod;
            int t = i + j;
            f[u][0][t] = (f[u][0][t] + p * q) % mod;
            if (ok && t < k)
                f[u][1][t + 1] = (f[u][1][t + 1] + f[a][0][i] * f[b][0][j]) % mod;
        }
    }
    return u;
}
int main()
{
    cin >> n >> l >> r >> k;
    int root = dfs(n, 0);
    cout << (f[root][0][k] + f[root][1][k]) % mod;
}
