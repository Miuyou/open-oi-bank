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
int id[N], cnt;
long long a[N], sum[N], cut[N], mx[N], all[N];
void dfs(int x, int pre)
{
    id[x] = cnt;
    sum[x] = a[x];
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
            sum[x] += sum[y];
            if (low[y] >= dfn[x])
            {
                cut[x] += sum[y];
                mx[x] = max(mx[x], sum[y]);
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
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    int p = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (dfn[i])
            continue;
        cnt++;
        dfs(i, 0);
        all[cnt] = sum[i];
        if (!p || all[cnt] > all[p])
        {
            r = p;
            p = cnt;
        }
        else if (!r || all[cnt] > all[r])
        {
            r = cnt;
        }
    }
    long long best = 1LL << 60;
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int j = id[i];
        long long z = max(mx[i], all[j] - a[i] - cut[i]);
        z = max(z, all[j == p ? r : p]);
        if (z < best)
        {
            best = z;
            ans = i;
        }
    }
    cout << ans << " " << best;
}
