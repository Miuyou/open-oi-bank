#include <bits/stdc++.h>
using namespace std;
long long c[505][505], a[505], f[505];
int main()
{
    int n, m;
    cin >> n >> m;
    a[0] = c[0][0] = 1 % m;
    long long pw = 1 % m;
    for (int i = 1; i <= n; ++i)
    {
        a[i] = a[i - 1] * pw % m;
        pw = pw * 2 % m;
        c[i][0] = 1 % m;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % m;
        f[i] = a[i];
        for (int t = 1; t < i; ++t)
        {
            long long x = c[i - 1][t - 1] * f[t] % m * a[i - t] % m;
            f[i] = (f[i] - x + m) % m;
        }
    }
    cout << f[n];
}
