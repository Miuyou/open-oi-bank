#include <bits/stdc++.h>
using namespace std;
long long s[200005];
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        int w;
        scanf("%d", &w);
        s[i] = s[i - 1] + w;
    }
    while (q--)
    {
        int t;
        scanf("%d", &t);
        long long ans = 0;
        for (int l = 1, h; l <= n && l <= t; l = h + 1)
        {
            int v = t / l;
            h = min(n, t / v);
            ans += (s[h] - s[l - 1]) * v;
        }
        printf("%lld\n", ans);
    }
}
