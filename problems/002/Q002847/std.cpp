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
int a[M], w[M];
char ans[M];
long long cost;
void dfs(int x)
{
    dfn[x] = low[x] = ++tim;
    for (auto e : v[x])
    {
        int i = e.id, y = e.y;
        if (ans[i])
            continue;
        ans[i] = (a[i] == x ? 'F' : 'R');
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
            if (low[y] > dfn[x])
            {
                ans[i] = 'B';
                cost += w[i];
            }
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
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d%d", &x, &y, &w[i]);
        a[i] = x;
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    dfs(1);
    cout << cost << "\n"
         << ans + 1;
}
