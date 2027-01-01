#include <bits/stdc++.h>
using namespace std;
long long countDays(long long l, long long r, long long d)
{
    return r / d - l / d + (l % d == 0);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long l, r;
        int a, b;
        scanf("%lld%lld%d%d", &l, &r, &a, &b);
        long long d = 1LL * (a / gcd(a, b)) * b;
        long long c = countDays(l, r, d);
        printf("%lld %lld\n", c, r - l + 1 - countDays(l, r, a) - countDays(l, r, b) + c);
    }
}
