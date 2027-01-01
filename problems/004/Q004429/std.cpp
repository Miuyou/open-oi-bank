#include <bits/stdc++.h>
using namespace std;
void output(long long a, long long b, long long p, long long d)
{
    long long x = (d - p) * a + p * b, k = (1000 * abs(x) + d / 2) / d;
    if (x < 0 && k)
        putchar('-');
    printf("%lld.%03lld", k / 1000, k % 1000);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long x, y, u, v, p, d;
        scanf("%lld%lld%lld%lld%lld%lld", &x, &y, &u, &v, &p, &d);
        output(x, u, p, d);
        putchar(' ');
        output(y, v, p, d);
        putchar('\n');
    }
}
