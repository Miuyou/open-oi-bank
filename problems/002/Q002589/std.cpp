#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int c[N], a[N];
int best(int x, int y)
{
    if (a[x] != a[y])
        return a[x] > a[y] ? x : y;
    return min(x, y);
}
int main()
{
    int n, q;
    cin >> n >> q;
    a[0] = -1;
    for (int i = 1; i <= q; ++i)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            scanf("%d", &a[i]);
            for (int j = x; j <= n; j += j & -j)
                c[j] = best(c[j], i);
        }
        else
        {
            int ans = 0;
            for (int j = x; j; j -= j & -j)
                ans = best(ans, c[j]);
            printf("%d %d\n", a[ans], ans);
        }
    }
}
