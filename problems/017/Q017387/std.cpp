#include <bits/stdc++.h>
using namespace std;

const int mod = 998244353;
int f[4005], pw[4005];
int main()
{
    int n;
    cin >> n;
    f[0] = pw[0] = 1;
    for (int i = 1; i <= n; ++i)
        pw[i] = pw[i - 1] * 2 % mod;
    long long a = pw[n], b = a;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        long long s = 0;
        for (int j = i; j >= 0; --j)
        {
            if (j < l || j > r)
                f[j] = 0;
            else if (j)
                f[j] = (f[j] + f[j - 1]) % mod;
            s += f[j];
        }
        s = s % mod * pw[n - i] % mod;
        a = (a + s) % mod;
        b = (b + s * (2 * i + 1)) % mod;
    }
    cout << ((pw[n] * b - a * a) % mod + mod) % mod;
}
