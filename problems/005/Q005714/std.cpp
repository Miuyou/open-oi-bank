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

int a[N], d[N];
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[2 * i] >> a[2 * i + 1] >> d[i];
        for (int j = 1; j < i; ++j)
            for (int x = 2 * i; x <= 2 * i + 1; ++x)
                for (int y = 2 * j; y <= 2 * j + 1; ++y)
                    if (max(a[x], a[y]) < min(a[x] + d[i], a[y] + d[j]))
                        clause(x ^ 1, y ^ 1);
    }
    puts(check() ? "Yes" : "No");
}
