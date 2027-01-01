#include <bits/stdc++.h>
using namespace std;
long long get(long long x, long long w, long long t)
{
    return x / w * (w / 2 - t) + max(0LL, min(x % w, w / 2) - t);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long l, r, w = 10, t = 5;
        int k;
        scanf("%lld%lld%d", &l, &r, &k);
        for (int i = 2; i <= k; ++i)
        {
            w *= 10;
            t = t * 10 - 5;
        }
        printf("%lld\n", get(r + 1, w, t) - get(l, w, t));
    }
}
