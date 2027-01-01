#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int a[N][N];
long long f[N][N], g[N][N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= i; ++j)
            cin >> a[i][j];
    for (int j = 1; j <= n; ++j)
        f[n][j] = g[n][j] = a[n][j];
    for (int i = n - 1; i >= 1; --i)
    {
        for (int j = 1; j <= i; ++j)
        {
            f[i][j] = a[i][j] + max(f[i + 1][j], f[i + 1][j + 1]);
            long long x = max(g[i + 1][j], g[i + 1][j + 1]);
            if (i + 2 <= n)
                x = max(x, f[i + 2][j + 1] - c);
            g[i][j] = a[i][j] + x;
        }
    }
    cout << g[1][1];
}
