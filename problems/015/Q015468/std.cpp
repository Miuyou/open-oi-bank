#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int u[N], v[N], fa[18][N], dep[N], p[N], sz[N];
vector<int> g[N];
struct Line
{
    int a, b, d;
};
Line lineOf[N][2];
struct Point
{
    int x, d;
};
void build(int n)
{
    queue<int> q;
    q.push(1);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : g[x])
            if (y != fa[0][x])
            {
                fa[0][y] = x;
                dep[y] = dep[x] + 1;
                q.push(y);
            }
    }
    for (int j = 1; j < 18; ++j)
    {
        for (int i = 1; i <= n; ++i)
            fa[j][i] = fa[j - 1][fa[j - 1][i]];
    }
}
int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    int d = dep[x] - dep[y];
    for (int j = 0; j < 18; ++j)
        if (d >> j & 1)
            x = fa[j][x];
    if (x == y)
        return x;
    for (int j = 17; j >= 0; --j)
        if (fa[j][x] != fa[j][y])
        {
            x = fa[j][x];
            y = fa[j][y];
        }
    return fa[0][x];
}
int dist(int x, int y)
{
    return dep[x] + dep[y] - 2 * dep[lca(x, y)];
}
int findRoot(int x)
{
    if (p[x] == x)
        return x;
    return p[x] = findRoot(p[x]);
}
Point far(int x, Line a)
{
    if (!a.a)
        return {0, 0};
    int s = dist(x, a.a), t = dist(x, a.b);
    if (s >= t)
        return {a.a, s};
    return {a.b, t};
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        lineOf[i][c] = {i, i, 0};
        p[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i < n; ++i)
    {
        cin >> u[i] >> v[i];
        g[u[i]].push_back(v[i]);
        g[v[i]].push_back(u[i]);
    }
    build(n);
    int ans = -1;
    for (int i = 1; i < n; ++i)
    {
        int x = u[i], y = v[i], a = findRoot(x), b = findRoot(y);
        if (sz[a] < sz[b])
        {
            swap(a, b);
            swap(x, y);
        }
        Point s[2], t[2];
        for (int c = 0; c < 2; ++c)
        {
            s[c] = far(x, lineOf[a][c]);
            t[c] = far(y, lineOf[b][c]);
        }
        for (int c = 0; c < 2; ++c)
        {
            if (s[c].x && t[1 - c].x)
                ans = max(ans, s[c].d + 1 + t[1 - c].d);
            Line &z = lineOf[a][c];
            if (!z.a || lineOf[b][c].d > z.d)
                z = lineOf[b][c];
            int d = s[c].d + 1 + t[c].d;
            if (s[c].x && t[c].x && d > z.d)
                z = {s[c].x, t[c].x, d};
        }
        p[b] = a;
        sz[a] += sz[b];
        cout << ans << "\n";
    }
}
