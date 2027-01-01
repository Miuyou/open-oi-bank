#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int f[18][N], d[N], dfn[N], r[N], tim;
void dfs(int x)
{
    dfn[x] = ++tim;
    d[x] = d[f[0][x]] + 1;
    for (int j = 1; j < 18; ++j)
        f[j][x] = f[j - 1][f[j - 1][x]];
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
const int mod = 1000000007;
const int inf = 1000000000;
int col[N], cost[N][3], ways[N][3];
void combine(int x, int y, int c)
{
    if (cost[y][c] == inf)
        return;
    int a = cost[x][c], b = cost[x][3 - c] + 1;
    int cnt = 0;
    if (a <= b)
        cnt = ways[x][c];
    if (b <= a)
        cnt = (cnt + 1LL * ways[x][3 - c] * (d[x] - d[y])) % mod;
    cost[y][c] += min(a, b);
    ways[y][c] = 1LL * ways[y][c] * cnt % mod;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &f[0][i]);
        v[f[0][i]].push_back(i);
    }
    dfs(1);
    while (q--)
    {
        int k;
        scanf("%d", &k);
        vector<int> a(k);
        for (int &x : a)
        {
            scanf("%d", &x);
            scanf("%d", &col[x]);
        }
        build(a);
        for (int x : a)
        {
            for (int c = 1; c <= 2; ++c)
            {
                bool ok = !col[x] || col[x] == c;
                cost[x][c] = ok ? 0 : inf;
                ways[x][c] = ok;
            }
            col[x] = 0;
        }
        for (int i = (int)a.size() - 1; i >= 1; --i)
        {
            int x = a[i];
            combine(x, pa[x], 1);
            combine(x, pa[x], 2);
        }
        int s = a[0], best = min(cost[s][1], cost[s][2]), cnt = 0;
        for (int c = 1; c <= 2; ++c)
        {
            if (cost[s][c] == best)
                cnt = (cnt + ways[s][c]) % mod;
        }
        printf("%d %d\n", best, cnt);
    }
}
