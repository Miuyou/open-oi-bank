#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Edge
{
    int u, v, l, r, c;
};
Edge e[N];
vector<pair<int, int>> g[N];
int n, q[N], fa[N], id[N], k[N], b[N];
bool tree[N];
long long s[N], a[N];
long long cost(long long x)
{
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += (a[i] + b[i] * x) * e[i].c;
    return ans;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> s[i];
    for (int i = 1; i <= n; ++i)
    {
        auto &[u, v, l, r, c] = e[i];
        cin >> u >> v >> l >> r >> c;
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    int tot = 1;
    q[1] = 1;
    fa[1] = -1;
    for (int i = 1; i <= tot; ++i)
    {
        int u = q[i];
        for (auto [v, j] : g[u])
        {
            if (fa[v])
                continue;
            fa[v] = u;
            id[v] = j;
            tree[j] = true;
            q[++tot] = v;
        }
    }
    int h = 1;
    while (tree[h])
        ++h;
    b[h] = 1;
    k[e[h].u] = -1;
    k[e[h].v] = 1;
    for (int i = n; i >= 2; --i)
    {
        int u = q[i], j = id[u];
        int d = e[j].u == u ? 1 : -1;
        a[j] = s[u] * d;
        b[j] = k[u] * d;
        s[fa[u]] += s[u];
        k[fa[u]] += k[u];
    }
    long long l = e[h].l, r = e[h].r;
    for (int i = 1; i <= n; ++i)
    {
        if (b[i] == 1)
        {
            l = max(l, e[i].l - a[i]);
            r = min(r, e[i].r - a[i]);
        }
        else if (b[i] == -1)
        {
            l = max(l, a[i] - e[i].r);
            r = min(r, a[i] - e[i].l);
        }
        else if (a[i] < e[i].l || a[i] > e[i].r)
        {
            cout << "-1 0";
            return 0;
        }
    }
    if (l > r)
    {
        cout << "-1 0";
        return 0;
    }
    long long x = cost(l), y = cost(r);
    cout << min(x, y) << " " << (x == y ? r - l + 1 : 1);
}
