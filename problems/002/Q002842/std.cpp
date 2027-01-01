#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int dfn[N], low[N], id[N], st[N];
int tim, top, cnt;
void dfs(int x)
{
    dfn[x] = low[x] = ++tim;
    st[++top] = x;
    for (int y : v[x])
    {
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!id[y])
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
    if (dfn[x] != low[x])
        return;
    cnt++;
    while (true)
    {
        int y = st[top--];
        id[y] = cnt;
        if (y == x)
            break;
    }
}
multiset<int> cost[N];
int a[N];
long long value(int x)
{
    auto it = cost[x].begin();
    long long ans = *it;
    if (++it != cost[x].end())
        ans += *it;
    return ans;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= n; ++i)
        cost[id[i]].insert(a[i]);
    long long ans = 0;
    for (int i = 1; i <= cnt; ++i)
        ans += value(i);
    while (q--)
    {
        int x, w;
        scanf("%d%d", &x, &w);
        int p = id[x];
        ans -= value(p);
        cost[p].erase(cost[p].find(a[x]));
        a[x] = w;
        cost[p].insert(w);
        ans += value(p);
        printf("%lld\n", ans);
    }
}
