#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const long long inf = 1LL << 60;
struct Edge
{
    int v, l, r, w;
};
using State = tuple<long long, int, int>;
vector<Edge> g[N];
int c[N];
long long d[N][13];
priority_queue<State, vector<State>, greater<State>> q;
void relax(int u, int j, long long t)
{
    if (t >= d[u][j])
        return;
    d[u][j] = t;
    q.push({t, u, j});
}
int main()
{
    int n, m, k, a, b;
    cin >> n >> m >> k >> a >> b;
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i];
        fill(d[i] + 1, d[i] + k + 1, inf);
    }
    while (m--)
    {
        int u, v, l, r, w;
        cin >> u >> v >> l >> r >> w;
        g[u].push_back({v, l, r, w});
    }
    relax(1, a, 0);
    while (!q.empty())
    {
        auto [t, u, j] = q.top();
        q.pop();
        if (t != d[u][j])
            continue;
        if (j > 1)
            relax(u, j - 1, t + c[u]);
        if (j < k)
            relax(u, j + 1, t + c[u]);
        for (auto [v, l, r, w] : g[u])
        {
            if (l <= j && j <= r)
                relax(v, j, t + w);
        }
    }
    cout << (d[n][b] == inf ? -1 : d[n][b]);
}
