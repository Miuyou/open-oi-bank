#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    int q;
    cin >> n >> q;
    while (q--)
    {
        long long B, l, r;
        scanf("%lld%lld%lld", &B, &l, &r);
        long long u = (l + B - 2) / B;
        long long v = r == n ? (n + B - 1) / B : r / B;
        if (u >= v)
            printf("0 %lld\n", r - l + 1);
        else
            printf("%lld %lld\n", v - u, r - l + 1 - (min(n, v * B) - u * B));
    }
}
