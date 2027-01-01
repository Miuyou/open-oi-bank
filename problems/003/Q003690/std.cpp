#include <bits/stdc++.h>
using namespace std;
const int N = 3000 + 10;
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
int a[N], b[N];
int code(int x)
{
    return 2 * abs(x) + (x > 0);
}
bool check(int n, int m, int skip)
{
    tim = top = cnt = 0;
    for (int i = 2; i <= 2 * n + 1; ++i)
    {
        dfn[i] = id[i] = 0;
        v[i].clear();
    }
    for (int i = 1; i <= m; ++i)
    {
        if (i == skip)
            continue;
        v[a[i] ^ 1].push_back(b[i]);
        v[b[i] ^ 1].push_back(a[i]);
    }
    for (int i = 2; i <= 2 * n + 1; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (id[2 * i] == id[2 * i + 1])
            return false;
    }
    return true;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        a[i] = code(x);
        b[i] = code(y);
    }
    for (int i = 1; i <= m; ++i)
        putchar(check(n, m, i) ? '1' : '0');
}
