#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int n, p[12], t = 0;
        cin >> n;
        int v = n, phi = n;
        for (int i = 2; i <= v / i; ++i)
        {
            if (v % i)
                continue;
            p[++t] = i;
            phi -= phi / i;
            while (v % i == 0)
                v /= i;
        }
        if (v > 1)
        {
            p[++t] = v;
            phi -= phi / v;
        }
        int best = 0, ans = n;
        for (int i = 1; i <= t; ++i)
        {
            int d = n / p[i];
            int val = phi / (d % p[i] ? p[i] - 1 : p[i]);
            if (d % 4 == 2)
                d /= 2;
            if (val > best || (val == best && d < ans))
            {
                best = val;
                ans = d;
            }
        }
        cout << best << ' ' << ans << '\n';
    }
}
