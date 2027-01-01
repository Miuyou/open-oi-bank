#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
int f[N][19], w[N][19], dfn[N], ed[N], dep[N], tot;
int st[N], p[N], cost[N];
bool mark[N];
long long g[N][2];
vector<int> v[N];
void dfs(int x)
{
    dfn[x] = ++tot;
    for (int y : v[x])
        dfs(y);
    ed[x] = tot;
}
bool cmp(int x, int y)
{
    return dfn[x] < dfn[y];
}
bool anc(int x, int y)
{
    return dfn[x] <= dfn[y] && dfn[y] <= ed[x];
}
int lca(int x, int y)
{
    if (anc(x, y))
        return x;
    if (anc(y, x))
        return y;
    for (int i = 18; i >= 0; --i)
    {
        if (f[x][i] && !anc(f[x][i], y))
            x = f[x][i];
    }
    return f[x][0];
}
int get(int x, int y)
{
    int ans = 1000000000;
    for (int i = 18; i >= 0; --i)
    {
        if (dep[x] - dep[y] >= (1 << i))
        {
            ans = min(ans, w[x][i]);
            x = f[x][i];
        }
    }
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i][0];
        if (i > 1)
            v[f[i][0]].push_back(i);
        dep[i] = dep[f[i][0]] + 1;
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i][0];
        for (int j = 1; j <= 18; ++j)
        {
            int t = f[i][j - 1];
            f[i][j] = f[t][j - 1];
            w[i][j] = min(w[i][j - 1], w[t][j - 1]);
        }
    }
    dfs(1);
    while (q--)
    {
        int k;
        cin >> k;
        vector<int> a(k);
        for (int &x : a)
        {
            cin >> x;
            mark[x] = 1;
        }
        sort(a.begin(), a.end(), cmp);
        for (int i = 1; i < k; ++i)
            a.push_back(lca(a[i - 1], a[i]));
        a.push_back(1);
        sort(a.begin(), a.end(), cmp);
        a.erase(unique(a.begin(), a.end()), a.end());
        int top = 0;
        for (int x : a)
        {
            while (top && !anc(st[top], x))
                --top;
            if (top)
            {
                p[x] = st[top];
                cost[x] = get(x, p[x]);
            }
            st[++top] = x;
            g[x][0] = mark[x] ? inf : 0;
            g[x][1] = mark[x] ? 0 : inf;
            mark[x] = 0;
        }
        for (int i = (int)a.size() - 1; i >= 1; --i)
        {
            int y = a[i], x = p[y];
            long long t = min(g[y][0], g[y][1] + cost[y]);
            g[x][1] = min({inf, g[x][1] + t, g[x][0] + g[y][1]});
            g[x][0] = min(inf, g[x][0] + t);
        }
        cout << min(g[1][0], g[1][1]) << "\n";
    }
}
