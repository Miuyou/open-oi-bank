#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = 200010, mod = 1000000007;
struct rule
{
    int x, y, z, c;
} a[M];
struct node
{
    int x;
    long long d;
    bool operator<(const node &u) const
    {
        return d > u.d;
    }
};
priority_queue<node> q;
vector<int> v[N];
int cnt[M];
long long f[N], g[N];
bool vis[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i];
        g[i] = 1;
        q.push({i, f[i]});
    }
    for (int i = 1; i <= m; ++i)
    {
        auto &e = a[i];
        cin >> e.x >> e.y >> e.z >> e.c;
        v[e.x].push_back(i);
        v[e.y].push_back(i);
    }
    while (!q.empty())
    {
        int x = q.top().x;
        q.pop();
        if (vis[x])
            continue;
        vis[x] = 1;
        for (int i : v[x])
            if (++cnt[i] == 2)
            {
                auto e = a[i];
                long long t = f[e.x] + f[e.y] + e.c, w = g[e.x] * g[e.y] % mod;
                if (t < f[e.z])
                {
                    f[e.z] = t;
                    g[e.z] = w;
                    q.push({e.z, t});
                }
                else if (t == f[e.z])
                    g[e.z] = (g[e.z] + w) % mod;
            }
    }
    cout << f[n] << " " << g[n];
}
