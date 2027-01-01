#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int h, a[N], sz[N], f[N], g[N];
bool del[N];
vector<int> e[N], x, y, used;
long long ans;
void size(int u, int p)
{
    sz[u] = 1;
    for (int v : e[u])
    {
        if (v == p || del[v])
            continue;
        size(v, u);
        sz[u] += sz[v];
    }
}
int center(int u, int p, int n)
{
    for (int v : e[u])
        if (v != p && !del[v] && sz[v] > n / 2)
            return center(v, u, n);
    return u;
}
void dfs(int u, int p, int w, int s, int l, int r)
{
    s += a[u];
    l = min(l, s);
    r = max(r, s);
    if (s == r && s - l <= h)
        x.push_back(s);
    int t = w + s;
    if (t == min(0, w + l) && max(0, w + r) - t <= h)
        y.push_back(-t);
    for (int v : e[u])
        if (v != p && !del[v])
            dfs(v, u, w, s, l, r);
}
void solve(int root)
{
    size(root, 0);
    int u = center(root, 0, sz[root]);
    del[u] = 1;
    f[0] = 1;
    g[1] = a[u] == -1;
    used = {0, 1};
    for (int v : e[u])
    {
        if (del[v])
            continue;
        x.clear();
        y.clear();
        dfs(v, u, a[u], 0, 0, 0);
        for (int k : x)
            ans += g[k];
        for (int k : y)
            ans += f[k];
        for (int k : x)
        {
            ++f[k];
            used.push_back(k);
        }
        for (int k : y)
        {
            ++g[k];
            used.push_back(k);
        }
    }
    for (int k : used)
        f[k] = g[k] = 0;
    for (int v : e[u])
        if (!del[v])
            solve(v);
}
int main()
{
    int n;
    cin >> n >> h;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        e[p].push_back(i);
        e[i].push_back(p);
    }
    solve(1);
    cout << ans;
}
