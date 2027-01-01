#include <bits/stdc++.h>
using namespace std;
int a[520][520], cnt;
void solve(int r, int c, int n, int x, int y)
{
    if (n == 1)
        return;
    int h = n / 2, id = ++cnt;
    int hole = 2 * (x >= r + h) + (y >= c + h);
    for (int i = 0; i < 4; ++i)
    {
        int u = r + i / 2 * h, v = c + i % 2 * h;
        int s = r + h - 1 + i / 2, t = c + h - 1 + i % 2;
        if (i == hole)
            solve(u, v, h, x, y);
        else
        {
            a[s][t] = id;
            solve(u, v, h, s, t);
        }
    }
}
int main()
{
    int n, x, y;
    cin >> n >> x >> y;
    solve(1, 1, n, x, y);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            printf("%d%c", a[i][j], j == n ? '\n' : ' ');
    }
}
