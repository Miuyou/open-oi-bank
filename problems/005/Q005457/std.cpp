#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int y, w;
};
struct ask
{
    int y, id;
};
vector<edge> v[N];
vector<ask> b[N];
int n, q, fa[N], s[N], p[N], a[N], u[N], w[N];
bool vis[N];
long long d[N];
int find(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = find(fa[x]);
}
void dfs(int x, int f)
{
    fa[x] = p[x] = x;
    s[x] = 1;
    for (auto [y, c] : v[x])
        if (y != f)
        {
            d[y] = d[x] + c;
            dfs(y, x);
            int i = find(x), j = find(y);
            if (s[i] < s[j])
                swap(i, j);
            fa[j] = i;
            s[i] += s[j];
            p[i] = x;
        }
    vis[x] = 1;
    for (auto [y, id] : b[x])
        if (vis[y])
            a[id] = p[find(y)];
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i < n; ++i)
    {
        int x, y, c;
        cin >> x >> y >> c;
        v[x].push_back({y, c});
        v[y].push_back({x, c});
    }
    for (int i = 1; i <= q; ++i)
    {
        cin >> u[i] >> w[i];
        b[u[i]].push_back({w[i], i});
        b[w[i]].push_back({u[i], i});
    }
    dfs(1, 0);
    for (int i = 1; i <= q; ++i)
    {
        int z = a[i];
        printf("%d %lld %lld\n", z, d[u[i]] - d[z], d[w[i]] - d[z]);
    }
}
