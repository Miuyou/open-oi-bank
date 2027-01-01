#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007, N = 1000010;
long long f[N], inv[N], s[N];
int main()
{
    int n, k, q;
    cin >> n >> k >> q;
    f[0] = inv[1] = 1;
    for (int i = 1; i <= n; ++i)
        f[i] = f[i - 1] * k % mod;
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            inv[i] = mod - mod / i * inv[mod % i] % mod;
        for (int j = i + i; j <= n; j += i)
        {
            f[j] -= f[i];
            if (f[j] < 0)
                f[j] += mod;
        }
        s[i] = s[i - 1];
        if (n % i == 0)
            s[i] = (s[i] + f[i] * inv[i]) % mod;
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%lld\n", (s[r] - s[l - 1] + mod) % mod);
    }
}
