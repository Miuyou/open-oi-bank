#include <bits/stdc++.h>
using namespace std;
long long high[200010];
int main()
{
    int n, q;
    cin >> n >> q;
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        s += a;
        high[i] = max(high[i - 1], s);
    }
    while (q--)
    {
        long long x, k = 0;
        scanf("%lld", &x);
        if (x > high[n])
        {
            if (s <= 0)
            {
                puts("-1");
                continue;
            }
            k = (x - high[n] + s - 1) / s;
            x -= k * s;
        }
        int i = lower_bound(high, high + n + 1, x) - high;
        printf("%lld\n", k * n + i);
    }
}
