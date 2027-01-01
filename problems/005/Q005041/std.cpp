#include <bits/stdc++.h>
using namespace std;
long long up[200010], down[200010];
int main()
{
    int n, q, x;
    cin >> n >> q >> x;
    for (int i = 2, y; i <= n; ++i)
    {
        cin >> y;
        up[i] = up[i - 1] + max(0, y - x);
        down[i] = down[i - 1] + max(0, x - y);
        x = y;
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        printf("%lld %lld\n", up[r] - up[l], down[r] - down[l]);
    }
}
