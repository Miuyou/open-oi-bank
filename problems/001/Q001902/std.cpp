#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q, a;
    cin >> n >> q >> a;
    long long sum = a;
    int g = 0;
    for (int i = 2; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        g = gcd(g, abs(x - a));
        sum += x;
    }
    while (q--)
    {
        int k;
        scanf("%d", &k);
        printf("%lld\n", k == n ? sum : gcd(g, 1LL * k * a));
    }
}
