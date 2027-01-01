#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        int r = (x % m + m) % m;
        ++cnt[gcd(r, m)];
    }
    vector<int> a;
    for (int d = 1; d <= m; ++d)
        if (cnt[d])
            a.push_back(d);
    long long ans = 0;
    for (int x : a)
    {
        for (int y : a)
        {
            if (x > y || 1LL * x * y % m)
                continue;
            if (x == y)
                ans += 1LL * cnt[x] * (cnt[x] - 1) / 2;
            else
                ans += 1LL * cnt[x] * cnt[y];
        }
    }
    cout << ans;
}
