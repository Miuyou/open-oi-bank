#include <bits/stdc++.h>
using namespace std;
long long f[5010], s[5010];
int main()
{
    int n, q, mod;
    cin >> n >> q >> mod;
    f[0] = 1 % mod;
    for (int i = 1; i < n; ++i)
        for (int j = 0; j < i; ++j)
            f[i] = (f[i] + f[j] * f[i - 1 - j]) % mod;
    for (int i = 1; i <= n; ++i)
        s[i] = (s[i - 1] + f[i - 1] * f[n - i]) % mod;
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%lld\n", (s[r] - s[l - 1] + mod) % mod);
    }
}
