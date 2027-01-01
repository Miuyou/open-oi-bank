#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long n, k, l, r;
        scanf("%lld%lld%lld%lld", &n, &k, &l, &r);
        l = max(l, n / (k + 1) + 1);
        if (k)
            r = min(r, n / k);
        printf("%lld\n", max(0LL, r - l + 1));
    }
}
