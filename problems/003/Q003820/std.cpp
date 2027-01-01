#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m;
    int q;
    scanf("%lld%lld%d", &n, &m, &q);
    while (q--)
    {
        long long x;
        scanf("%lld", &x);
        long long v = n / x, l = n / (v + 1) + 1, r = v ? min(m, n / v) : m;
        printf("%lld %lld %lld\n", v, l, r);
    }
}
