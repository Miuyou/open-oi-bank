#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<pair<int, int>> g[N];
long long d[N];
bool vis[N];
int main()
{
    int n, m, limit;
    cin >> n >> m >> limit;
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, -w});
    }
    long long z = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        vis[i] = true;
        vector<int> q = {i};
        for (int j = 0; j < int(q.size()); ++j)
        {
            int u = q[j];
            for (auto [v, w] : g[u])
            {
                if (!vis[v])
                {
                    vis[v] = true;
                    d[v] = d[u] + w;
                    q.push_back(v);
                }
                else
                    z = gcd(z, abs(d[u] + w - d[v]));
            }
        }
    }
    if (!z)
    {
        cout << limit - 1 << " " << limit;
        return 0;
    }
    long long cnt = 0, best = 0;
    auto check = [&](long long x)
    {
        if (x >= 2 && x <= limit)
        {
            ++cnt;
            best = max(best, x);
        }
    };
    for (long long x = 1; x * x <= z; ++x)
    {
        if (z % x == 0)
        {
            check(x);
            if (z / x != x)
                check(z / x);
        }
    }
    cout << cnt << " " << best;
}
