#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, tot, cnt, top, dfn[N], low[N], st[N], col[N];
vector<int> v[N];
void dfs(int x)
{
    dfn[x] = low[x] = ++tot;
    st[++top] = x;
    for (int y : v[x])
    {
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!col[y])
            low[x] = min(low[x], dfn[y]);
    }
    if (dfn[x] == low[x])
    {
        ++cnt;
        while (1)
        {
            int y = st[top--];
            col[y] = cnt;
            if (y == x)
                break;
        }
    }
}

void clause(int x, int y)
{
    v[x ^ 1].push_back(y);
    v[y ^ 1].push_back(x);
}
bool check()
{
    tot = top = cnt = 0;
    for (int i = 2; i <= 2 * n + 1; ++i)
        dfn[i] = col[i] = 0;
    for (int i = 2; i <= 2 * n + 1; ++i)
        if (!dfn[i])
            dfs(i);
    for (int i = 1; i <= n; ++i)
        if (col[2 * i] == col[2 * i + 1])
            return false;
    return true;
}

int x[N], y[N];
bool can(int k)
{
    for (int i = 2; i <= 2 * n + 1; ++i)
        v[i].clear();
    for (int i = 1; i <= k; ++i)
        clause(x[i], y[i]);
    return check();
}
int main()
{
    int m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; ++i)
    {
        int a, b;
        scanf("%d%d%d%d", &x[i], &a, &y[i], &b);
        x[i] = x[i] * 2 + a;
        y[i] = y[i] * 2 + b;
    }
    int l = 0, r = m;
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (can(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
