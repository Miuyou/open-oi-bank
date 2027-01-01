#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long l, r;
    cin >> n >> l >> r;
    while (n--)
    {
        long long a;
        scanf("%lld", &a);
        long long x = abs(l - a), y = abs(r - a);
        l = l <= a && a <= r ? 0 : min(x, y);
        r = max(x, y);
        printf("%lld %lld\n", r - l + 1, l);
    }
}
