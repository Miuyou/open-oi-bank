#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<ll, ll>;
const int N = 200010;
pii val[N];
map<pii, int> cnt;
pii trim(ll x, ll y)
{
    ll d = gcd(x, y);
    return {x / d, y / d};
}
int main()
{
    int n, l, r;
    ll p, q, ans = 0;
    cin >> n >> l >> r >> p >> q;
    for (int j = 1; j <= n; ++j)
    {
        ll a, b;
        cin >> a >> b;
        val[j] = trim(a, b);
        if (j > l)
            ++cnt[val[j - l]];
        if (j > r + 1)
            --cnt[val[j - r - 1]];
        ans += cnt[trim(p * b, q * a)];
    }
    cout << ans;
}
