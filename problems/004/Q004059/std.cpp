#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, a[N], bit[2][N];
void add(int c, int x, int v)
{
    for (int i = x; i <= n; i += i & -i)
        bit[c][i] += v;
}
int sum(int c, int x)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s += bit[c][i];
    return s;
}
int kth(int c, int k)
{
    int x = 0;
    for (int d = 1 << 17; d; d >>= 1)
    {
        int y = x + d;
        if (y <= n && bit[c][y] < k)
        {
            x = y;
            k -= bit[c][y];
        }
    }
    return x + 1;
}
int main()
{
    int q, last = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        add(a[i], i, 1);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        x ^= last;
        y ^= last;
        if (op == 1)
        {
            add(a[x], x, -1);
            a[x] = y;
            add(a[x], x, 1);
        }
        else
        {
            int k;
            scanf("%d", &k);
            k ^= last;
            int z = sum(0, y) - sum(0, x - 1);
            int c = k > z;
            if (c)
                k -= z;
            last = kth(c, sum(c, x - 1) + k);
            printf("%d\n", last);
        }
    }
}
