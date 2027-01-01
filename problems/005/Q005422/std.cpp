#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct info
{
    int val, cnt;
};
int n, q, f[30][N];
info a[30][N];
info merge(info x, info y)
{
    if (x.val < y.val)
        return x;
    if (x.val > y.val)
        return y;
    return {x.val, x.cnt + y.cnt};
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> f[0][i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[0][i].val;
        a[0][i].cnt = 1;
    }
    for (int i = 1; i < 30; ++i)
        for (int x = 1; x <= n; ++x)
        {
            int y = f[i - 1][x];
            f[i][x] = f[i - 1][y];
            a[i][x] = merge(a[i - 1][x], a[i - 1][y]);
        }
    while (q--)
    {
        int x, k;
        cin >> x >> k;
        info z = {INT_MAX, 0};
        for (int i = 0; i < 30; ++i)
            if (k >> i & 1)
            {
                z = merge(z, a[i][x]);
                x = f[i][x];
            }
        printf("%d %d\n", z.val, z.cnt);
    }
}
