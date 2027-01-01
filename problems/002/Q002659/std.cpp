#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long n;
        int h;
        scanf("%lld%d", &n, &h);
        long long c = (1LL << (h - 1)) - 1;
        long long l = max(1LL, n - c), r = min(n, c + 1);
        if (l > r)
            puts("0 0 0");
        else
            printf("%lld %lld %lld\n", l, r, r - l + 1);
    }
}
