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

int main()
{
    int m;
    cin >> n >> m;
    while (m--)
    {
        int a[3];
        for (int &x : a)
        {
            cin >> x;
            x = 2 * abs(x) + (x > 0);
        }
        for (int i = 0; i < 3; ++i)
            clause(a[i], a[(i + 1) % 3]);
    }
    puts(check() ? "Yes" : "No");
}
