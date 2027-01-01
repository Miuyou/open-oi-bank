#include <bits/stdc++.h>
using namespace std;
long long countPrefix(long long p, long long n)
{
    long long ans = 0;
    for (long long l = p, r = p + 1; l <= n; l *= 10, r *= 10)
        ans += min(n + 1, r) - l;
    return ans;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long n, k, p = 1;
        scanf("%lld%lld", &n, &k);
        while (k > 1)
        {
            long long cnt = countPrefix(p, n);
            if (k > cnt)
            {
                k -= cnt;
                ++p;
            }
            else
            {
                --k;
                p *= 10;
            }
        }
        printf("%lld\n", p);
    }
}
