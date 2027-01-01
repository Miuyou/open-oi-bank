#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q;
    long long a, b, g = 0;
    scanf("%d%d%lld", &n, &q, &a);
    for (int i = 2; i <= n; ++i)
    {
        scanf("%lld", &b);
        g = gcd(g, b - a);
    }
    while (q--)
    {
        long long t, k;
        scanf("%lld%lld", &t, &k);
        long long d = t - k * a;
        puts((g ? d % g == 0 : d == 0) ? "Yes" : "No");
    }
}
