#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
long long pairs(long long k)
{
    if (k < 2)
        return 0;
    if (k % 2)
        return k % mod * ((k - 1) / 2 % mod) % mod;
    return k / 2 % mod * ((k - 1) % mod) % mod;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        long long l, r, ans = 0, best = 0;
        scanf("%lld%lld", &l, &r);
        --l;
        for (int a : {1, 3})
        {
            long long first = l + (a - l % 4 + 4) % 4;
            long long k = first > r ? 0 : (r - first) / 4 + 1;
            long long last = first + (k - 1) * 4;
            if (!l && a == 3)
            {
                first = 0;
                ++k;
            }
            if (k >= 2)
            {
                ans = (ans + pairs(k)) % mod;
                best = max(best, last - first);
            }
        }
        printf("%lld %lld\n", ans, best);
    }
}
