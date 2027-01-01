#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long n, c;
        scanf("%lld%lld", &n, &c);
        int t = 0;
        while (!(n >> t & 1))
            ++t;
        long long k = c + t, ans = 0;
        if (k < 60 && (n >> k & 1))
            ans = 1LL << k;
        printf("%lld\n", ans);
    }
}
