#include <bits/stdc++.h>
using namespace std;
long long a[1510][1510];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    while (q--)
    {
        int x, y, u, v, t;
        scanf("%d%d%d%d%d", &x, &y, &u, &v, &t);
        a[x][y] += t;
        a[x][v + 1] -= t;
        a[u + 1][y] -= t;
        a[u + 1][v + 1] += t;
    }
    long long ans = LLONG_MIN;
    int c = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            a[i][j] += a[i - 1][j] + a[i][j - 1] - a[i - 1][j - 1];
            if (a[i][j] > ans)
            {
                ans = a[i][j];
                c = 0;
            }
            c += a[i][j] == ans;
        }
    cout << ans << " " << c;
}
