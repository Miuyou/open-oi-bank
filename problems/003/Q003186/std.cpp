#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        ll a, b, c, l, r;
        scanf("%lld%lld%lld%lld%lld", &a, &b, &c, &l, &r);
        c /= gcd(b, c);
        if (a && c > 1)
        {
            ll k = 0;
            while (a % c == 0)
            {
                a /= c;
                ++k;
            }
            r = min(r, k);
        }
        printf("%lld\n", max(0LL, r - l + 1));
    }
}
