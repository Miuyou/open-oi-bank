#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], fa[N], w[N];
long long ans;
vector<pair<int, int>> e[N];
map<int, long long> sum[N];
set<pair<long long, int>> s[N];
long long get(int u, int c)
{
    auto i = sum[u].find(c);
    if (i == sum[u].end())
        return 0;
    return i->second;
}
void add(int u, int c, int d)
{
    long long v = get(u, c);
    if (v)
        s[u].erase({-v, c});
    v += d;
    if (v)
    {
        sum[u][c] = v;
        s[u].insert({-v, c});
    }
    else
        sum[u].erase(c);
}
void dfs(int u, int p)
{
    fa[u] = p;
    for (auto [v, d] : e[u])
    {
        if (v == p)
            continue;
        w[v] = d;
        add(u, a[v], d);
        if (a[v] != a[u])
            ans += d;
        dfs(v, u);
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int u, v, d;
        cin >> u >> v >> d;
        e[u].push_back({v, d});
        e[v].push_back({u, d});
    }
    dfs(1, 0);
    while (q--)
    {
        int x;
        cin >> x;
        int p = fa[x];
        if (p)
            add(x, a[p], w[x]);
        int b = s[x].begin()->second;
        ans += get(x, a[x]) - get(x, b);
        if (p)
        {
            add(x, a[p], -w[x]);
            add(p, a[x], -w[x]);
            add(p, b, w[x]);
        }
        a[x] = b;
        cout << b << " " << ans << "\n";
    }
}
