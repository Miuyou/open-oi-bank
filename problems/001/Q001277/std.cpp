#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long l, r, p;
        scanf("%lld%lld%lld", &l, &r, &p);
        if (!p)
        {
            printf("%d\n", l == 0);
            continue;
        }
        long long ans = 0;
        for (long long a = p, b = p + 1; a <= r; a *= 10, b *= 10)
            ans += max(0LL, min(b, r + 1) - max(a, l));
        printf("%lld\n", ans);
    }
}
