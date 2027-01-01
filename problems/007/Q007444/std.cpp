#include <bits/stdc++.h>
using namespace std;
const long long mod = 998244353;
int s;
long long c[6], q[16], p[16], a[16], f[200005], inv[200005];
int main()
{
    cin >> s;
    for (int d = 1; d <= 5; ++d)
        cin >> c[d];
    q[0] = 1;
    for (int d = 1; d <= 5; ++d)
        for (int j = 15; j >= d; --j)
            q[j] = (q[j] + q[j - d]) % mod;
    for (int d = 1; d <= 5; ++d)
    {
        memset(a, 0, sizeof a);
        a[0] = 1;
        for (int e = 1; e <= 5; ++e)
            if (e != d)
                for (int j = 15; j >= e; --j)
                    a[j] = (a[j] + a[j - e]) % mod;
        for (int j = 0; j + d <= 15; ++j)
            p[j + d - 1] = (p[j + d - 1] + a[j] * c[d] % mod * d) % mod;
    }
    f[0] = 1;
    inv[1] = 1;
    for (int i = 2; i <= s; ++i)
        inv[i] = mod - mod / i * inv[mod % i] % mod;
    for (int i = 1; i <= s; ++i)
    {
        long long v = 0;
        for (int j = 0; j < 15 && j < i; ++j)
            v = (v + p[j] * f[i - 1 - j]) % mod;
        for (int j = 1; j <= 15 && j <= i; ++j)
            v = (v - q[j] * (i - j) % mod * f[i - j]) % mod;
        f[i] = (v + mod) * inv[i] % mod;
    }
    cout << f[s] << '\n';
}
