#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int l[N], r[N], a[N];
long long f[N][3], g[N][3];
void dfs(int x)
{
    int u = l[x], v = r[x];
    if (u)
        dfs(u);
    if (v)
        dfs(v);
    for (int i = 0; i < 3; ++i)
    {
        long long z = i ? 0 : a[x];
        if (!u && !v)
        {
            f[x][i] = z;
            g[x][i] = 1;
            continue;
        }
        f[x][i] = -(1LL << 60);
        for (int j = 0; j < 3; ++j)
            if (j != i)
            {
                int k = 3 - i - j;
                long long h = f[u][j] + f[v][k] + z;
                if (h > f[x][i])
                {
                    f[x][i] = h;
                    g[x][i] = 0;
                }
                if (h == f[x][i])
                    g[x][i] = (g[x][i] + g[u][j] * g[v][k]) % mod;
            }
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i] >> a[i];
    for (int i = 0; i < 3; ++i)
        g[0][i] = 1;
    dfs(1);
    long long z = *max_element(f[1], f[1] + 3), cnt = 0;
    for (int i = 0; i < 3; ++i)
        if (f[1][i] == z)
            cnt += g[1][i];
    cout << z << ' ' << cnt % mod;
}
