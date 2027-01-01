#include <bits/stdc++.h>
using namespace std;
const int N = 2510, mod = 1000000007;
int f[2][N], g[2][N];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a, t = i % 2;
        cin >> a;
        for (int j = 0; j <= k; ++j)
        {
            f[t][j] = (a & 4) ? f[1 - t][j] : 0;
            g[t][j] = (a & 4) ? g[1 - t][j] : 0;
            if (a & 2)
                f[t][j] = (f[t][j] + g[1 - t][j]) % mod;
            if ((a & 1) && j)
                g[t][j] = (g[t][j] + f[1 - t][j - 1]) % mod;
        }
    }
    cout << (f[n % 2][k] + g[n % 2][k]) % mod;
}
