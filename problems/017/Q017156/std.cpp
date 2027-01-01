#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
struct node
{
    int a, w, l, r, id;
    bool operator<(const node &b) const
    {
        if (a != b.a)
            return a < b.a;
        return id > b.id;
    }
} a[1510];
int f[10010];
int main()
{
    int n, m = 0, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].a >> a[i].w >> a[i].l >> a[i].r;
        a[i].id = i;
        m = max(m, a[i].r);
    }
    sort(a + 1, a + n + 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = a[i].l; j <= a[i].r; ++j)
            ans = (ans + f[j]) % mod;
        for (int j = m; j >= a[i].w; --j)
            f[j] = (f[j] + f[j - a[i].w]) % mod;
    }
    cout << ans;
}
