#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int n, m, r, c[25][25];
long long x[25], y[25], f[25], p[65];
void dfs(int i, int k, long long u, long long v)
{
    if (u & v)
        return;
    if (i == m)
    {
        f[k] += p[n - __builtin_popcountll(u | v)];
        return;
    }
    dfs(i + 1, k, u, v);
    dfs(i + 1, k + 1, u | x[i], v | y[i]);
}
int main()
{
    cin >> n >> m >> r;
    for (int i = 0; i < m; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < n; ++j)
        {
            if (s[j] == '0')
                x[i] |= 1LL << j;
            if (s[j] == '1')
                y[i] |= 1LL << j;
        }
    }
    for (int i = 0; i <= m; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = c[i - 1][j] + c[i - 1][j - 1];
    }
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
        p[i] = 2 * p[i - 1] % mod;
    dfs(0, 0, 0, 0);
    long long ans = 0;
    for (int i = m; i >= r; --i)
    {
        for (int j = i + 1; j <= m; ++j)
            f[i] = (f[i] - f[j] * c[j][i]) % mod;
        f[i] = (f[i] % mod + mod) % mod;
        ans += f[i];
    }
    cout << ans % mod << "\n";
}
