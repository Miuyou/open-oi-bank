#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve()
{
    ll a, b, c, l, r;
    cin >> a >> b >> c >> l >> r;
    ll k = a * b;
    if (c != 0)
    {
        if (k % c != 0 || k / c < l || k / c > r)
        {
            cout << "NONE\n";
            return;
        }
        l = r = k / c;
    }
    else if (k != 0)
    {
        cout << "NONE\n";
        return;
    }
    ll n = r - l + 1;
    if (a == 0 && b == 0 && c == 0 && l <= 0 && 0 <= r)
    {
        --n;
        if (l == 0)
            ++l;
        if (r == 0)
            --r;
    }
    if (n == 0)
    {
        cout << "NONE\n";
        return;
    }
    if (k < 0)
        cout << "IN";
    else if (k > 0)
        cout << "OUT";
    else
        cout << "ON";
    cout << ' ' << n << ' ' << l << ' ' << r << '\n';
}

int main()
{
    int t;
    cin >> t;
    while (t--)
        solve();
}
