#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> g[N];
int col[N], f[N][2];
long long a[N], s[2];
void paint(int x, int fa)
{
    s[col[x]] ^= a[x];
    for (int y : g[x])
        if (y != fa)
        {
            col[y] = col[x] ^ 1;
            paint(y, x);
        }
}
int value(int x, int y, int c)
{
    if (col[x] == c)
        return (a[x] ^ s[c]) < a[x];
    long long d = (a[y] ^ s[c]) - a[y];
    return d > 0 && d <= a[x];
}
void init(int x, int fa)
{
    for (int y : g[x])
        if (y != fa)
        {
            for (int c = 0; c < 2; ++c)
                f[1][c] += value(y, x, c);
            init(y, x);
        }
}
void dfs(int x, int fa)
{
    for (int y : g[x])
        if (y != fa)
        {
            for (int c = 0; c < 2; ++c)
                f[y][c] = f[x][c] - value(y, x, c) + value(x, y, c);
            dfs(y, x);
        }
}
int main()
{
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        g[x].push_back(y);
        g[y].push_back(x);
    }
    paint(1, 0);
    init(1, 0);
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", f[i][col[i] ^ 1], i == n ? '\n' : ' ');
}
