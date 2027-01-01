#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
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
const int M = 200000 + 10;
int n, m, x[M], y[M], w[M], a[N];
bool in[N];
string permit, ans;
bool check(int lim)
{
    tim = top = cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        dfn[i] = id[i] = 0;
        in[i] = false;
        v[i].clear();
    }
    for (int i = 1; i <= m; ++i)
    {
        if (w[i] - a[y[i]] <= lim)
            v[x[i]].push_back(y[i]);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j : v[i])
        {
            if (id[i] != id[j])
                in[id[j]] = true;
        }
    }
    int k = 0;
    for (int i = 1; i <= cnt; ++i)
    {
        if (in[i])
            continue;
        if (k)
            return false;
        k = i;
    }
    ans = string(n, '0');
    bool ok = false;
    for (int i = 1; i <= n; ++i)
    {
        if (id[i] == k && permit[i - 1] == '1')
        {
            ans[i - 1] = '1';
            ok = true;
        }
    }
    return ok;
}
int main()
{
    cin >> n >> m >> permit;
    fill(a + 1, a + n + 1, INT_MAX);
    int l = 0, r = 0;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &x[i], &y[i], &w[i]);
        a[y[i]] = min(a[y[i]], w[i]);
        r = max(r, w[i]);
    }
    if (!check(r))
    {
        cout << -1;
        return 0;
    }
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    check(l);
    cout << l << "\n"
         << ans;
}
