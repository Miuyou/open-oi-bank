#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], k[N], g[N], t[N * 4], s, n;
long long ans;
vector<int> e[N], pos[N];
void set_top(int u, int l, int r, int v)
{
    if (l == r)
    {
        t[u] = pos[v].empty() ? 0 : pos[v].back();
        return;
    }
    int mid = (l + r) / 2;
    if (v <= mid)
        set_top(u * 2, l, mid, v);
    else
        set_top(u * 2 + 1, mid + 1, r, v);
    t[u] = min(t[u * 2], t[u * 2 + 1]);
}
int first(int u, int l, int r, int low)
{
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    if (t[u * 2] < low)
        return first(u * 2, l, mid, low);
    return first(u * 2 + 1, mid + 1, r, low);
}
void dfs(int u, int p, int d)
{
    int x = g[u] = first(1, 0, n - 1, max(1, d - k[u]));
    if (a[u] & 1)
        s ^= x;
    pos[x].push_back(d);
    set_top(1, 0, n - 1, x);
    for (int v : e[u])
        if (v != p)
            dfs(v, u, d + 1);
    pos[x].pop_back();
    set_top(1, 0, n - 1, x);
}
void work(int u, int p, int d)
{
    int x = s ^ g[u];
    if (x < n)
    {
        auto &v = pos[x];
        ans += 1LL * a[u] * (v.end() - lower_bound(v.begin(), v.end(), d - k[u]));
    }
    pos[g[u]].push_back(d);
    for (int v : e[u])
        if (v != p)
            work(v, u, d + 1);
    pos[g[u]].pop_back();
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> k[i];
    for (int i = 1; i < n; ++i)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1, 0, 1);
    work(1, 0, 1);
    cout << ans;
}
