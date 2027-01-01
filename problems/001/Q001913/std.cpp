#include <bits/stdc++.h>
using namespace std;
const int V = 200000 + 10;
int cnt[V], ans[V];
int main()
{
    int n, q, m = 0;
    cin >> n >> q;
    while (n--)
    {
        int x;
        scanf("%d", &x);
        ++cnt[x];
        m = max(m, x);
    }
    for (int d = 1; d <= m; ++d)
    {
        int g = 0, sum = 0;
        for (int j = d; j <= m; j += d)
        {
            if (!cnt[j])
                continue;
            sum += cnt[j];
            g = gcd(g, j);
        }
        if (g == d)
            ans[d] = sum;
    }
    while (q--)
    {
        int d;
        scanf("%d", &d);
        printf("%d\n", ans[d]);
    }
}
