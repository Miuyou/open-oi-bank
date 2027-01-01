#include <bits/stdc++.h>
using namespace std;
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
const int MOD = 1000000007;
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        long long n, s, t, u;
        int b;
        scanf("%lld%d%lld%lld%lld", &n, &b, &s, &t, &u);
        int p = power(2, n - 1, MOD);
        long long ans = 1;
        for (int i = 0; i < b; ++i)
        {
            int x = s >> i & 1, y = t >> i & 1, z = u >> i & 1;
            if (!x)
            {
                if (y || z)
                    ans = 0;
            }
            else if (y)
            {
                if (z != (n & 1))
                    ans = 0;
            }
            else
            {
                int cnt = p - (z == 0) - (z == (n & 1));
                ans = ans * (cnt + MOD) % MOD;
            }
        }
        printf("%lld\n", ans);
    }
}
