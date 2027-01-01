#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const long long inf = 1LL << 60;
using State = tuple<long long, int, int>;
vector<pair<int, int>> g[N];
long long d[N][11];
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
    int n, m, k;
    cin >> n >> m >> k;
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
    }
    for (int i = 1; i <= n; ++i)
        fill(d[i], d[i] + k + 1, inf);
    relax(1, 0, 0);
    while (!q.empty())
    {
        auto [t, u, j] = q.top();
        q.pop();
        if (d[u][j] != t)
            continue;
        for (auto [v, w] : g[u])
        {
            relax(v, min(k, j + 1), t + w);
            if (j)
                relax(v, j - 1, t);
        }
    }
    long long ans = *min_element(d[n], d[n] + k + 1);
    cout << (ans == inf ? -1 : ans);
}
