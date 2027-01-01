#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, dfn[N], low[N], tot;
struct edge
{
    int y, id;
};
vector<edge> e[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        e[x].push_back({y, i});
        e[y].push_back({x, i});
    }
}

int st[N], top, cnt;
vector<int> v[N];
void dfs(int x, int from)
{
    dfn[x] = low[x] = ++tot;
    st[++top] = x;
    for (auto [y, id] : e[x])
    {
        if (id == from)
            continue;
        if (!dfn[y])
        {
            dfs(y, id);
            low[x] = min(low[x], low[y]);
            if (low[y] >= dfn[x])
            {

                ++cnt;
                v[x].push_back(cnt);
                v[cnt].push_back(x);
                while (1)
                {
                    int u = st[top--];
                    v[u].push_back(cnt);
                    v[cnt].push_back(u);
                    if (u == y)
                        break;
                }
            }
        }
        else
            low[x] = min(low[x], dfn[y]);
    }
}

int f[18][N], d[N];
void build(int x, int fa)
{
    d[x] = d[fa] + 1;
    f[0][x] = fa;
    for (int i = 1; i < 18; ++i)
        f[i][x] = f[i - 1][f[i - 1][x]];
    for (int y : v[x])
        if (y != fa)
            build(y, x);
}
int lca(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    for (int i = 17; i >= 0; --i)
        if (d[f[i][x]] >= d[y])
            x = f[i][x];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    return f[0][x];
}

int main()
{
    int q;
    cin >> n >> m >> q;
    read();
    cnt = n;
    dfs(1, 0);
    build(1, 0);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        cout << (d[x] + d[y] - 2 * d[lca(x, y)]) / 2 - 1 << "\n";
    }
}
