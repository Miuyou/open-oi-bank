#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, l, r;
    cin >> n >> l >> r;
    long long best = -1, pos = 0, cnt = 0;
    for (long long h; l <= r; l = h + 1)
    {
        long long v = n / l, x = n % l;
        h = v ? min(r, n / v) : r;
        if (x > best)
        {
            best = x;
            pos = l;
            cnt = 0;
        }
        if (x == best)
            cnt += v ? 1 : h - l + 1;
    }
    cout << best << ' ' << pos << ' ' << cnt << '\n';
}
