#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 300010;
int n, m, dfn[N], low[N], tot;
struct edge
{
    int y, id;
};
vector<edge> v[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
}

int c[N], s[N], d[N], cnt;
bool cut[M];
void dfs(int x, int from)
{
    dfn[x] = low[x] = ++tot;
    for (auto [y, id] : v[x])
        if (id != from)
        {
            if (!dfn[y])
            {
                dfs(y, id);
                low[x] = min(low[x], low[y]);
                if (low[y] > dfn[x])
                    cut[id] = 1;
            }
            else
                low[x] = min(low[x], dfn[y]);
        }
}
void paint(int x)
{
    c[x] = cnt;
    s[cnt]++;
    for (auto [y, id] : v[x])
    {
        if (cut[id])
            d[cnt]++;
        else if (!c[y])
            paint(y);
    }
}
int main()
{
    cin >> n >> m;
    read();
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        if (!c[i])
        {
            ++cnt;
            paint(i);
        }
    long long ways = 1;
    int ans = 0;
    for (int i = 1; i <= cnt; ++i)
        if (d[i] <= 1)
        {
            ++ans;
            ways = ways * s[i] % 998244353;
        }
    cout << ans << " " << ways;
}
