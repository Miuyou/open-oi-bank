#include <bits/stdc++.h>
using namespace std;
int main()
{
    int l, r, d, k, h;
    cin >> l >> r >> d >> k >> h;
    int cnt = 0, s = 0;
    for (int i = l; i <= r; i += d)
    {
        ++cnt;
        if (i % k == 0)
            continue;
        s += i;
        if (s >= h)
            break;
    }
    int step = cnt;
    if (s >= h)
        --step;
    cout << 1 << ' ' << step + 1 << ' ' << cnt << ' ' << step << ' ' << s << '\n';
}
