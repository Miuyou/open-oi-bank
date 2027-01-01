#include <bits/stdc++.h>
using namespace std;
long long p[1000010];
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    long long mod = 1LL * n * m, ans = 0;
    p[0] = 1 % mod;
    for (int i = 1; i <= n; ++i)
        p[i] = (__int128)p[i - 1] * k % mod;
    for (int i = 0; i < n; ++i)
        ans = (ans + p[gcd(n, i)]) % mod;
    cout << ans / n;
}
