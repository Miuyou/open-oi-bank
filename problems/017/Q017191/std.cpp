#include <bits/stdc++.h>
using namespace std;
const int N = 410;
int a[N], w[25];
long long c[N][N], f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int j = 0; j < m; ++j)
        cin >> w[j];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int l = 1; l <= n; ++l)
    {
        int t = a[l];
        for (int r = l; r <= n; ++r)
        {
            t &= a[r];
            for (int j = 0; j < m; ++j)
                if (t >> j & 1)
                    c[l][r] += w[j];
        }
        f[l][l] = c[l][l];
    }
    for (int d = 1; d < n; ++d)
        for (int l = 1, r = 1 + d; r <= n; ++l, ++r)
        {
            f[l][r] = 1LL << 60;
            for (int k = l; k < r; ++k)
                f[l][r] = min(f[l][r], f[l][k] + f[k + 1][r] - c[l][r]);
        }
    cout << f[1][n];
}
