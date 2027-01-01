#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long a, b, c, d;
    cin >> n >> a >> b >> c >> d;
    int last = 0, ans = 0;
    while (n--)
    {
        long long x, y;
        scanf("%lld%lld", &x, &y);
        long long z = (c - a) * (y - b) - (d - b) * (x - a);
        if (!z)
            continue;
        int t = z > 0 ? 1 : -1;
        if (last && last != t)
            ++ans;
        last = t;
    }
    cout << ans;
}
