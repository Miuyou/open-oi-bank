#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
const long long mod = 998244353;
int n, p[N];
long long a[N], f[N], g[N], ans[N];
vector<int> v[N];
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i] %= mod;
        f[i] = a[i];
    }
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i];
        v[p[i]].push_back(i);
    }
    for (int i = n; i > 1; --i)
        f[p[i]] = f[p[i]] * (1 + f[i]) % mod;
    for (int u = 1; u <= n; ++u)
    {
        int m = v[u].size();
        vector<long long> pre(m + 1, 1), suf(m + 1, 1);
        for (int j = 0; j < m; ++j)
            pre[j + 1] = pre[j] * (1 + f[v[u][j]]) % mod;
        for (int j = m - 1; j >= 0; --j)
            suf[j] = suf[j + 1] * (1 + f[v[u][j]]) % mod;
        ans[u] = f[u] * (1 + g[u]) % mod;
        for (int j = 0; j < m; ++j)
            g[v[u][j]] = a[u] * (1 + g[u]) % mod * pre[j] % mod * suf[j + 1] % mod;
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
