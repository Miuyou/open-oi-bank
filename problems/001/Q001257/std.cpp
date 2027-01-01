#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
char a[N][N];
int dx[5] = {-1, 0, 1, 0, 0}, dy[5] = {0, 1, 0, -1, 0};
int get(int x, int y)
{
    if (a[x][y] != '1')
        return 0;
    int s = 0;
    for (int i = 0; i < 4; ++i)
        s += a[x + dx[i]][y + dy[i]] == '1';
    return s == 1;
}
int main()
{
    int n, m, q, ans = 0;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            ans += get(i, j);
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        for (int i = 0; i < 5; ++i)
            ans -= get(x + dx[i], y + dy[i]);
        a[x][y] = a[x][y] == '1' ? '0' : '1';
        for (int i = 0; i < 5; ++i)
            ans += get(x + dx[i], y + dy[i]);
        cout << ans << "\n";
    }
}
