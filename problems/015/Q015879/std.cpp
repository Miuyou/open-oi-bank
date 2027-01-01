#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int a[N];
ll cnt[N], sum[N], f[N];
vector<int> divisors[N];
int main()
{
    int n, q, m = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    for (int d = 1; d <= m; ++d)
    {
        for (int i = d; i <= m; i += d)
            divisors[i].push_back(d);
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int d : divisors[a[i]])
        {
            f[d] += (i - 1) * cnt[d] - sum[d];
            ++cnt[d];
            sum[d] += i;
        }
    }
    for (int d = m; d >= 1; --d)
    {
        for (int j = d * 2; j <= m; j += d)
            f[d] -= f[j];
    }
    while (q--)
    {
        int d;
        cin >> d;
        cout << f[d] << "\n";
    }
}
