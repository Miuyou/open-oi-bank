#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int f[N], sz[N], mn[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
int main()
{
    int n, k, q;
    cin >> n >> k >> q;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = mn[i] = i;
        sz[i] = 1;
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        x = find(x);
        if (op == 1)
        {
            scanf("%d", &y);
            y = find(y);
            if (x == y || sz[x] + sz[y] > k)
                continue;
            if (sz[x] < sz[y])
                swap(x, y);
            f[y] = x;
            sz[x] += sz[y];
            mn[x] = min(mn[x], mn[y]);
        }
        else
            printf("%d %d\n", mn[x], sz[x]);
    }
}
