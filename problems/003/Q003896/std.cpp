#include <bits/stdc++.h>
using namespace std;
void writefrac(long long x, long long y)
{
    if (y < 0)
        x = -x, y = -y;
    long long d = gcd(x, y);
    printf("%lld/%lld", x / d, y / d);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long a, b, c, d, e, f;
        scanf("%lld%lld%lld%lld%lld%lld", &a, &b, &c, &d, &e, &f);
        long long z = a * e - b * d, x = c * e - b * f, y = a * f - c * d;
        if (!z)
            puts(x || y ? "None" : "Same");
        else
        {
            writefrac(x, z);
            putchar(' ');
            writefrac(y, z);
            putchar('\n');
        }
    }
}
