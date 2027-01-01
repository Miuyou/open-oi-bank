#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
struct Edge
{
    int v, w, id;
};
using State = pair<long long, int>;
vector<Edge> g[N];
vector<pair<int, int>> ban[N];
long long d[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w, i});
    }
    while (k--)
    {
        int i, l, r;
        cin >> i >> l >> r;
        ban[i].push_back({l, r});
    }
    for (int i = 1; i <= m; ++i)
        sort(ban[i].begin(), ban[i].end());
    fill(d + 2, d + n + 1, inf);
    priority_queue<State, vector<State>, greater<State>> q;
    q.push({0, 1});
    while (!q.empty())
    {
        auto [t, u] = q.top();
        q.pop();
        if (d[u] != t)
            continue;
        for (auto [v, w, i] : g[u])
        {
            long long s = t;
            for (auto [l, r] : ban[i])
            {
                if (r <= s)
                    continue;
                if (s + w <= l)
                    break;
                s = r;
            }
            if (s + w < d[v])
            {
                d[v] = s + w;
                q.push({d[v], v});
            }
        }
    }
    cout << (d[n] == inf ? -1 : d[n]);
}
