#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
using Edge = pair<int, int>;
using State = pair<long long, int>;
void dijkstra(int n, int s, vector<Edge> g[], long long d[])
{
    priority_queue<State, vector<State>, greater<State>> q;
    fill(d + 1, d + n + 1, inf);
    d[s] = 0;
    q.push({0, s});
    while (!q.empty())
    {
        auto [t, u] = q.top();
        q.pop();
        if (t != d[u])
            continue;
        for (auto [v, w] : g[u])
        {
            if (t + w < d[v])
            {
                d[v] = t + w;
                q.push({d[v], v});
            }
        }
    }
}
vector<int> pay[N];
vector<Edge> g[N];
int id[N], mark[N];
long long d[N];
int main()
{
    int n, m;
    cin >> n >> m;
    vector<tuple<int, int, int>> e(m);
    for (auto &[u, v, w] : e)
    {
        cin >> u >> v >> w;
        pay[u].push_back(v);
        pay[v].push_back(u);
    }
    list<int> rem;
    for (int i = 1; i <= n; ++i)
        rem.push_back(i);
    int tot = 0;
    while (!rem.empty())
    {
        int s = rem.front();
        rem.pop_front();
        id[s] = ++tot;
        vector<int> q = {s};
        for (int i = 0; i < int(q.size()); ++i)
        {
            int u = q[i];
            for (int v : pay[u])
                mark[v] = u;
            for (auto it = rem.begin(); it != rem.end();)
            {
                int v = *it;
                if (mark[v] != u)
                {
                    id[v] = tot;
                    q.push_back(v);
                    it = rem.erase(it);
                }
                else
                    ++it;
            }
        }
    }
    for (auto [x, y, w] : e)
    {
        int u = id[x], v = id[y];
        if (u == v)
            continue;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    dijkstra(tot, id[1], g, d);
    for (int i = 1; i <= n; ++i)
        cout << d[id[i]] << " ";
}
