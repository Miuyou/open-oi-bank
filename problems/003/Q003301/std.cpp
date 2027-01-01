#include <bits/stdc++.h>
using namespace std;
const int N = 410;
const int mod = 1000000007;
int c[N], f[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i < n; ++i)
        f[i][i + 1] = 1;
    for (int len = 2; len < n; ++len)
    {
        for (int l = 1; l + len <= n; ++l)
        {
            int r = l + len;
            for (int k = l + 1; k < r; ++k)
            {
                if (c[l] == c[k] && c[k] == c[r])
                    continue;
                f[l][r] = (f[l][r] + 1LL * f[l][k] * f[k][r]) % mod;
            }
        }
    }
    cout << f[1][n];
}
