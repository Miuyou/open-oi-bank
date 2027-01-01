#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long s = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            s = s * a % mod;
    return s;
}
const int N = 410;
int d[N], c[N];
long long f[N][N], inv[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> d[i] >> c[i];
    for (int len = 1; len <= n; ++len)
    {
        inv[len] = power(len, mod - 2);
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            long long s = 0;
            for (int i = l; i <= r; ++i)
            {
                s += len * c[i];
                if (i - d[i] > l)
                    s += f[l][i - d[i] - 1];
                if (i + d[i] < r)
                    s += f[i + d[i] + 1][r];
            }
            f[l][r] = s % mod * inv[len] % mod;
        }
    }
    cout << f[1][n];
}
