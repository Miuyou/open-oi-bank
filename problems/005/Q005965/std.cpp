#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, mod = 998244353;
bool vis[N], bad[N];
int main()
{
    long long l, r;
    cin >> l >> r;
    int cnt = 0;
    long long ans = 0;
    for (long long p = 2; p * p <= r; ++p)
        if (!vis[p])
        {
            for (long long i = p * p; i <= r / i; i += p)
                vis[i] = 1;
            for (long long j = max(p * p, (l + p - 1) / p * p); j <= r; j += p)
                bad[j - l] = 1;
            for (long long k = p * p; k <= r;)
            {
                if (k >= l)
                {
                    ++cnt;
                    ans = (ans + k) % mod;
                }
                if (k > r / p)
                    break;
                k *= p;
            }
        }
    for (long long x = max(2LL, l); x <= r; ++x)
        if (!bad[x - l])
        {
            ++cnt;
            ans = (ans + x) % mod;
        }
    cout << cnt << " " << ans;
}
