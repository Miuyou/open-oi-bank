#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long m, t, p;
    scanf("%d%lld%lld%lld", &n, &m, &t, &p);
    long long g = m, ans = 1 % p;
    for (int i = 1; i <= n; ++i)
    {
        long long d, a;
        scanf("%lld%lld", &d, &a);
        long long h = gcd(g, a * (m / d));
        ans = ans * (d / (g / h)) % p;
        g = h;
    }
    printf("%lld\n", t % g ? 0 : ans);
}
