#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long inv[1000005], a[1000005];
int main()
{
    int n;
    long long t, y;
    cin >> n >> t >> y;
    inv[1] = 1;
    for (int i = 1; i <= n + 1; ++i)
    {
        if (i > 1)
            inv[i] = mod - (mod / i) * inv[mod % i] % mod;
        long long x;
        scanf("%lld", &x);
        a[i] = x * inv[i] % mod;
    }
    long long v = 0;
    for (int i = n + 1; i >= 1; --i)
        v = (v + a[i]) * t % mod;
    a[0] = (y - v + mod) % mod;
    for (int i = 0; i <= n + 1; ++i)
        printf("%lld%c", a[i], i == n + 1 ? '\n' : ' ');
}
