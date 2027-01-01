#include <bits/stdc++.h>
using namespace std;
map<long long, int> cnt;
long long delta, ans;
void take(int k, bool low)
{
    while (k)
    {
        auto it = low ? cnt.begin() : prev(cnt.end());
        int t = min(k, it->second);
        if (low)
            ans += (it->first + delta) * t;
        k -= t;
        it->second -= t;
        if (!it->second)
            cnt.erase(it);
    }
}
int main()
{
    int n, t, pre = 0;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        int d, k, p, h;
        cin >> d >> k >> p >> h;
        if (d + k)
            cnt[p - delta] += d + k;
        take(pre, 0);
        take(d, 1);
        delta += h;
        pre = k;
    }
    take(t, 1);
    cout << ans;
}
