#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
struct Edge
{
    int v, t, a, b;
};
using State = pair<long long, int>;
vector<Edge> g[N];
long long d[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v, t, a, b;
        cin >> u >> v >> t >> a >> b;
        g[u].push_back({v, t, a, b});
    }
    priority_queue<State, vector<State>, greater<State>> q;
    fill(d + 2, d + n + 1, inf);
    q.push({0, 1});
    while (!q.empty())
    {
        auto [s, u] = q.top();
        q.pop();
        if (s != d[u])
            continue;
        for (auto [v, t, a, b] : g[u])
        {
            long long z = s < t ? min(s + a, 1LL * t + b) : s + b;
            if (z < d[v])
            {
                d[v] = z;
                q.push({z, v});
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << (d[i] == inf ? -1 : d[i]) << " ";
}
