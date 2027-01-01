#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const long long inf = 1LL << 60;
struct edge
{
    int y, w;
};
struct node
{
    int x;
    long long d;
    bool operator<(const node &t) const
    {
        return d > t.d;
    }
};
vector<edge> v[N];
priority_queue<node> q;
const int M = 300000 + 10;
int u[M], to[M], w[M];
vector<edge> rev[N];
long long a[N][2], b[N][2];
void solve(int s, int n, vector<edge> g[], long long d[][2])
{
    for (int i = 1; i <= n; ++i)
        d[i][0] = d[i][1] = inf;
    q.push({s, 0});
    while (!q.empty())
    {
        node t = q.top();
        q.pop();
        int x = t.x;
        if (d[x][0] == inf)
            d[x][0] = t.d;
        else if (d[x][0] != t.d && d[x][1] == inf)
            d[x][1] = t.d;
        else
            continue;
        for (auto e : g[x])
            q.push({e.y, t.d + e.w});
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &u[i], &to[i], &w[i]);
        v[u[i]].push_back({to[i], w[i]});
        rev[to[i]].push_back({u[i], w[i]});
    }
    solve(1, n, v, a);
    solve(n, n, rev, b);
    for (int i = 1; i <= m; ++i)
    {
        bool ok = false;
        for (int j = 0; j < 2; ++j)
        {
            for (int k = 0; k < 2; ++k)
            {
                if (a[u[i]][j] + w[i] + b[to[i]][k] == a[n][1])
                    ok = true;
            }
        }
        putchar(ok && a[n][1] != inf ? '1' : '0');
    }
    puts("");
}
