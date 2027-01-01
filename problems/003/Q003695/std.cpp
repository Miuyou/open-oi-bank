#include <bits/stdc++.h>
using namespace std;
const int N = 40000 + 10;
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
struct Record
{
    string op;
    int x, y, z;
    int calc(int a, int b)
    {
        if (op == "AND")
            return a & b;
        if (op == "OR")
            return a | b;
        return a ^ b;
    }
} e[N];
int ans[N];
void clear(int n)
{
    cnt = tim = top = 0;
    for (int i = 2; i <= 2 * n + 1; ++i)
    {
        v[i].clear();
        dfn[i] = id[i] = 0;
    }
}
int main()
{
    int n, m, b;
    cin >> n >> m >> b;
    for (int i = 1; i <= m; ++i)
        cin >> e[i].op >> e[i].x >> e[i].y >> e[i].z;
    for (int k = 0; k < b; ++k)
    {
        clear(n);
        for (int i = 1; i <= m; ++i)
        {
            int bit = e[i].z >> k & 1;
            for (int a = 0; a <= 1; ++a)
            {
                for (int c = 0; c <= 1; ++c)
                {
                    if (e[i].calc(a, c) != bit)
                        ban(2 * e[i].x + a, 2 * e[i].y + c);
                }
            }
        }
        if (!solve(n))
        {
            cout << "NO";
            return 0;
        }
        for (int i = 1; i <= n; ++i)
            ans[i] |= value(i) << k;
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << " ";
}
