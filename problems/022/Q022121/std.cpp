#include <bits/stdc++.h>
using namespace std;

const int N = 405, mod = 998244353;
int a[N], p[N], f[N][N], c[N][N];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= n; i++)
    {
        int x;
        cin >> x;
        p[x] = i;
    }
    for (int i = 0; i <= n; i++)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; j++)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % mod;
    }
    for (int l = n; l >= 1; l--)
    {
        f[l][l] = 1;
        int lo = p[a[l]], hi = lo;
        for (int r = l + 1; r <= n; r++)
        {
            lo = min(lo, p[a[r]]);
            hi = max(hi, p[a[r]]);
            if (hi - lo != r - l)
                continue;
            for (int k = l; k < r; k++)
            {
                long long t = 1LL * f[l][k] * f[k + 1][r] % mod;
                f[l][r] = (f[l][r] + t * c[r - l - 1][k - l]) % mod;
            }
        }
    }
    cout << f[1][n] << "\n";
    return 0;
}
