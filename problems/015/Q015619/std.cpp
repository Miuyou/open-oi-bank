#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
const long long inf = 1LL << 60;
struct Edge
{
    int v, c, w;
};
using State = tuple<long long, int, int>;
vector<Edge> g[N];
long long d[N][256], a[9];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= k; ++i)
        cin >> a[i];
    while (m--)
    {
        int u, v, c, w;
        cin >> u >> v >> c >> w;
        g[u].push_back({v, c, w});
    }
    for (int i = 1; i <= n; ++i)
        fill(d[i], d[i] + (1 << k), inf);
    priority_queue<State, vector<State>, greater<State>> q;
    q.push({0, 1, 0});
    d[1][0] = 0;
    while (!q.empty())
    {
        auto [t, u, s] = q.top();
        q.pop();
        if (t != d[u][s])
            continue;
        for (auto [v, c, w] : g[u])
        {
            int b = 1 << (c - 1), r = s | b;
            long long z = t + w + ((s & b) ? 0 : a[c]);
            if (z < d[v][r])
            {
                d[v][r] = z;
                q.push({z, v, r});
            }
        }
    }
    long long ans = *min_element(d[n], d[n] + (1 << k));
    cout << (ans == inf ? -1 : ans);
}
