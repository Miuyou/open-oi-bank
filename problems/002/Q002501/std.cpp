#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
pair<int, int> a[N];
long long s[N], t[N];
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        int l, r, w;
        scanf("%d%d%d", &l, &r, &w);
        a[2 * i - 1] = {l, w};
        a[2 * i] = {r, -w};
    }
    n *= 2;
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        auto [x, v] = a[i];
        s[i] = s[i - 1] + v;
        t[i] = t[i - 1] + 1LL * x * v;
    }
    while (q--)
    {
        int x;
        scanf("%d", &x);
        int i = upper_bound(a + 1, a + n + 1, make_pair(x, INT_MAX)) - a - 1;
        printf("%lld %lld\n", x * s[i] - t[i], s[i]);
    }
}
