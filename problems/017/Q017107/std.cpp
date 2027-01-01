#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 1000000007;
long long a[N], b[N], l[2 * N], r[2 * N];
int f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i] += a[i - 1];
    }
    for (int j = 1; j <= m; ++j)
    {
        cin >> b[j];
        b[j] += b[j - 1];
    }
    for (int t = 1; t <= n + m; ++t)
        cin >> l[t] >> r[t];
    f[0][0] = 1;
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= m; ++j)
        {
            int t = i + j;
            if (!t || a[i] + b[j] < l[t] || a[i] + b[j] > r[t])
                continue;
            if (i)
                f[i][j] = f[i - 1][j];
            if (j)
                f[i][j] = (f[i][j] + f[i][j - 1]) % mod;
        }
    cout << f[n][m];
}
