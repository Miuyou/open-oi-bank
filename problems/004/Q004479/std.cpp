#include <bits/stdc++.h>
using namespace std;
const int N = 200010, V = 1 << 18;
int a[N], cnt[V], p[N], q[N];
long long solve(int l, int r)
{
    if (l == r)
        return 1;
    int m = (l + r) / 2;
    long long ans = solve(l, m) + solve(m + 1, r);
    int u = 0, v = 0;
    for (int i = m; i >= l; --i)
    {
        u |= a[i];
        v ^= a[i];
        p[i] = u;
        q[i] = v;
    }
    for (int i = m, j; i >= l; i = j)
    {
        j = i;
        while (j >= l && p[j] == p[i])
        {
            ++cnt[q[j]];
            --j;
        }
        u = v = 0;
        for (int k = m + 1; k <= r; ++k)
        {
            u |= a[k];
            v ^= a[k];
            ans += cnt[(p[i] | u) ^ v];
        }
        for (int k = i; k > j; --k)
            cnt[q[k]] = 0;
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    cout << solve(1, n);
}
