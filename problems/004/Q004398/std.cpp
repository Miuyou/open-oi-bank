#include <bits/stdc++.h>
using namespace std;
struct wall
{
    long long a, b, c;
};
long long down(long long a, long long b)
{
    return a / b - (a % b < 0);
}
wall w[125];
int main()
{
    int len, n;
    cin >> len >> n;
    for (int i = 0; i < n; ++i)
        cin >> w[i].a >> w[i].b >> w[i].c;
    long long ans = 0, u = 0, v = 0;
    for (int x = 0; x <= len; ++x)
    {
        long long l = 0, r = len;
        for (int i = 0; i < n && l <= r; ++i)
        {
            long long b = w[i].b, d = w[i].c - w[i].a * x;
            if (b > 0)
                r = min(r, down(d, b));
            else if (b < 0)
                l = max(l, -down(d, -b));
            else if (d < 0)
                r = -1;
        }
        if (l <= r)
        {
            if (!ans)
                u = x, v = l;
            ans += r - l + 1;
        }
    }
    cout << ans;
    if (ans)
        cout << ' ' << u << ' ' << v;
}
