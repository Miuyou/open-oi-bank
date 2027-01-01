#include <bits/stdc++.h>
using namespace std;
using LL = long long;
struct Basis
{
    LL b[60]{};
    bool insert(LL x)
    {
        for (int i = 59; i >= 0; --i)
        {
            if (!(x >> i & 1))
                continue;
            if (!b[i])
            {
                b[i] = x;
                return true;
            }
            x ^= b[i];
        }
        return false;
    }
};
pair<int, LL> a[300005];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%d", &a[i].second, &a[i].first);
    sort(a + 1, a + n + 1);
    Basis t;
    LL ans = 0;
    for (int i = 1; i <= n; ++i)
        if (t.insert(a[i].second))
            ans += a[i].first;
    cout << ans;
}
