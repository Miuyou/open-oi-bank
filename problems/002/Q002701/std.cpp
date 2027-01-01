#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long lo[19][N], hi[19][N];
int main()
{
    int n, q, C;
    cin >> n >> q >> C;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        lo[0][i] = hi[0][i] = lo[0][i - 1] + x;
    }
    for (int k = 1; (1 << k) <= n + 1; ++k)
    {
        for (int i = 0; i + (1 << k) - 1 <= n; ++i)
        {
            int j = i + (1 << (k - 1));
            lo[k][i] = min(lo[k - 1][i], lo[k - 1][j]);
            hi[k][i] = max(hi[k - 1][i], hi[k - 1][j]);
        }
    }
    long long z = 0;
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int l = (x + z) % n + 1, r = (y + z) % n + 1;
        if (l > r)
            swap(l, r);
        l--;
        int k = __lg(r - l + 1), t = r - (1 << k) + 1;
        long long u = min(lo[k][l], lo[k][t]);
        long long w = max(hi[k][l], hi[k][t]);
        z = max(0LL, C + 1 - w + u);
        printf("%lld\n", z);
    }
}
