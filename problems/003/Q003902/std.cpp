#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long a, b, c, d, e, f, g, h;
        scanf("%lld%lld%lld%lld%lld%lld%lld%lld", &a, &b, &c, &d, &e, &f, &g, &h);
        a -= e, b -= f, c -= g, d -= h;
        if (!a && !b && !c && !d)
            puts("Always");
        else if (a * d != b * c || a * c + b * d > 0)
            puts("Never");
        else
        {
            long long x = a == c ? b : a, y = a == c ? d : c;
            long long u = abs(x), v = abs(x - y), z = gcd(u, v);
            printf("%lld/%lld\n", u / z, v / z);
        }
    }
}
