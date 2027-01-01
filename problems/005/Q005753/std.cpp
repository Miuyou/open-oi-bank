#include <bits/stdc++.h>
using namespace std;
const int N = 360, p = 998244353;
int c[N][N];
long long f[N], g[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i <= n; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % p;
    }
    f[0] = 1;
    for (int i = 1, l, r; i <= n; ++i)
    {
        cin >> l >> r;
        fill(g, g + n, 0);
        for (int j = 0; j <= n - 2; ++j)
            if (f[j])
            {
                for (int k = l - 1; k <= r - 1 && k + j <= n - 2; ++k)
                    g[k + j] = (g[k + j] + f[j] * c[j + k][k]) % p;
            }
        copy(g, g + n, f);
    }
    cout << f[n - 2];
}
