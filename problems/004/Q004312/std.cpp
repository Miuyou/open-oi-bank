#include <bits/stdc++.h>
using namespace std;
long long pre(long long x)
{
    if (x % 4 == 0)
        return x;
    if (x % 4 == 1)
        return 1;
    if (x % 4 == 2)
        return x + 1;
    return 0;
}
long long ones(long long k, long long w)
{
    return k / (2 * w) * w + max(0LL, k % (2 * w) - w);
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        long long l, r;
        scanf("%lld%lld", &l, &r);
        long long s = pre(r) ^ pre(l - 1);
        if (!s)
        {
            puts("0");
            continue;
        }
        long long w = 1;
        while (2 * w <= s)
            w *= 2;
        printf("%lld\n", ones(r + 1, w) - ones(l, w));
    }
}
