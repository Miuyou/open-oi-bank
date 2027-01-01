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
int a[N], mn[N], other[N], p[N], r[N], cnt[N];
int pref[N], suf[N];
long long sum[N];
void dfs(int x, int pre)
{
    dfn[x] = low[x] = ++tim;
    p[tim] = x;
    mn[x] = a[x];
    other[x] = INT_MAX;
    for (auto e : v[x])
    {
        if (e.id == pre)
            continue;
        int y = e.y;
        if (!dfn[y])
        {
            dfs(y, e.id);
            low[x] = min(low[x], low[y]);
            mn[x] = min(mn[x], mn[y]);
            if (low[y] >= dfn[x])
            {
                cnt[x]++;
                sum[x] += mn[y];
            }
            else
            {
                other[x] = min(other[x], mn[y]);
            }
        }
        else
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
    r[x] = tim;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    dfs(1, 0);
    pref[0] = suf[n + 1] = INT_MAX;
    for (int i = 1; i <= n; ++i)
        pref[i] = min(pref[i - 1], a[p[i]]);
    for (int i = n; i >= 1; --i)
        suf[i] = min(suf[i + 1], a[p[i]]);
    for (int x = 1; x <= n; ++x)
    {
        int l = dfn[x];
        if (x != 1)
        {
            cnt[x]++;
            sum[x] += min(other[x], min(pref[l - 1], suf[r[x] + 1]));
        }
        long long ans = 0;
        if (cnt[x] >= 2)
            ans = sum[x] + 1LL * (cnt[x] - 2) * min(pref[l - 1], suf[l + 1]);
        printf("%lld ", ans);
    }
}
