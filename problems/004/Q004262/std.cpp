#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long inv[1000005];
int main()
{
    int n;
    long long l, r;
    cin >> n >> l >> r;
    inv[1] = 1;
    long long x = 1, y = 1, ans = 0;
    for (int i = 1; i <= n + 1; ++i)
    {
        long long a;
        scanf("%lld", &a);
        if (i > 1)
            inv[i] = mod - mod / i * inv[mod % i] % mod;
        x = x * l % mod;
        y = y * r % mod;
        ans = (ans + (y - x) * a % mod * inv[i]) % mod;
    }
    cout << (ans + mod) % mod;
}
