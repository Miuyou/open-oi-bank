#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long s = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            s = s * a % mod;
    return s;
}
const int N = 200010;
long long fac[N], inv[N];
void init(int n)
{
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i; --i)
        inv[i - 1] = inv[i] * i % mod;
}
long long C(int n, int m)
{
    if (m < 0 || m > n)
        return 0;
    return fac[n] * inv[m] % mod * inv[n - m] % mod;
}
const int H = 19;
vector<pair<int, int>> e[N];
int up[H][N], l[N], r[N], tim, fa[N], sz[N], mark[N];
long long dis[N];
void dfs(int x, int p)
{
    l[x] = ++tim;
    up[0][x] = p;
    for (int i = 1; i < H; ++i)
        up[i][x] = up[i - 1][up[i - 1][x]];
    for (auto [y, w] : e[x])
    {
        if (y == p)
            continue;
        dis[y] = dis[x] + w;
        dfs(y, x);
    }
    r[x] = tim;
}
bool anc(int x, int y)
{
    return l[x] <= l[y] && r[y] <= r[x];
}
int lca(int x, int y)
{
    if (anc(x, y))
        return x;
    if (anc(y, x))
        return y;
    for (int i = H - 1; i >= 0; --i)
        if (!anc(up[i][x], y))
            x = up[i][x];
    return up[0][x];
}
bool cmp(int x, int y)
{
    return l[x] < l[y];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i < n; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
    }
    init(n);
    dfs(1, 1);
    for (int id = 1; id <= q; ++id)
    {
        int m, k;
        cin >> m >> k;
        vector<int> a(m), st;
        for (int &x : a)
        {
            cin >> x;
            mark[x] = id;
        }
        sort(a.begin(), a.end(), cmp);
        for (int i = 1; i < m; ++i)
            a.push_back(lca(a[i - 1], a[i]));
        sort(a.begin(), a.end(), cmp);
        a.erase(unique(a.begin(), a.end()), a.end());
        for (int x : a)
        {
            while (!st.empty() && !anc(st.back(), x))
                st.pop_back();
            fa[x] = st.empty() ? 0 : st.back();
            sz[x] = mark[x] == id;
            st.push_back(x);
        }
        long long ans = 0;
        for (int i = (int)a.size() - 1; i > 0; --i)
        {
            int x = a[i], p = fa[x];
            long long len = (dis[x] - dis[p]) % mod;
            long long c = (C(m, k) - C(sz[x], k) - C(m - sz[x], k) + 2LL * mod) % mod;
            ans = (ans + c * len) % mod;
            sz[p] += sz[x];
        }
        cout << ans << "\n";
    }
}
