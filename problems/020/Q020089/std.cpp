#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll a, b;
ll count_scores(ll l, ll r, ll u, ll v)
{
    ll cnt = 0;
    if (l <= a && a <= r)
        cnt += max(0LL, min(v, a - 3) - u + 1);
    ll low = max({l, a, u + 2}), high = min({r, b, v + 2});
    cnt += max(0LL, high - low + 1);
    if (l <= b && b <= r && u <= b - 1 && b - 1 <= v)
        ++cnt;
    return cnt;
}
int main()
{
    int q;
    cin >> a >> b >> q;
    while (q--)
    {
        ll l, r, u, v;
        cin >> l >> r >> u >> v;
        cout << count_scores(l, r, u, v) + count_scores(u, v, l, r) << "\n";
    }
}
