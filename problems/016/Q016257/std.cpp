#include <bits/stdc++.h>
using namespace std;
int c[11];
map<array<int, 9>, pair<int, long long>> a;
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    array<int, 9> v = {};
    a[v] = {1, 0};
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++c[x];
        for (int j = 2; j <= k; ++j)
            v[j - 2] = ((c[j] - c[1]) % m + m) % m;
        auto &[t, s] = a[v];
        ans += 1LL * i * t - s;
        ++t;
        s += i;
    }
    cout << ans;
}
