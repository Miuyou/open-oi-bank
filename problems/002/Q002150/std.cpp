#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Step
{
    ll a, b, c;
} v[300010];
long long down(long long a, long long b)
{
    return a / b - (a % b < 0);
}
int main()
{
    int n;
    ll d, l, r;
    cin >> n >> d >> l >> r;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%lld%lld", &v[i].a, &v[i].b, &v[i].c);
    for (int i = n; i >= 1; --i)
    {
        auto [a, b, c] = v[i];
        ll x = c * l - b, y = c * (r + 1) - b - 1;
        if (!a)
        {
            l = 0;
            r = x <= 0 && y >= 0 ? d : -1;
        }
        else
        {
            l = max(0LL, -down(-x, a));
            r = min(d, down(y, a));
        }
        if (l > r)
        {
            cout << "0\n";
            return 0;
        }
    }
    cout << r - l + 1 << " " << l << " " << r << "\n";
}
