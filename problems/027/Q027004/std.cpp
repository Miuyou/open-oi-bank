#include <bits/stdc++.h>
using namespace std;
const int N = 160 + 5;
const long long inf = 1LL << 60;
struct edge
{
    int y;
    long long w;
};
int n, dep[N], cur[N];
long long c[N][N], r[N][N], a[N][N], b[N][N];
vector<int> g[N];
vector<edge> tree[N];

bool bfs(int s, int t)
{
    fill(dep + 1, dep + n + 1, -1);
    queue<int> q;
    q.push(s);
    dep[s] = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : g[x])
        {
            if (dep[y] < 0 && r[x][y])
            {
                dep[y] = dep[x] + 1;
                q.push(y);
            }
        }
    }
    return dep[t] >= 0;
}

long long dfs(int x, int t, long long f)
{
    if (x == t)
        return f;
    for (int &i = cur[x]; i < (int)g[x].size(); ++i)
    {
        int y = g[x][i];
        if (!r[x][y] || dep[y] != dep[x] + 1)
            continue;
        long long d = dfs(y, t, min(f, r[x][y]));
        if (d)
        {
            r[x][y] -= d;
            r[y][x] += d;
            return d;
        }
    }
    return 0;
}

struct linkedge
{
    int u, v;
    long long w;
};
vector<linkedge> links;
int group[N];

void split(int s, int t, int id)
{
    int b = group[s];
    memcpy(r, c, sizeof c);
    long long ans = 0;
    while (bfs(s, t))
    {
        fill(cur + 1, cur + n + 1, 0);
        while (long long d = dfs(s, t, inf))
            ans += d;
    }
    for (auto &[u, v, w] : links)
    {
        if (group[v] == b)
            swap(u, v);
        if (group[u] != b)
            continue;
        if ((dep[u] >= 0) != (dep[v] >= 0))
            u = dep[v] >= 0 ? s : t;
    }
    links.push_back({s, t, ans});
    for (int i = 1; i <= n; ++i)
    {
        if (group[i] == b && dep[i] < 0)
            group[i] = id;
    }
}

void get(int s, int x, int p)
{
    for (auto [y, w] : tree[x])
    {
        if (y == p)
            continue;
        a[s][y] = min(a[s][x], w);
        get(s, y, x);
    }
}

int main()
{
    int m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back(y);
        g[y].push_back(x);
        c[x][y] = c[y][x] = w;
    }
    for (int i = 1; i < n; ++i)
    {
        int first[N] = {};
        for (int j = 1; j <= n; ++j)
        {
            int &x = first[group[j]];
            if (x)
            {
                split(x, j, i);
                break;
            }
            x = j;
        }
    }
    for (auto [u, v, w] : links)
    {
        tree[u].push_back({v, w});
        tree[v].push_back({u, w});
    }
    for (int i = 1; i <= n; ++i)
    {
        a[i][i] = inf;
        get(i, i, 0);
        int k = 0;
        for (int j = 1; j <= n; ++j)
            if (i != j)
                b[i][++k] = a[i][j];
        sort(b[i] + 1, b[i] + n);
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int k = b[x] + n - lower_bound(b[x] + 1, b[x] + n, a[x][y]);
        cout << a[x][y] << ' ' << k << '\n';
    }
}
