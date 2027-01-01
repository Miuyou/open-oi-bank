#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int a[N], f[19][N], lg[N];
int best(int x, int y)
{
    if (a[x] != a[y])
        return a[x] > a[y] ? x : y;
    return min(x, y);
}
int query(int l, int r)
{
    if (l > r)
        return 0;
    int k = lg[r - l + 1];
    return best(f[k][l], f[k][r - (1 << k) + 1]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    a[0] = INT_MIN;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        f[0][i] = i;
    }
    for (int i = 2; i <= n; ++i)
        lg[i] = lg[i / 2] + 1;
    for (int k = 1; k <= lg[n]; ++k)
    {
        int d = 1 << (k - 1);
        for (int i = 1; i + 2 * d - 1 <= n; ++i)
            f[k][i] = best(f[k - 1][i], f[k - 1][i + d]);
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int p = query(l, r);
        printf("%d %d\n", p, best(query(l, p - 1), query(p + 1, r)));
    }
}
