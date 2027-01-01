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
        long long u = b / gcd(a, b);
        long long w = min(k, u - 1);
        long long cnt = (w + 1) * (w + 2) / 2 + u * (k - w);
        long long sum = w * (w + 1) * (w + 2) / 3 + u * (k - w) * (k + w + 1) / 2;
        printf("%lld %lld\n", cnt, sum);
    }
}
