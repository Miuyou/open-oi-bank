#include <bits/stdc++.h>
using namespace std;
const int N = 210;
long long f[N][N];
int main()
{
    int n, m, a, b;
    cin >> n >> m >> a >> b;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (i == j)
                continue;
            f[i][j] = 1e18;
            for (int k = 1; k < i; ++k)
                f[i][j] = min(f[i][j], f[k][j] + f[i - k][j] + a);
            for (int k = 1; k < j; ++k)
                f[i][j] = min(f[i][j], f[i][k] + f[i][j - k] + b);
        }
    }
    cout << f[n][m];
}
