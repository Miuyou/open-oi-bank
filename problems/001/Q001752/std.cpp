#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int b[N];
long long d[N], ans;
void add(int i, int v)
{
    ans -= max(0LL, abs(d[i]) - b[i]);
    d[i] += v;
    ans += max(0LL, abs(d[i]) - b[i]);
}
int main()
{
    int n, q, last;
    cin >> n >> q >> last;
    for (int i = 1; i < n; ++i)
    {
        int x;
        scanf("%d", &x);
        d[i] = x - last;
        last = x;
    }
    for (int i = 1; i < n; ++i)
    {
        scanf("%d", &b[i]);
        ans += max(0LL, abs(d[i]) - b[i]);
    }
    while (q--)
    {
        int l, r, v;
        scanf("%d%d%d", &l, &r, &v);
        if (l > 1)
            add(l - 1, v);
        if (r < n)
            add(r, -v);
        printf("%lld\n", ans);
    }
}
