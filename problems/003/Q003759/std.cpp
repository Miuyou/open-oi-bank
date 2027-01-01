#include <bits/stdc++.h>
using namespace std;
const int N = 360;
const long long INF = 1LL << 60;
struct Edge
{
    int y;
    long long w;
};
vector<Edge> e;
vector<int> v[N];
int d[N], cur[N];
int add(int x, int y, long long w)
{
    int i = e.size();
    v[x].push_back(i);
    e.push_back({y, w});
    v[y].push_back(i + 1);
    e.push_back({x, 0});
    return i;
}
bool bfs(int n, int s, int t)
{
    fill(d, d + n + 1, -1);
    queue<int> q;
    q.push(s);
    d[s] = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int i : v[x])
        {
            int y = e[i].y;
            if (!e[i].w || d[y] != -1)
                continue;
            d[y] = d[x] + 1;
            q.push(y);
        }
    }
    return d[t] != -1;
}
long long dfs(int x, int t, long long lim)
{
    if (x == t)
        return lim;
    long long ans = 0;
    for (int &j = cur[x]; j < (int)v[x].size(); ++j)
    {
        int i = v[x][j], y = e[i].y;
        if (!e[i].w || d[y] != d[x] + 1)
            continue;
        long long z = dfs(y, t, min(lim - ans, e[i].w));
        e[i].w -= z;
        e[i ^ 1].w += z;
        ans += z;
        if (ans == lim)
            break;
    }
    return ans;
}
long long flow(int n, int s, int t)
{
    long long ans = 0;
    while (bfs(n, s, t))
    {
        fill(cur, cur + n + 1, 0);
        ans += dfs(s, t, INF);
    }
    return ans;
}
bool can[N][N];
int a[25], b[25];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        add(x, y, w);
    }
    flow(n, 1, n);
    for (int i = 1; i <= n; ++i)
    {
        bfs(n, i, n);
        for (int j = 1; j <= n; ++j)
            can[i][j] = d[j] >= 0;
    }
    a[0] = 1;
    b[0] = n;
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        for (int i = 1; i <= l; ++i)
            scanf("%d", &a[i]);
        for (int i = 1; i <= r; ++i)
            scanf("%d", &b[i]);
        bool ok = true;
        for (int i = 0; i <= l; ++i)
        {
            for (int j = 0; j <= r; ++j)
            {
                if (can[a[i]][b[j]])
                    ok = false;
            }
        }
        puts(ok ? "YES" : "NO");
    }
}
