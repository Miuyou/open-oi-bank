#include <bits/stdc++.h>
using namespace std;
long long c[505][505], pw[250005], f[505];
int main()
{
    int n, m;
    cin >> n >> m;
    pw[0] = c[0][0] = f[0] = 1 % m;
    for (int i = 1; i <= n * n; ++i)
        pw[i] = 2 * pw[i - 1] % m;
    for (int i = 1; i <= n; ++i)
    {
        c[i][0] = 1 % m;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % m;
        for (int k = 1; k <= i; ++k)
        {
            long long x = c[i][k] * pw[k * (i - k)] % m * f[i - k] % m;
            if (k & 1)
                f[i] = (f[i] + x) % m;
            else
                f[i] = (f[i] - x + m) % m;
        }
    }
    cout << f[n];
}
