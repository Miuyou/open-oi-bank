#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
long long power(long long x, long long k)
{
    long long ans = 1;
    while (k)
    {
        if (k & 1)
            ans = ans * x % mod;
        x = x * x % mod;
        k >>= 1;
    }
    return ans;
}
int n, st[N], tr[N], a[N], last[N], cnt[N];
vector<int> out[N];
void add(int x, int v)
{
    for (; x <= n; x += x & -x)
        tr[x] += v;
}
int sum(int x)
{
    int z = 0;
    for (; x; x -= x & -x)
        z += tr[x];
    return z;
}
int main()
{
    int m;
    long long k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        int l, r;
        cin >> l >> r;
        ++st[l];
        out[r + 1].push_back(l);
    }
    int cur = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int l : out[i])
        {
            add(l, -1);
            --cur;
        }
        add(i, st[i]);
        cur += st[i];
        int x = a[i];
        cnt[x] += cur - sum(last[x]);
        last[x] = i;
    }
    long long total = power(m, k), ans = 0;
    for (int x = 1; x <= n; ++x)
        ans = (ans + total - power(m - cnt[x], k) + mod) % mod;
    cout << ans;
}
