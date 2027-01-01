#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
int n, m, p[25], cnt[25];
long long inv[25], ans;
long long calc()
{
    bool vis[25][25] = {};
    long long f[240] = {1};
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
        {
            if (vis[i][j])
                continue;
            int x = i, y = j, t = 0;
            while (!vis[x][y])
            {
                vis[x][y] = vis[y][x] = true;
                x = p[x];
                y = p[y];
                t++;
            }
            for (int k = m; k >= t; --k)
                f[k] = (f[k] + f[k - t]) % mod;
        }
    return f[m];
}
void dfs(int l, int low, long long w)
{
    if (l > n)
    {
        ans = (ans + w * calc()) % mod;
        return;
    }
    for (int d = low; l + d - 1 <= n; ++d)
    {
        for (int i = l; i < l + d - 1; ++i)
            p[i] = i + 1;
        p[l + d - 1] = l;
        cnt[d]++;
        dfs(l + d, d, w * inv[d] % mod * inv[cnt[d]] % mod);
        cnt[d]--;
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        inv[i] = power(i, mod - 2);
    dfs(1, 1, 1);
    cout << ans;
}
