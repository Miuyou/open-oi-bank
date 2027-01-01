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
int cnt[N];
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
        int k, c;
        scanf("%d%d", &k, &c);
        vector<int> a(k);
        for (int &x : a)
            scanf("%d", &x);
        for (int x : a)
            cnt[x] = 1;
        a.push_back(1);
        build(a);
        int ans = 0, used = 0;
        for (int i = (int)a.size() - 1; i >= 1; --i)
        {
            int x = a[i], y = pa[x];
            if (cnt[x] == c)
                ans += d[x] - d[y];
            used += d[x] - d[y];
            cnt[y] += cnt[x];
        }
        if (c == 0)
            ans = n - 1 - used;
        printf("%d\n", ans);
        for (int x : a)
            cnt[x] = 0;
    }
}
