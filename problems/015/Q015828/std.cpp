#include <bits/stdc++.h>
using namespace std;
int main()
{
    string x;
    int l, r, c;
    cin >> x >> l >> r >> c;
    int n = x.size(), m = n / 2, best = n + 1, ans = -1;
    int lim = 1;
    for (int i = 0; i < m; ++i)
        lim *= 10;
    for (int p = 0; p < lim; ++p)
    {
        string y(n, '0');
        if (n % 2 && c % 2)
            continue;
        if (n % 2)
            y[m] = '0' + c / 2;
        int v = p;
        bool ok = true;
        for (int i = m - 1; i >= 0; --i)
        {
            int d = v % 10;
            v /= 10;
            if (c - d < 0 || c - d > 9)
            {
                ok = false;
                break;
            }
            y[i] = '0' + d;
            y[n - 1 - i] = '0' + c - d;
        }
        if (!ok || y[0] == '0')
            continue;
        int a = stoi(y);
        if (a < l || a > r)
            continue;
        int cost = 0;
        for (int i = 0; i < n; ++i)
            cost += x[i] != y[i];
        if (cost < best || (cost == best && a < ans))
        {
            best = cost;
            ans = a;
        }
    }
    if (ans < 0)
        cout << -1;
    else
        cout << best << " " << ans;
}
