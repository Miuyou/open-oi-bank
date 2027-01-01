#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int low[19][N], high[19][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &low[0][i], &high[0][i]);
    for (int k = 1; (1 << k) <= n; ++k)
    {
        for (int i = 1; i + (1 << k) - 1 <= n; ++i)
        {
            int j = i + (1 << (k - 1));
            low[k][i] = max(low[k - 1][i], low[k - 1][j]);
            high[k][i] = min(high[k - 1][i], high[k - 1][j]);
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
        int k = __lg(r - l + 1), t = r - (1 << k) + 1;
        long long L = max(low[k][l], low[k][t]);
        long long R = min(high[k][l], high[k][t]);
        z = max(0LL, R - L + 1);
        printf("%lld\n", z);
    }
}
