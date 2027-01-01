#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
ll b[N], s[N], d[N], l[N], r[N];
bool solve(int n, int k)
{
    int g = gcd(n, k);
    for (int i = 0; i < g; ++i)
    {
        l[i] = 0;
        r[i] = b[i];
        int j = i;
        ll v = 0;
        do
        {
            d[j] = v;
            l[i] = max(l[i], -v);
            r[i] = min(r[i], b[j] - v);
            if (l[i] > r[i])
                return false;
            v += s[(j + 1) % n] - s[j];
            j = (j + k) % n;
        } while (j != i);
        if (v)
            return false;
    }
    ll t = s[0];
    for (int i = 0; i < k; ++i)
        t -= d[i];
    if (t % (k / g))
        return false;
    t /= k / g;
    for (int i = 0; i < g; ++i)
        t -= l[i];
    if (t < 0)
        return false;
    for (int i = g - 1; i >= 0; --i)
    {
        ll x = min(t, r[i] - l[i]);
        t -= x;
        l[i] += x;
    }
    if (t)
        return false;
    for (int i = 0; i < n; ++i)
        printf("%lld%c", l[i % g] + d[i], i + 1 == n ? '\n' : ' ');
    return true;
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 0; i < n; ++i)
        scanf("%lld", &b[i]);
    for (int i = 0; i < n; ++i)
        scanf("%lld", &s[i]);
    if (!solve(n, k))
        cout << "-1\n";
}
