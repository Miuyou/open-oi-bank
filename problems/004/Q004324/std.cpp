#include <bits/stdc++.h>
using namespace std;
long long count1(long long n, long long w)
{
    return n / (2 * w) * w + max(0LL, n % (2 * w) - w);
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        long long a, b, c, d, ans = 0;
        scanf("%lld%lld%lld%lld", &a, &b, &c, &d);
        for (long long w = 1LL << 29; w; w >>= 1)
        {
            long long v = (count1(b + 1, w) - count1(a, w)) * (d - c + 1) + (count1(d + 1, w) - count1(c, w)) * (b - a + 1);
            if (v & 1)
            {
                ans = v;
                break;
            }
        }
        printf("%lld\n", ans);
    }
}
