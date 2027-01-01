#include <bits/stdc++.h>
using namespace std;
const int N = 130;
const long long inf = 1LL << 60;
struct Edge
{
    int u, v;
    long long w;
};
long long d[N];
int pre[N], id[N], vis[N];
long long solve(int n, int root, vector<Edge> e)
{
    long long ans = 0;
    while (true)
    {
        for (int i = 1; i <= n; ++i)
        {
            d[i] = inf;
            id[i] = vis[i] = 0;
        }
        d[root] = 0;
        for (auto [u, v, w] : e)
        {
            if (w < d[v])
            {
                d[v] = w;
                pre[v] = u;
            }
        }
        int cnt = 0;
        for (int i = 1; i <= n; ++i)
        {
            ans += d[i];
            int x = i;
            while (x != root && !vis[x])
            {
                vis[x] = i;
                x = pre[x];
            }
            if (x != root && vis[x] == i)
            {
                ++cnt;
                int y = x;
                do
                {
                    id[y] = cnt;
                    y = pre[y];
                } while (y != x);
            }
        }
        if (!cnt)
            return ans;
        for (int i = 1; i <= n; ++i)
            if (!id[i])
                id[i] = ++cnt;
        vector<Edge> a;
        for (auto [u, v, w] : e)
        {
            if (id[u] != id[v])
                a.push_back({id[u], id[v], w - d[v]});
        }
        e.swap(a);
        n = cnt;
        root = id[root];
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    vector<Edge> e;
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e.push_back({u, v, 0});
        e.push_back({v, u, 1LL * (n + 1) * w + 1});
    }
    long long ans = solve(n, 1, e);
    cout << ans / (n + 1) << " " << ans % (n + 1);
}
