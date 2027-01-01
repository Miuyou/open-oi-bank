#include <bits/stdc++.h>
using namespace std;
long long a[300005];
int main()
{
    int n, q;
    cin >> n >> q;
    long long u = 0, v = 0, s = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &a[i]);
        u += a[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        long long b;
        scanf("%lld", &b);
        v += b;
        s += a[i] * b;
    }
    while (q--)
    {
        long long x, y;
        scanf("%lld%lld", &x, &y);
        printf("%lld\n", s + x * v + y * u + x * y * n);
    }
}
