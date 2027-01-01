#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        long long a, b, k;
        scanf("%lld%lld%lld", &a, &b, &k);
        if (gcd(a, b) != 1)
            puts("-1");
        else
            printf("%lld\n", max(1LL, k * a * b - a - b + 1));
    }
}
