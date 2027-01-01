#include <bits/stdc++.h>
using namespace std;
long long a, b, h[200005];
long long read()
{
    long long x, y;
    scanf("%lld%lld", &x, &y);
    return a * y - b * x;
}
int main()
{
    int n, q;
    cin >> n >> q >> a >> b;
    for (int i = 0; i < n; ++i)
        h[i] = read();
    sort(h, h + n);
    while (q--)
    {
        long long l = read(), r = read();
        if (l > r)
            swap(l, r);
        int cnt = upper_bound(h, h + n, r) - lower_bound(h, h + n, l);
        printf("%d\n", cnt);
    }
}
