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
int k, ans;
long long sum[N];
void dfs(int x, int pre)
{
    dfn[x] = low[x] = ++tim;
    for (auto e : v[x])
    {
        if (e.id == pre)
            continue;
        int y = e.y;
        if (!dfn[y])
        {
            dfs(y, e.id);
            low[x] = min(low[x], low[y]);
            sum[x] += sum[y];
            if (low[y] > dfn[x] && sum[y] % k == 0)
                ans++;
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
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &sum[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    dfs(1, 0);
    cout << (sum[1] % k ? -1 : ans);
}
