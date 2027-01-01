#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
struct Step
{
    ll low, high, c;
    char op;
} a[N];
int main()
{
    int n;
    ll l, r, u, v;
    cin >> n >> l >> r >> u >> v;
    for (int i = 1; i <= n; ++i)
    {
        string t;
        cin >> t >> a[i].op >> a[i].c;
        ll size = 1LL << stoi(t.substr(1));
        a[i].low = t[0] == 'S' ? -size / 2 : 0;
        a[i].high = a[i].low + size - 1;
    }
    for (int i = n; i >= 1; --i)
    {
        u = max(u, a[i].low);
        v = min(v, a[i].high);
        if (u > v)
        {
            cout << 0 << "\n";
            return 0;
        }
        ll c = a[i].c;
        if (a[i].op == 'A')
        {
            u -= c;
            v -= c;
        }
        else if (a[i].op == 'M')
        {
            u = u / c + (u % c > 0);
            v = v / c - (v % c < 0);
        }
        else
        {
            u = u * c - (u <= 0 ? c - 1 : 0);
            v = v * c + (v >= 0 ? c - 1 : 0);
        }
    }
    l = max(l, u);
    r = min(r, v);
    cout << (l <= r ? r - l + 1 : 0) << "\n";
}
