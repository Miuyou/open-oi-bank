#include <bits/stdc++.h>
using namespace std;
int d[300010];
int main()
{
    int n, l, r, x = 0, y = 0;
    long long ans = 0;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        d[i] = a - b;
        ans += b;
        x += d[i] < 0;
        y += d[i] <= 0;
    }
    sort(d + 1, d + n + 1);
    x = clamp(x, l, r);
    y = clamp(y, l, r);
    for (int i = 1; i <= x; ++i)
        ans += d[i];
    cout << ans << " " << x << " " << y;
}
