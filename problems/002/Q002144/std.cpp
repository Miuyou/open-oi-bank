#include <bits/stdc++.h>
using namespace std;
struct Frac
{
    long long p, q;
    bool operator<(const Frac &b) const
    {
        return p * b.q < b.p * q;
    }
};
vector<Frac> a;
int main()
{
    int n, base = 0;
    long long l, r;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        long long x, y, z;
        scanf("%lld%lld%lld", &x, &y, &z);
        if (!x)
        {
            if (y == z)
                ++base;
            continue;
        }
        long long p = z - y;
        if (x < 0)
            x = -x, p = -p;
        if (l * x <= p && p <= r * x)
            a.push_back({p, x});
    }
    sort(a.begin(), a.end());
    int best = 0;
    Frac ans{l, 1};
    for (int i = 0, j; i < (int)a.size(); i = j)
    {
        j = i + 1;
        while (j < (int)a.size() && !(a[i] < a[j]))
            ++j;
        if (j - i > best)
            best = j - i, ans = a[i];
    }
    long long g = gcd(abs(ans.p), ans.q);
    cout << base + best << " " << ans.p / g << " " << ans.q / g << "\n";
}
