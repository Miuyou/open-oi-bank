#include <bits/stdc++.h>
using namespace std;
int start(int d, int v, int q, bool lower)
{
    if (lower && (d == 2 || (d == 1 && v > q)))
        return 0;
    if (!lower && (d == 0 || (d == 1 && v <= 2 * q)))
        return 0;
    int last = 0;
    for (int s = 1; s <= 2; ++s)
    {
        int l = 0, r = max(v, 3 * q);
        while (l < r)
        {
            int mid = (l + r) / 2;
            int n = 2 * mid + s;
            long long x = 1LL * q * ((1 + n % 2) * n + 1);
            long long y = v;
            for (int i = 0; i < d; ++i)
                y *= n;
            bool ok = lower ? x >= y : x <= y;
            if (ok)
                r = mid;
            else
                l = mid + 1;
        }
        last = max(last, 2 * l + s - 2);
    }
    return last + 1;
}
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int d, a, b, q;
        cin >> d >> a >> b >> q;
        cout << start(d, a, q, true) << " " << start(d, b, q, false) << "\n";
    }
}
