#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200000 + 10;
int n, w[N], c[N];
ll used(int d)
{
    ll s = 0;
    for (int i = 1; i <= n; ++i)
        s += 1LL * w[i] * min(c[i], d);
    return s;
}
int main()
{
    ll t;
    cin >> n >> t;
    int l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &w[i], &c[i]);
        r = max(r, c[i]);
    }
    if (used(r) <= t)
    {
        cout << "0 0 0";
        return 0;
    }
    while (l + 1 < r)
    {
        int m = (l + r) / 2;
        if (used(m) <= t)
            l = m;
        else
            r = m;
    }
    t -= used(l);
    for (int i = 1; i <= n; ++i)
        if (c[i] > l)
        {
            if (t < w[i])
            {
                cout << i << " " << l + 1 << " " << t;
                return 0;
            }
            t -= w[i];
        }
}
