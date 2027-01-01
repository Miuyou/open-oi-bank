#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], pre[N], suf[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        pre[i] = gcd(pre[i - 1], a[i]);
    }
    for (int i = n; i; --i)
        suf[i] = gcd(suf[i + 1], a[i]);
    while (q--)
    {
        int l, r, v, d;
        scanf("%d%d%d%d", &l, &r, &v, &d);
        int g = gcd(gcd(pre[l - 1], suf[r + 1]), v);
        if (l < r)
            g = gcd(g, d);
        printf("%d\n", g);
    }
}
