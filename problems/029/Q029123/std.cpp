#include <bits/stdc++.h>
using namespace std;

const int N = 200010;
const long long inf = 1LL << 60;
using node = pair<long long, int>;
vector<pair<int, int>> g[2][N];
long long d[2][N];
bool done[2][N];
priority_queue<node, vector<node>, greater<node>> q[2];

long long minimum(int side)
{
    while (!q[side].empty())
    {
        auto [v, x] = q[side].top();
        if (!done[side][x] && v == d[side][x])
            return v;
        q[side].pop();
    }
    return inf;
}

int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[0][u].push_back({v, w});
        g[1][v].push_back({u, w});
    }
    for (int k = 0; k < 2; ++k)
        fill(d[k] + 1, d[k] + n + 1, inf);
    d[0][s] = d[1][t] = 0;
    q[0].push({0, s});
    q[1].push({0, t});
    long long best = s == t ? 0 : inf;
    while (true)
    {
        long long a = minimum(0), b = minimum(1);
        if (a == inf || b == inf || (best != inf && a + b >= best))
            break;
        int k = a <= b ? 0 : 1;
        int x = q[k].top().second;
        q[k].pop();
        done[k][x] = true;
        for (auto [y, w] : g[k][x])
        {
            long long z = d[k][x] + w;
            if (d[1 - k][y] != inf)
                best = min(best, z + d[1 - k][y]);
            if (z < d[k][y])
            {
                d[k][y] = z;
                q[k].push({z, y});
            }
        }
    }
    cout << (best == inf ? -1 : best) << '\n';
    for (int k = 0; k < 2; ++k)
        for (int i = 1; i <= n; ++i)
            cout << done[k][i] << (i == n ? '\n' : ' ');
    return 0;
}
