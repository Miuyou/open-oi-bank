#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long a[5005], f[5005], inv[5005];
int main()
{
    int n;
    cin >> n;
    inv[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i];
        if (i > 1)
            inv[i] = mod - mod / i * inv[mod % i] % mod;
        long long t = f[i] * i % mod;
        for (int j = 1; j < i; ++j)
            t = (t - a[j] * f[i - j]) % mod;
        a[i] = (t + mod) % mod;
        cout << a[i] * inv[i] % mod << (i == n ? '\n' : ' ');
    }
}
