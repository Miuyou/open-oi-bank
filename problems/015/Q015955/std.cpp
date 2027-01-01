#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int M = 1000000, mod = 1000000007;
bool bad[M + 1];
int cnt[M + 1];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++cnt[x];
        m = max(m, x);
    }
    vector<int> p;
    for (int i = 2; i <= m; ++i)
    {
        if (bad[i])
            continue;
        p.push_back(i);
        if (i > m / i)
            continue;
        for (int j = i * i; j <= m; j += i)
            bad[j] = true;
    }
    int ans = 0;
    ll ways = 1;
    for (int i = 0; i < (int)p.size(); ++i)
    {
        ll x = p[i];
        if (x * x * x > m)
            break;
        for (int j = i + 1; j < (int)p.size(); ++j)
        {
            ll y = p[j];
            if (x * y * y > m)
                break;
            int a = cnt[x * x * y], b = cnt[x * y * y];
            if (a > b)
                swap(a, b);
            ans += a;
            for (int t = 0; t < a; ++t)
                ways = ways * (b - t) % mod;
        }
    }
    cout << ans << " " << ways;
}
