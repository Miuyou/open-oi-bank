#include <bits/stdc++.h>
using namespace std;
int n, m, q;
char a[610][610];
int countBox(int i, int j)
{
    if (i < 1 || i >= n || j < 1 || j >= m)
        return 0;
    int c = 0;
    for (int x = i; x <= i + 1; ++x)
    {
        for (int y = j; y <= j + 1; ++y)
            c += a[x][y] == '.';
    }
    if (c == 4)
        return 4;
    return c == 3;
}
int around(int x, int y)
{
    int t = 0;
    for (int i = x - 1; i <= x; ++i)
    {
        for (int j = y - 1; j <= y; ++j)
            t += countBox(i, j);
    }
    return t;
}
int main()
{
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    int ans = 0;
    for (int i = 1; i < n; ++i)
    {
        for (int j = 1; j < m; ++j)
            ans += countBox(i, j);
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        ans -= around(x, y);
        a[x][y] = a[x][y] == '.' ? '#' : '.';
        ans += around(x, y);
        cout << ans << "\n";
    }
}
