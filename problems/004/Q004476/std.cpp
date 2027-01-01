#include <bits/stdc++.h>
using namespace std;
const int N = 200010, V = 1 << 18;
int a[N], cnt[V], t[N];
long long sum[V], len;
long long calc(int u, int du, int n, int v, int dv, int m, bool eq)
{
    int j = 0, h = 0, x = 0, y = 0;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w = a[u + du * (i - 1)];
        h = max(h, w);
        x ^= w;
        while (j < m)
        {
            int z = a[v + dv * j];
            if (z > h || (!eq && z == h))
                break;
            y ^= z;
            t[++j] = y;
            ++cnt[y];
            sum[y] += j;
        }
        int k = x ^ h;
        ans += cnt[k];
        len += sum[k] + 1LL * i * cnt[k];
    }
    for (int i = 1; i <= j; ++i)
        cnt[t[i]] = sum[t[i]] = 0;
    return ans;
}
long long solve(int l, int r)
{
    if (l == r)
    {
        ++len;
        return 1;
    }
    int m = (l + r) / 2;
    long long ans = solve(l, m) + solve(m + 1, r);
    ans += calc(m, -1, m - l + 1, m + 1, 1, r - m, true);
    ans += calc(m + 1, 1, r - m, m, -1, m - l + 1, false);
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = solve(1, n);
    cout << ans << " " << len;
}
