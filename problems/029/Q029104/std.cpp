#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 300000 + 10;
ll a[N];
int main()
{
    int n, q;
    ll c, s, z;
    cin >> n >> q >> c >> s >> z;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (q--)
    {
        ll l, r;
        cin >> l >> r;
        bool init = l <= s && s <= r;
        int pos = -1;
        ll bad = -1;
        for (int i = 0; i < n; ++i)
        {
            ll u, v;
            cin >> u >> v;
            if (pos == -1)
            {
                if (u > 0 && l + a[i + 1] < u)
                {
                    pos = i;
                    bad = l;
                }
                else if (v < c && r + a[i + 1] > v)
                {
                    pos = i;
                    bad = max(l, v - a[i + 1] + 1);
                }
            }
            l = u;
            r = v;
        }
        ll last = -1;
        if (l != z)
            last = l;
        else if (l < r)
            last = l + 1;
        cout << init << " " << pos << " " << bad << " " << last << "\n";
    }
}
