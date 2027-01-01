#include <bits/stdc++.h>
using namespace std;
long long d;
int cmp(long long x, long long y)
{
    if (!d || !y)
        return (x > 0) - (x < 0);
    if (!x)
        return y > 0 ? 1 : -1;
    if ((x > 0) == (y > 0))
        return x > 0 ? 1 : -1;
    __int128 w = (__int128)x * x - (__int128)y * y * d;
    if (!w)
        return 0;
    return (w > 0) == (x > 0) ? 1 : -1;
}
int main()
{
    int n, at = 0, cnt = 0;
    long long a = 0, b = 0;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
    {
        long long x, y;
        scanf("%lld%lld", &x, &y);
        int t = cmp(x - a, y - b);
        if (!at || t < 0)
        {
            a = x;
            b = y;
            at = i;
            cnt = 1;
        }
        else if (t == 0)
            ++cnt;
    }
    cout << at << " " << cnt << "\n";
}
