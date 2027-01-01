#include <bits/stdc++.h>
using namespace std;
const int N = 320000 + 10;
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
void ban(int x, int y)
{
    v[x].push_back(y ^ 1);
    v[y].push_back(x ^ 1);
}
bool solve(int n)
{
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
int value(int x)
{
    return id[2 * x + 1] < id[2 * x];
}
int B, one;
int ge(int i, int t)
{
    if (t <= 0)
        return one;
    if (t > B)
        return one ^ 1;
    return 2 * ((i - 1) * B + t) + 1;
}
int main()
{
    int n, m;
    cin >> n >> m >> B;
    one = 2 * (n * B + 1) + 1;
    ban(one ^ 1, one ^ 1);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j < B; ++j)
            ban(ge(i, j + 1), ge(i, j) ^ 1);
    }
    for (int t = 1; t <= m; ++t)
    {
        int i, j, a, b;
        cin >> i >> j >> a >> b;
        for (int k = 0; k <= B; ++k)
        {
            ban(ge(i, k), ge(j, b - k + 1));
            ban(ge(i, k + 1) ^ 1, ge(j, a - k) ^ 1);
        }
    }
    if (!solve(n * B + 1))
    {
        cout << "NO";
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        int x = 0;
        for (int j = 1; j <= B; ++j)
            x += value((i - 1) * B + j);
        cout << x << " ";
    }
}
