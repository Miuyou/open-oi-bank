#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int n, deg[N];
void read_graph()
{
    for (int i = 1; i <= n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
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
const int mod = 1000000007;
int root[N], sz[N], w[N];
void dfs(int x, int fa, int r)
{
    root[x] = r;
    sz[x] = 1;
    for (auto e : v[x])
    {
        if (e.y == fa || deg[e.y])
            continue;
        w[e.y] = e.w;
        dfs(e.y, x, r);
        sz[x] += sz[e.y];
    }
}
int main()
{
    cin >> n;
    read_graph();
    peel();
    long long len = 0, pairs = 0;
    int sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (!deg[i])
            continue;
        dfs(i, 0, i);
        pairs += 1LL * sum * sz[i];
        sum += sz[i];
        for (auto e : v[i])
        {
            if (deg[e.y] && i < e.y)
                len += e.w;
        }
    }
    long long ans = pairs % mod * (len % mod) % mod;
    for (int i = 1; i <= n; ++i)
    {
        if (deg[i])
            continue;
        long long cnt = 1LL * sz[i] * (2 * n - sz[root[i]] - sz[i]);
        ans = (ans + cnt % mod * w[i]) % mod;
    }
    cout << ans;
}
