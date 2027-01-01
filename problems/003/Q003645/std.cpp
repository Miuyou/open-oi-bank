#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct edge
{
    int y, w, id;
};
vector<edge> v[N];
int n, deg[N];
void read_graph()
{
    for (int i = 1; i <= n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w, i});
        v[y].push_back({x, w, i});
        deg[x]++;
        deg[y]++;
    }
}
void peel()
{
    queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        if (deg[i] == 1)
            q.push(i);
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        deg[x] = 0;
        for (auto e : v[x])
        {
            if (deg[e.y] && --deg[e.y] == 1)
                q.push(e.y);
        }
    }
}
int f[18][N], d[N], root[N];
long long dis[N];
void dfs(int x, int fa, int r)
{
    d[x] = d[fa] + 1;
    root[x] = r;
    f[0][x] = fa;
    for (int i = 1; i < 18; ++i)
        f[i][x] = f[i - 1][f[i - 1][x]];
    for (auto e : v[x])
    {
        if (e.y == fa || deg[e.y])
            continue;
        dis[e.y] = dis[x] + e.w;
        dfs(e.y, x, r);
    }
}
int lca(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    for (int i = 17; i >= 0; --i)
        if (d[f[i][x]] >= d[y])
            x = f[i][x];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
    {
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    }
    return f[0][x];
}
int id[N], road[N], k;
long long pos[N], len, diff[N];
void walk()
{
    int s = 1;
    while (!deg[s])
        s++;
    int x = s, pre = 0;
    do
    {
        dfs(x, 0, x);
        id[x] = ++k;
        pos[k] = len;
        for (auto e : v[x])
        {
            if (!deg[e.y] || e.y == pre)
                continue;
            road[k] = e.id;
            len += e.w;
            pre = x;
            x = e.y;
            break;
        }
    } while (x != s);
}
int main()
{
    int q;
    cin >> n >> q;
    read_graph();
    peel();
    walk();
    long long sum = 0;
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        sum += dis[x] + dis[y];
        if (root[x] == root[y])
        {
            sum -= 2 * dis[lca(x, y)];
            continue;
        }
        int l = id[root[x]], r = id[root[y]];
        if (l > r)
            swap(l, r);
        long long w = pos[r] - pos[l];
        sum += w;
        diff[l] += len - 2 * w;
        diff[r] -= len - 2 * w;
    }
    long long best = 1LL << 60;
    int ans = 0;
    for (int i = 1; i <= k; ++i)
    {
        sum += diff[i];
        if (sum < best || (sum == best && road[i] < ans))
        {
            best = sum;
            ans = road[i];
        }
    }
    cout << ans << " " << best;
}
