#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10, mod = 1000000007;
int f[N][N];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        long long a, b;
        cin >> a >> b;
        for (int j = 0; j <= min(i, k); ++j)
        {
            f[i][j] = a * f[i - 1][j] % mod;
            if (j)
                f[i][j] = (f[i][j] + b * f[i - 1][j - 1]) % mod;
        }
    }
    cout << f[n][k] << '\n';
}
