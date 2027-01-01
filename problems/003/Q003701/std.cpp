#include <bits/stdc++.h>
using namespace std;
const int N = 4000 + 10;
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
struct Rule
{
    int x, y;
    char a, b;
} e[8010];
char s[N], c[N][2];
void init(int n, int mask)
{
    cnt = tim = top = 0;
    for (int i = 2; i <= 2 * n + 1; ++i)
    {
        v[i].clear();
        dfn[i] = id[i] = 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        char w = s[i];
        if (w == '?')
        {
            w = "RG"[mask & 1];
            mask >>= 1;
        }
        int j = 0;
        for (char d : string("RGB"))
        {
            if (d != w)
                c[i][j++] = d;
        }
    }
}
int main()
{
    int n, m;
    cin >> n >> m >> (s + 1);
    int k = count(s + 1, s + n + 1, '?');
    for (int i = 1; i <= m; ++i)
        cin >> e[i].x >> e[i].a >> e[i].y >> e[i].b;
    for (int mask = 0; mask < (1 << k); ++mask)
    {
        init(n, mask);
        for (int i = 1; i <= m; ++i)
        {
            auto [x, y, a, b] = e[i];
            for (int p = 0; p <= 1; ++p)
            {
                for (int q = 0; q <= 1; ++q)
                {
                    if (c[x][p] == a && c[y][q] != b)
                        ban(2 * x + p, 2 * y + q);
                }
            }
        }
        if (solve(n))
        {
            for (int i = 1; i <= n; ++i)
                putchar(c[i][value(i)]);
            return 0;
        }
    }
    cout << "NO";
}
