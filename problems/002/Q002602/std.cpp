#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int pre[N], last[N], b[N], p[N], lg[N], f[19][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        b[i] = max(b[i - 1], pre[x] + 1);
        f[0][i] = i - b[i] + 1;
        pre[x] = last[x];
        last[x] = i;
    }
    for (int i = 1, j = 0; i <= n; ++i)
    {
        while (j < n && b[j + 1] <= i)
            j++;
        p[i] = j;
    }
    for (int i = 2; i <= n; ++i)
        lg[i] = lg[i / 2] + 1;
    for (int k = 1; k <= lg[n]; ++k)
    {
        int d = 1 << (k - 1);
        for (int i = 1; i + 2 * d - 1 <= n; ++i)
            f[k][i] = max(f[k - 1][i], f[k - 1][i + d]);
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int t = min(p[l], r), ans = t - l + 1;
        if (t < r)
        {
            int k = lg[r - t];
            ans = max(ans, max(f[k][t + 1], f[k][r - (1 << k) + 1]));
        }
        printf("%d\n", ans);
    }
}
