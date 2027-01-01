#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int w[N * 4], cnt[N * 4], p[N];
long long ans = 1;
void work(int u, int l, int r, int x)
{
    if (l == r)
    {
        w[u] = (2 * w[u] + 1) % mod;
        ++cnt[u];
        return;
    }
    int mid = (l + r) / 2, a = u * 2, b = a + 1;
    if (x <= mid)
    {
        ans = ans * p[cnt[b]] % mod;
        work(a, l, mid, x);
    }
    else
    {
        ans = ans * w[a] % mod;
        work(b, mid + 1, r, x);
    }
    cnt[u] = cnt[a] + cnt[b];
    w[u] = 1LL * w[a] * w[b] % mod;
}
int main()
{
    int n;
    cin >> n;
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
        p[i] = 2 * p[i - 1] % mod;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        work(1, 0, n, x);
    }
    cout << ans;
}
