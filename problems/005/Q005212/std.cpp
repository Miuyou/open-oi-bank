#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, k, q, a[N], b[N], w[N], l[N], r[N];
vector<int> v[N], h[N];
long long s[N], ans[N];
void add(int x, int d)
{
    for (; x <= n; x += x & -x)
        s[x] += d;
}
long long get(int x)
{
    long long z = 0;
    for (; x; x -= x & -x)
        z += s[x];
    return z;
}
int main()
{
    cin >> n >> k >> q;
    for (int i = 1; i <= k; ++i)
        cin >> a[i] >> b[i] >> w[i];
    for (int i = 1; i <= q; ++i)
        cin >> l[i] >> r[i];
    for (int t = 0; t < 2; ++t)
    {
        for (int i = 1; i <= k; ++i)
            v[t ? b[i] : a[i]].push_back(i);
        for (int i = 1; i <= q; ++i)
            h[t ? r[i] : l[i]].push_back(i);
        for (int j = 1; j <= n; ++j)
        {
            int x = t ? n + 1 - j : j;
            for (int i : h[x])
                ans[i] += get(r[i] - 1) - get(l[i]);
            for (int i : v[x])
                add(t ? a[i] : b[i], w[i]);
            h[x].clear();
            v[x].clear();
        }
        fill(s + 1, s + n + 1, 0);
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
