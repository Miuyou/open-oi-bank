#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
long long f[N], ans[N];
vector<pair<int, int>> ask[450];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int b = sqrt(n);
    for (int i = 1; i <= q; ++i)
    {
        int s, d;
        cin >> s >> d;
        if (d <= b)
            ask[d].push_back({s, i});
        else
        {
            long long sum = 0;
            for (int j = s; j <= n; j += d)
            {
                sum += a[j];
                ans[i] = max(ans[i], -sum);
            }
        }
    }
    for (int d = 1; d <= b; ++d)
    {
        if (ask[d].empty())
            continue;
        for (int i = n; i; --i)
            f[i] = max(0LL, (i + d <= n ? f[i + d] : 0) - a[i]);
        for (auto [s, i] : ask[d])
            ans[i] = f[s];
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
