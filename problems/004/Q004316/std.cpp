#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n, q;
    long long s = 0;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &a[i]);
        s ^= a[i];
    }
    while (q--)
    {
        int i, j;
        scanf("%d%d", &i, &j);
        long long m = a[i] + a[j], t = s ^ a[i] ^ a[j];
        if (m < t || (m - t) % 2 || ((m - t) / 2 & t))
        {
            puts("0 0");
            continue;
        }
        long long c = (m - t) / 2, ans = 0, best = -1, pre = 0;
        for (int k = 59; k >= 0; --k)
        {
            long long b = 1LL << k;
            if (a[i] & b)
            {
                if (!(c & b))
                {
                    ans += 1LL << __builtin_popcountll(t & (b - 1));
                    best = max(best, pre | ((t | c) & (b - 1)));
                }
                if (!((t | c) & b))
                    break;
                pre |= b;
            }
            else if (c & b)
                break;
        }
        printf("%lld %lld\n", ans, ans ? a[i] - best : 0LL);
    }
}
