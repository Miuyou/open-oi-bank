#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int n;
ll d, l[300010], r[300010];
long long down(long long a, long long b)
{
    return a / b - (a % b < 0);
}
pair<ll, ll> get(int skip)
{
    ll x = 0, y = d;
    for (int i = 1; i <= n; ++i)
        if (i != skip)
        {
            x = max(x, l[i]);
            y = min(y, r[i]);
        }
    return {x, y};
}
ll len(ll x, ll y)
{
    return max(0LL, y - x + 1);
}
int main()
{
    cin >> n >> d;
    int u = 1, v = 1;
    for (int i = 1; i <= n; ++i)
    {
        ll a, b, x, y;
        scanf("%lld%lld%lld%lld", &a, &b, &x, &y);
        x -= b;
        y -= b;
        if (a < 0)
        {
            a = -a;
            swap(x, y);
            x = -x;
            y = -y;
        }
        if (!a)
        {
            l[i] = 0;
            r[i] = (x <= 0 && 0 <= y) ? d : -1;
        }
        else
        {
            l[i] = max(0LL, -down(-x, a));
            r[i] = min(d, down(y, a));
        }
        if (l[i] > l[u])
            u = i;
        if (r[i] < r[v])
            v = i;
    }
    auto [a, b] = get(u);
    auto [x, y] = get(v);
    cout << len(a, b) + len(x, y) - len(max(a, x), min(b, y)) << "\n";
}
