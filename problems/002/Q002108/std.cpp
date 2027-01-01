#include <bits/stdc++.h>
using namespace std;
long long f(long long x)
{
    if (x < 0)
        return 0;
    if (x % 4 == 0)
        return x;
    if (x % 4 == 1)
        return 1;
    if (x % 4 == 2)
        return x + 1;
    return 0;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long l, r;
        scanf("%lld%lld", &l, &r);
        int k = 0;
        while ((l >> k) != (r >> k))
            ++k;
        long long a = (l >> k) << k;
        printf("%lld %lld %lld\n", a, a + (1LL << k) - 1, f(r) ^ f(l - 1));
    }
}
