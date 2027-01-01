#include <bits/stdc++.h>
using namespace std;

const int N = 1010;
struct edge
{
    int v, w, id;
};
vector<edge> g[N];
long long d[N];
int n, m, s, len[N], t;
bool inq[N];

void report(int id, long long cost)
{
    cout << t << ' ' << id << ' ' << cost << '\n';
    for (int x = 1; x <= n; ++x)
        cout << len[x] << (x == n ? '\n' : ' ');
}

int main()
{
    cin >> n >> m >> s;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w, i});
    }
    fill(len + 1, len + n + 1, -1);
    len[s] = 0;
    d[s] = 0;
    queue<int> q;
    q.push(s);
    inq[s] = true;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        inq[u] = false;
        for (auto [v, w, id] : g[u])
        {
            long long cost = d[u] + w;
            if (len[v] != -1 && cost >= d[v])
                continue;
            int h = len[u] + 1;
            len[v] = h;
            d[v] = cost;
            ++t;
            if (h == n)
            {
                report(id, cost);
                return 0;
            }
            if (!inq[v])
            {
                q.push(v);
                inq[v] = true;
            }
        }
    }
    report(0, 0);
    return 0;
}
