#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long l, r, a, m;
        scanf("%lld%lld%lld%lld", &l, &r, &a, &m);
        long long d = (a - l) % m;
        if (d < 0)
            d += m;
        long long x = l + d;
        if (x > r)
        {
            puts("0 0 0");
            continue;
        }
        long long k = (r - x) / m;
        printf("%lld %lld %lld\n", k + 1, x, x + k * m);
    }
}
