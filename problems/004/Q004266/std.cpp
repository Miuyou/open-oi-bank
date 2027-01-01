#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long a[5005], f[5005], inv[5005];
int main()
{
    int n;
    cin >> n;
    f[0] = inv[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i] = a[i] * i % mod;
        if (i > 1)
            inv[i] = mod - mod / i * inv[mod % i] % mod;
        for (int j = 1; j <= i; ++j)
            f[i] = (f[i] + a[j] * f[i - j]) % mod;
        f[i] = f[i] * inv[i] % mod;
    }
    for (int i = 0; i <= n; ++i)
        cout << f[i] << (i == n ? '\n' : ' ');
}
