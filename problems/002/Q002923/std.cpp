#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        long long a, b, n, m;
        scanf("%lld%lld%lld%lld", &a, &b, &n, &m);
        long long g = gcd(a, b);
        long long same = max(0LL, n + 1 - b / g) * max(0LL, m + 1 - a / g);
        printf("%lld\n", (n + 1) * (m + 1) - same);
    }
}
