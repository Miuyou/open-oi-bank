#include <bits/stdc++.h>
using namespace std;
using ll = long long;
void print(ll x, ll y)
{
    ll g = gcd(x, y);
    cout << x / g << '/' << y / g;
}
int main()
{
    int q;
    cin >> q;
    ll n = 0, s = 0, w = 0;
    while (q--)
    {
        int op;
        ll k = 1, c, d = 0;
        cin >> op;
        if (op == 1)
            cin >> c;
        else
            cin >> k >> c >> d;
        ll diff = s - n * c;
        ll e = n ? (w + diff * diff) / n : 0;
        n += k;
        s += k * c;
        w = n * (e + d) - diff * diff;
        print(s, n);
        cout << ' ';
        print(w, n * n);
        cout << '\n';
    }
}
