#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, f[18][N];
int get(int l, int d)
{
    int x = 0;
    for (int k = 17; k >= 0; --k)
    {
        if (l + (1 << k) - 1 > n)
            continue;
        int t = gcd(x, f[k][l]);
        if (t >= d)
        {
            x = t;
            l += 1 << k;
        }
    }
    return l - 1;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &f[0][i]);
    for (int k = 1; (1 << k) <= n; ++k)
    {
        int d = 1 << (k - 1);
        for (int i = 1; i + 2 * d - 1 <= n; ++i)
            f[k][i] = gcd(f[k - 1][i], f[k - 1][i + d]);
    }
    while (q--)
    {
        int l, d;
        scanf("%d%d", &l, &d);
        printf("%d\n", get(l, d) - get(l, d + 1));
    }
}
