#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
int n, m, d[N], c[N];
bool a[N][N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        a[x][y] = a[y][x] = 1;
        d[x]++;
        d[y]++;
    }
    int p = 0;
    for (int i = 1; i <= n; ++i)
        if (d[i] != n - 1)
            p = i;
    if (!p)
    {
        int t = 2;
        for (int i = 1; i <= n; ++i)
            t = t * 2 % 998244353;
        cout << t - 1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] == n - 1)
            c[i] = 2;
        else
            c[i] = (i == p || a[p][i]) ? 1 : 3;
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j < i; ++j)
            if (a[i][j] != (abs(c[i] - c[j]) <= 1))
            {
                puts("0");
                return 0;
            }
    cout << 2;
}
