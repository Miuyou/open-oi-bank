#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int a[N][N];
long long x[N][N];
int main()
{
    int n, m, h, w;
    cin >> n >> m >> h >> w;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            long long v = a[i][j] - a[i - 1][j] - a[i][j - 1] + a[i - 1][j - 1];
            if (i > h)
                v += x[i - h][j];
            if (j > w)
                v += x[i][j - w];
            if (i > h && j > w)
                v -= x[i - h][j - w];
            if (v && (i + h - 1 > n || j + w - 1 > m))
            {
                cout << -1;
                return 0;
            }
            x[i][j] = v;
            ans += abs(v);
        }
    cout << ans;
}
