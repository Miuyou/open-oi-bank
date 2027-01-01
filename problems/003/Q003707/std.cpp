#include <bits/stdc++.h>
using namespace std;
const int N = 800 + 10;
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
struct rule
{
    int x, y, t;
} e[10010];
long long d[N][2], c;
int n, m;
bool check(long long limit)
{
    tim = top = cnt = 0;
    for (int i = 2; i <= 2 * n + 1; ++i)
    {
        v[i].clear();
        dfn[i] = id[i] = 0;
    }
    for (int i = 1; i <= m; ++i)
    {
        auto [x, y, t] = e[i];
        for (int a = 0; a <= 1; ++a)
            ban(2 * x + a, 2 * y + (a ^ t ^ 1));
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j < i; ++j)
        {
            for (int a = 0; a <= 1; ++a)
            {
                for (int b = 0; b <= 1; ++b)
                {
                    long long cost = d[i][a] + d[j][b] + (a == b ? 0 : c);
                    if (cost > limit)
                        ban(2 * i + a, 2 * j + b);
                }
            }
        }
    }
    return solve(n);
}
int main()
{
    cin >> n >> m >> c;
    long long l = 0, r = c;
    for (int i = 1; i <= n; ++i)
    {
        cin >> d[i][0] >> d[i][1];
        r = max(r, max(d[i][0], d[i][1]));
    }
    r *= 3;
    for (int i = 1; i <= m; ++i)
        cin >> e[i].x >> e[i].y >> e[i].t;
    if (!check(r))
    {
        cout << -1;
        return 0;
    }
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
