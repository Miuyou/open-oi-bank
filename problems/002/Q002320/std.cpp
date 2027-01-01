#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int a[N][N], f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            cin >> a[i][j];
            if (i == 1 && j == 1)
                continue;
            f[i][j] = 1000000000;
            if (i > 1)
                f[i][j] = max(f[i - 1][j], abs(a[i][j] - a[i - 1][j]));
            if (j > 1)
                f[i][j] = min(f[i][j], max(f[i][j - 1], abs(a[i][j] - a[i][j - 1])));
        }
    }
    cout << f[n][m];
}
