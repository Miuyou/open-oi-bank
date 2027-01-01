#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int c[N], f[N], a[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d%d", &x, &y, &c[i]);
    }
    long long ans = 0;
    while (q--)
    {
        int w, k;
        scanf("%d%d", &w, &k);
        bool ok = true;
        for (int i = 1; i <= k; ++i)
        {
            scanf("%d", &a[i]);
            int j = abs(a[i]);
            if ((a[i] > 0 ? c[j] - f[j] : f[j]) < w)
                ok = false;
        }
        if (ok)
        {
            ans += w;
            for (int i = 1; i <= k; ++i)
                f[abs(a[i])] += a[i] > 0 ? w : -w;
        }
        printf("%lld\n", ans);
    }
}
