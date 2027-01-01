#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q, g = 0, tot = 0;
    int d[35], day[35];
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        int t = gcd(a, g);
        if (t != g)
        {
            g = t;
            d[++tot] = g;
            day[tot] = i;
        }
    }
    while (q--)
    {
        int t;
        scanf("%d", &t);
        int ans = t ? -1 : 0;
        for (int j = 1; t && j <= tot; ++j)
            if (t % d[j] == 0)
            {
                ans = day[j];
                break;
            }
        printf("%d\n", ans);
    }
}
