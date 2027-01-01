#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long a[N], pre[N], suf[N];
int main()
{
    int n, m, q;
    scanf("%d%d%d", &n, &m, &q);
    pre[0] = suf[n + 1] = 1 % m;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &a[i]);
        a[i] = (a[i] % m + m) % m;
        pre[i] = pre[i - 1] * a[i] % m;
    }
    for (int i = n; i; --i)
        suf[i] = a[i] * suf[i + 1] % m;
    while (q--)
    {
        int l, r, x;
        scanf("%d%d%d", &l, &r, &x);
        x = (x % m + m) % m;
        printf("%lld\n", pre[l - 1] * x % m * suf[r + 1] % m);
    }
}
