#include <bits/stdc++.h>
using namespace std;
long long prefix(long long x)
{
    x /= 2;
    long long l = 0, r = min(x, 1000000000LL);
    while (l < r)
    {
        long long mid = (l + r + 1) / 2;
        if (mid <= x / mid)
            l = mid;
        else
            r = mid - 1;
    }
    return l;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        long long l, r;
        scanf("%lld%lld", &l, &r);
        printf("%lld\n", prefix(r) - prefix(l - 1));
    }
}
