#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
int n, m, tot, vis[N], mat[N];
vector<int> v[N];
bool dfs(int x)
{
    for (int y : v[x])
    {
        if (vis[y] == tot)
            continue;
        vis[y] = tot;
        if (!mat[y] || dfs(mat[y]))
        {
            mat[y] = x;
            return true;
        }
    }
    return false;
}

int k, x[20010], y[20010], cnt;
void read()
{
    scanf("%d%d", &n, &k);
    m = n;
    while (k--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        ::x[++cnt] = x;
        ::y[cnt] = y;
    }
}
int solve()
{
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ++tot;
        if (dfs(i))
            ++ans;
    }
    return ans;
}

int dfn[N], low[N], st[N], top, c[N], num;
void tarjan(int x)
{
    dfn[x] = low[x] = ++tot;
    st[++top] = x;
    for (int p : v[x])
    {
        int y = mat[p];
        if (!dfn[y])
        {
            tarjan(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!c[y])
            low[x] = min(low[x], dfn[y]);
    }
    if (dfn[x] == low[x])
    {
        ++num;
        int y;
        do
        {
            y = st[top--];
            c[y] = num;
        } while (y != x);
    }
}
int main()
{
    read();
    if (solve() < n)
    {
        cout << -1;
        return 0;
    }
    tot = 0;
    for (int i = 1; i <= n; ++i)
        if (!dfn[i])
            tarjan(i);
    for (int i = 1; i <= cnt; ++i)
        cout << (c[x[i]] == c[mat[y[i]]]);
}
