#include <bits/stdc++.h>
using namespace std;
int a[500010], s[101][5010];
int query(int x, int k)
{
    int v = s[k][x / 100];
    for (int i = x / 100 * 100 + 1; i <= x; ++i)
        v += (k - a[i] % k) % k;
    return v;
}
int main()
{
    int n, q, z = 0;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int k = 1; k <= 100; ++k)
    {
        int v = 0;
        for (int i = 1; i <= n; ++i)
        {
            v += (k - a[i] % k) % k;
            if (i % 100 == 0)
                s[k][i / 100] = v;
        }
    }
    while (q--)
    {
        int l, r, k;
        scanf("%d%d%d", &l, &r, &k);
        l ^= z;
        r ^= z;
        k ^= z;
        z = query(r, k) - query(l - 1, k);
        printf("%d\n", z);
    }
}
