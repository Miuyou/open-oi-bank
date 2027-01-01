#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], w[N], cnt[N];
long long sum[N];
vector<int> v[N];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    for (int i = 1; i * i <= m; ++i)
        w[i * i] = 1;
    for (int d = 1; d <= m; ++d)
    {
        for (int j = d + d; j <= m; j += d)
            w[j] -= w[d];
        for (int j = d; j <= m; j += d)
            v[j].push_back(d);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int d : v[a[i]])
        {
            ans += w[d] * (1ll * i * cnt[d] - sum[d]);
            ++cnt[d];
            sum[d] += i;
        }
    }
    cout << ans;
}
