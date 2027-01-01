#include <bits/stdc++.h>
using namespace std;
const int N = 1005;
struct Node
{
    long long t, d;
    int w;
} a[N], b[N];
long long f[N][N][2];
int main()
{
    int n, m, x, y;
    cin >> n >> m >> x >> y;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].t >> a[i].d >> a[i].w;
        a[i].t += a[i - 1].t;
    }
    for (int j = 1; j <= m; ++j)
    {
        cin >> b[j].t >> b[j].d >> b[j].w;
        b[j].t += b[j - 1].t;
    }
    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; j <= m; ++j)
        {
            if (!i && !j)
                continue;
            long long t = a[i].t + b[j].t;
            f[i][j][0] = f[i][j][1] = -(1LL << 60);
            if (i)
                f[i][j][0] = max(f[i - 1][j][0], f[i - 1][j][1] - y) + (t <= a[i].d ? a[i].w : 0);
            if (j)
                f[i][j][1] = max(f[i][j - 1][1], f[i][j - 1][0] - x) + (t <= b[j].d ? b[j].w : 0);
        }
    }
    cout << max(f[n][m][0], f[n][m][1]);
}
