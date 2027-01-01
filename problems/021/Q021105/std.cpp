#include <bits/stdc++.h>
using namespace std;
const int N = 510;
int a[N][N], d[N][N];
long long b[N][N];
int main()
{
    int n, m;
    long long h;
    cin >> n >> m >> h;
    long long l = 0, r = h;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            cin >> a[i][j] >> d[i][j];
            if (j > 1)
                b[i][j] = a[i][j - 1] - b[i][j - 1];
            else if (i > 1)
                b[i][j] = d[i - 1][j] - b[i - 1][j];
            long long v = b[i][j];
            if ((i + j) % 2 == 0)
            {
                l = max(l, -v);
                r = min(r, h - v);
            }
            else
            {
                l = max(l, v - h);
                r = min(r, v);
            }
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (j < m && b[i][j] + b[i][j + 1] != a[i][j])
                r = -1;
            if (i < n && b[i][j] + b[i + 1][j] != d[i][j])
                r = -1;
        }
    }
    cout << max(0LL, r - l + 1) << "\n";
}
