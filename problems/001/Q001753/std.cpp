#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 100000 + 10;
ll a[N], b[N], c[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        ll x;
        scanf("%lld", &x);
        a[i] = a[i - 1] + x;
        b[i] = b[i - 1] + x * i;
        c[i] = c[i - 1] + x * i * i;
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        ll s = a[r] - a[l - 1], t = b[r] - b[l - 1], u = c[r] - c[l - 1];
        printf("%lld\n", -u + (l + r) * t - s * (l - 1) * (r + 1));
    }
}
