#include <bits/stdc++.h>
using namespace std;
pair<long long, long long> seg[200005];

int main()
{
    int n;
    long long t, u = 0, s = 0;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        char c;
        long long l, r;
        cin >> c >> l >> r;
        seg[i] = {l, r};
        if (c == 'U')
            u += r - l;
        else
            s += r - l;
    }
    sort(seg + 1, seg + n + 1);
    long long p = 0, freeTime = 0;
    for (int i = 1; i <= n; ++i)
    {
        auto [l, r] = seg[i];
        freeTime += max(0LL, l - p);
        p = max(p, r);
    }
    cout << u << ' ' << s << ' ' << freeTime + t - p;
}
