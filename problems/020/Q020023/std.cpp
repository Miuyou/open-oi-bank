#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
ll x[N], w[N];
int main()
{
    int n;
    ll W = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> w[i];
        W += w[i];
    }
    ll p = 0, s = 0;
    for (int i = 1; i <= n; ++i)
    {
        ll a = x[i] / W, b = x[i] % W;
        if (b < 0)
        {
            b += W;
            --a;
        }
        p += w[i] * a;
        s += w[i] * b;
    }
    p += s / W;
    s %= W;
    int id = 0;
    pair<ll, ll> best;
    for (int i = 1; i <= n; ++i)
    {
        pair<ll, ll> cur;
        if (x[i] <= p)
            cur = {p - x[i], s};
        else if (!s)
            cur = {x[i] - p, 0};
        else
            cur = {x[i] - p - 1, W - s};
        if (!id || cur < best)
        {
            id = i;
            best = cur;
        }
    }
    cout << id << " " << best.first << " " << best.second;
}
