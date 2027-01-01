#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long a[4005], s[4005], c[4005], inv[4005];
int main()
{
    int n;
    cin >> n;
    inv[1] = c[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i] = a[i] * i % mod;
        if (i > 1)
            inv[i] = mod - mod / i * inv[mod % i] % mod;
        for (int j = 1; j <= i; ++j)
        {
            s[i] = (s[i] + a[j] * c[i - j]) % mod;
            c[i] = (c[i] - a[j] * s[i - j]) % mod;
        }
        s[i] = s[i] * inv[i] % mod;
        c[i] = (c[i] + mod) * inv[i] % mod;
    }
    for (int i = 0; i <= n; ++i)
        cout << s[i] << (i == n ? '\n' : ' ');
    for (int i = 0; i <= n; ++i)
        cout << c[i] << (i == n ? '\n' : ' ');
}
