#include <bits/stdc++.h>
using namespace std;
const int N = 2010, mod = 1000000007;
int n, m, a[N], b[N], f[N][N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> b[i];
    f[0][0] = 1;
    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; j <= m; ++j)
        {
            if (!i && !j)
                continue;
            long long s = 0;
            if (i && j >= a[i])
                s += f[i - 1][j];
            if (j && i >= b[j])
                s += f[i][j - 1];
            if (i && j && j - 1 >= a[i] && i - 1 >= b[j])
                s += f[i - 1][j - 1];
            f[i][j] = s % mod;
        }
    }
    cout << f[n][m];
}
