#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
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

int main()
{
    int m;
    cin >> n >> m;
    while (m--)
    {
        int x, a, y, b;
        cin >> x >> a >> y >> b;
        clause(2 * x + a, 2 * y + b);
    }
    if (!check())
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        int x = 2 * i;
        v[x + 1].push_back(x);
        if (check())
            cout << 0;
        else
        {
            v[x + 1].pop_back();
            v[x].push_back(x + 1);
            cout << 1;
        }
    }
}
