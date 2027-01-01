#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[305][305];
long long s[305];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        s[i] = s[i - 1] + x;
        f[i][i] = 1;
    }
    for (int len = 2; len <= n; ++len)
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            long long x = s[r] - s[l - 1];
            if (x < -2147483648LL || x > 2147483647)
                continue;
            for (int k = l; k < r; ++k)
                f[l][r] = (f[l][r] + 1LL * f[l][k] * f[k + 1][r]) % mod;
        }
    cout << f[1][n];
}
