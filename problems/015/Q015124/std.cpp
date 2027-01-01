#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
using ll = long long;
ll b[N], x[N];
map<ll, int> cnt;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        ll z;
        cin >> z;
        ++cnt[z];
    }
    ll u = 0, v = 1LL << 60;
    for (int i = 2; i <= n; ++i)
    {
        ll s;
        cin >> s;
        b[i] = s - b[i - 1];
        if (i % 2)
            u = min(u, b[i]);
        else
            v = min(v, b[i]);
    }
    ll m = cnt.begin()->first;
    ll l = m - u, r = v - m;
    if (l > r)
        swap(l, r);
    for (ll t : {l, r})
    {
        auto a = cnt;
        bool ok = true;
        for (int i = 1; i <= n; ++i)
        {
            x[i] = b[i] + (i % 2 ? t : -t);
            auto it = a.find(x[i]);
            if (it == a.end() || !it->second)
            {
                ok = false;
                break;
            }
            --it->second;
        }
        if (ok)
        {
            for (int i = 1; i <= n; ++i)
                cout << x[i] << (i == n ? '\n' : ' ');
            return 0;
        }
    }
    cout << "NO";
}
