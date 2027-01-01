#include <bits/stdc++.h>
using namespace std;
const int N = 610;
int c[N][N], f[N];
int main()
{
    int n, m, p;
    cin >> n >> m >> p;
    for (int i = 0; i <= m; ++i)
    {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; ++j)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % p;
    }
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        for (int j = m; j >= l; --j)
            for (int k = l; k <= min(j, r); ++k)
                f[j] = (f[j] + 1LL * c[j][k] * f[j - k]) % p;
    }
    cout << f[m];
}
