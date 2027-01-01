#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct node
{
    long long w;
    int c;
} t[4 * N], ans[N];
long long a[N], v[N], tag[4 * N];
int n, l[N], r[N], dep[N], path[N], tim;
vector<pair<int, int>> e[N], ask[N];
node best(node x, node y)
{
    if (x.w != y.w)
        return x.w > y.w ? x : y;
    return {x.w, x.c + y.c};
}
void dfs(int u, int p, long long d)
{
    dep[u] = dep[p] + 1;
    l[u] = ++tim;
    v[tim] = a[u] - d;
    for (auto [x, w] : e[u])
        if (x != p)
            dfs(x, u, d + w);
    r[u] = tim;
}
void build(int p, int x, int y)
{
    if (x == y)
    {
        t[p] = {v[x], 1};
        return;
    }
    int mid = (x + y) / 2;
    build(p * 2, x, mid);
    build(p * 2 + 1, mid + 1, y);
    t[p] = best(t[p * 2], t[p * 2 + 1]);
}
void shift(int p, long long d)
{
    t[p].w += d;
    tag[p] += d;
}
void push(int p)
{
    if (!tag[p])
        return;
    shift(p * 2, tag[p]);
    shift(p * 2 + 1, tag[p]);
    tag[p] = 0;
}
void add(int p, int x, int y, int u, int h, long long d)
{
    if (u <= x && y <= h)
    {
        shift(p, d);
        return;
    }
    push(p);
    int mid = (x + y) / 2;
    if (u <= mid)
        add(p * 2, x, mid, u, h, d);
    if (h > mid)
        add(p * 2 + 1, mid + 1, y, u, h, d);
    t[p] = best(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int x, int y, int u, int h)
{
    if (y < u || h < x)
        return {LLONG_MIN, 0};
    if (u <= x && y <= h)
        return t[p];
    push(p);
    int mid = (x + y) / 2;
    return best(query(p * 2, x, mid, u, h), query(p * 2 + 1, mid + 1, y, u, h));
}
void solve(int u, int p)
{
    path[dep[u]] = u;
    for (auto [y, id] : ask[u])
    {
        if (l[y] <= l[u] && l[u] <= r[y])
        {
            int z = path[dep[y] + 1];
            ans[id] = query(1, 1, n, l[z], r[z]);
        }
        else
        {
            ans[id] = best(query(1, 1, n, 1, l[y] - 1), query(1, 1, n, r[y] + 1, n));
        }
    }
    for (auto [x, w] : e[u])
    {
        if (x == p)
            continue;
        shift(1, -w);
        add(1, 1, n, l[x], r[x], 2LL * w);
        solve(x, u);
        add(1, 1, n, l[x], r[x], -2LL * w);
        shift(1, w);
    }
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int u, y, w;
        cin >> u >> y >> w;
        e[u].push_back({y, w});
        e[y].push_back({u, w});
    }
    for (int i = 1; i <= q; ++i)
    {
        int x, y;
        cin >> x >> y;
        ask[x].push_back({y, i});
    }
    dfs(1, 0, 0);
    build(1, 1, n);
    solve(1, 0);
    for (int i = 1; i <= q; ++i)
        cout << ans[i].w << " " << ans[i].c << "\n";
}
