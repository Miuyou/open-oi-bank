#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], l[N], r[N], x[N], f[N], d[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
        scanf("%d%d%d", &l[i], &r[i], &x[i]);
    while (q--)
    {
        int s, t;
        scanf("%d%d", &s, &t);
        f[s] ^= 1;
        f[t + 1] ^= 1;
    }
    for (int i = 1; i <= m; ++i)
    {
        f[i] ^= f[i - 1];
        if (f[i])
        {
            d[l[i]] ^= x[i];
            d[r[i] + 1] ^= x[i];
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        d[i] ^= d[i - 1];
        printf("%d%c", a[i] ^ d[i], i == n ? '\n' : ' ');
    }
}
