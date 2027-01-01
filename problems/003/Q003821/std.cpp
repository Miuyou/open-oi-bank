#include <bits/stdc++.h>
using namespace std;
long long root(long long n)
{
    long long l = 0, r = min(n, 1000000000LL);
    while (l < r)
    {
        long long mid = (l + r + 1) / 2;
        if (mid <= n / mid)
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
        long long n, k;
        scanf("%lld%lld", &n, &k);
        long long s = root(n), h = n / (s + 1), t = s + h;
        if (k > t)
        {
            printf("%lld -1 0\n", t);
            continue;
        }
        long long v = k <= s ? k : n / (t - k + 1);
        printf("%lld %lld %lld\n", t, v, n / v - n / (v + 1));
    }
}
