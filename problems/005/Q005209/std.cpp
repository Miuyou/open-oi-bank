#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, a[N], w[N], x[N];
long long c[N], ans[N];
vector<int> v[N];
long long get(int p)
{
    long long z = 0;
    for (; p; p -= p & -p)
        z = max(z, c[p]);
    return z;
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1, p; i <= q; ++i)
    {
        cin >> p >> x[i];
        v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        long long z = get(a[i] - 1) + w[i];
        for (int j = a[i]; j <= n; j += j & -j)
            c[j] = max(c[j], z);
        for (int j : v[i])
            ans[j] = get(x[j]);
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
