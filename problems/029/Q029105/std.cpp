#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    int T;
    cin >> T;
    string name[4] = {"VV", "VR", "RV", "RR"};
    while (T--)
    {
        ll x, y, d, e, p, q, u, v;
        cin >> x >> y >> d >> e >> p >> q >> u >> v;
        int cnt = 0;
        ll a[4], b[4];
        bool ok[4];
        for (int i = 0; i < 4; ++i)
        {
            bool first = name[i][0] == 'R';
            bool second = name[i][1] == 'R';
            a[i] = first ? x + d : x;
            b[i] = second ? y + e : y;
            ll p1 = first ? b[i] : x + d;
            ll q1 = first ? a[i] : y;
            ll u1 = second ? b[i] : a[i];
            ll v1 = second ? a[i] : y + e;
            ok[i] = p1 == p && q1 == q && u1 == u && v1 == v;
            if (ok[i])
                ++cnt;
        }
        cout << cnt;
        for (int i = 0; i < 4; ++i)
            if (ok[i])
                cout << " " << name[i] << " " << b[i] << " " << a[i];
        cout << "\n";
    }
}
