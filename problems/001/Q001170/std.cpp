#include <bits/stdc++.h>
using namespace std;
long long a[500005];

int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long hi = LLONG_MIN, lo = LLONG_MAX, best = LLONG_MIN, ans = 0;
    int ch = 0, cl = 0;
    for (int j = d + 1; j <= n; ++j)
    {
        long long x = a[j - d];
        if (x > hi)
            hi = x, ch = 1;
        else if (x == hi)
            ++ch;
        if (x < lo)
            lo = x, cl = 1;
        else if (x == lo)
            ++cl;
        long long v = 0;
        int cnt = j - d;
        if (a[j] > 0)
            v = a[j] * hi, cnt = ch;
        if (a[j] < 0)
            v = a[j] * lo, cnt = cl;
        if (v > best)
            best = v, ans = cnt;
        else if (v == best)
            ans += cnt;
    }
    cout << best << ' ' << ans;
}
