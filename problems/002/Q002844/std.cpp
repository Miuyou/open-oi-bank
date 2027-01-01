#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
struct edge
{
    int y, id;
};
vector<edge> v[N];
int dfn[N], low[N], tim;
int a, b, s[N], t[N];
bool ans[M];
void dfs(int x, int pre)
{
    dfn[x] = low[x] = ++tim;
    for (auto e : v[x])
    {
        int y = e.y;
        if (e.id == pre)
            continue;
        if (!dfn[y])
        {
            dfs(y, e.id);
            low[x] = min(low[x], low[y]);
            s[x] += s[y];
            t[x] += t[y];
            if (low[y] > dfn[x] && s[y] > 0 && s[y] < a && t[y] > 0 && t[y] < b)
                ans[e.id] = true;
        }
        else
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
}
int main()
{
    int n, m;
    cin >> n >> m >> a >> b;
    for (int i = 1; i <= a; ++i)
    {
        int x;
        scanf("%d", &x);
        s[x] = 1;
    }
    for (int i = 1; i <= b; ++i)
    {
        int x;
        scanf("%d", &x);
        t[x] = 1;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    dfs(1, 0);
    for (int i = 1; i <= m; ++i)
        putchar(ans[i] ? '1' : '0');
    puts("");
}
