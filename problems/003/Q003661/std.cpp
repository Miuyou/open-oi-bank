#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int f[18][N], d[N], dfn[N], r[N], tim;
int low[18][N];
void dfs(int x)
{
    dfn[x] = ++tim;
    d[x] = d[f[0][x]] + 1;
    for (int j = 1; j < 18; ++j)
    {
        int p = f[j - 1][x];
        f[j][x] = f[j - 1][p];
        low[j][x] = min(low[j - 1][x], low[j - 1][p]);
    }
    for (int y : v[x])
        dfs(y);
    r[x] = tim;
}
bool cmp(int x, int y)
{
    return dfn[x] < dfn[y];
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
    {
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    }
    return f[0][x];
}
int cheapest(int x, int y)
{
    int ans = 1000000000;
    for (int j = 17; j >= 0; --j)
    {
        if (d[f[j][x]] < d[y])
            continue;
        ans = min(ans, low[j][x]);
        x = f[j][x];
    }
    return ans;
}
int pa[N];
void build(vector<int> &a)
{
    int k = (int)a.size();
    sort(a.begin(), a.end(), cmp);
    for (int i = 1; i < k; ++i)
        a.push_back(lca(a[i - 1], a[i]));
    sort(a.begin(), a.end(), cmp);
    a.erase(unique(a.begin(), a.end()), a.end());
    vector<int> st;
    for (int x : a)
    {
        while (!st.empty() && r[st.back()] < dfn[x])
            st.pop_back();
        pa[x] = st.empty() ? 0 : st.back();
        st.push_back(x);
    }
}
const long long inf = 1LL << 60;
long long cost[N][2];
int mark[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d%d", &f[0][i], &low[0][i]);
        v[f[0][i]].push_back(i);
    }
    dfs(1);
    while (q--)
    {
        int k;
        scanf("%d", &k);
        vector<int> a(k);
        for (int &x : a)
            scanf("%d", &x);
        for (int x : a)
            mark[x] = 1;
        build(a);
        for (int x : a)
        {
            cost[x][mark[x]] = 0;
            cost[x][mark[x] ^ 1] = inf;
        }
        for (int i = (int)a.size() - 1; i >= 1; --i)
        {
            int x = a[i], y = pa[x];
            long long val = min(cost[x][0], cost[x][1]) + cheapest(x, y);
            long long g[2] = {inf, inf};
            for (int j = 0; j <= 1; ++j)
            {
                g[j] = min(g[j], cost[y][j] + val);
                for (int t = 0; t + j <= 1; ++t)
                    g[t + j] = min(g[t + j], cost[y][j] + cost[x][t]);
            }
            cost[y][0] = g[0];
            cost[y][1] = g[1];
        }
        printf("%lld\n", min(cost[a[0]][0], cost[a[0]][1]));
        for (int x : a)
            mark[x] = 0;
    }
}
