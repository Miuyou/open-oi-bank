#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
using Range = pair<int, int>;
vector<int> g[N];
int n, fa[18][N], dep[N], in[N], out[N], timer;
long long a[N], sum[N];
void dfs(int u, int p)
{
    fa[0][u] = p;
    dep[u] = dep[p] + 1;
    in[u] = ++timer;
    sum[timer] = sum[timer - 1] + a[u];
    for (int v : g[u])
        if (v != p)
            dfs(v, u);
    out[u] = timer;
}
vector<Range> subtree(int r, int x)
{
    if (r == x)
        return {{1, n}};
    if (in[r] < in[x] || in[r] > out[x])
        return {{in[x], out[x]}};
    int d = dep[r] - dep[x] - 1;
    for (int j = 0; j < 18; ++j)
        if (d >> j & 1)
            r = fa[j][r];
    vector<Range> a;
    if (in[r] > 1)
        a.push_back({1, in[r] - 1});
    if (out[r] < n)
        a.push_back({out[r] + 1, n});
    return a;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1, 0);
    for (int j = 1; j < 18; ++j)
    {
        for (int i = 1; i <= n; ++i)
            fa[j][i] = fa[j - 1][fa[j - 1][i]];
    }
    while (q--)
    {
        int r, x, s, y;
        cin >> r >> x >> s >> y;
        auto a = subtree(r, x), b = subtree(s, y);
        int cnt = 0;
        long long ans = 0;
        for (auto [l1, r1] : a)
        {
            for (auto [l2, r2] : b)
            {
                int l = max(l1, l2), h = min(r1, r2);
                if (l <= h)
                {
                    cnt += h - l + 1;
                    ans += sum[h] - sum[l - 1];
                }
            }
        }
        cout << cnt << " " << ans << "\n";
    }
}
