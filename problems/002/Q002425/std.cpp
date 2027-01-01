#include <bits/stdc++.h>
using namespace std;
const int N = 210;
const int mod = 1000000007;
struct node
{
    int x, w;
    bool operator<(const node &a) const
    {
        return x < a.x;
    }
} a[N];
int f[1010];
int main()
{
    int n, c, ans = 0;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].x >> a[i].w;
    sort(a + 1, a + n + 1);
    for (int l = 1; l <= n; ++l)
    {
        if (a[l].w <= c)
            ans = (ans + 1) % mod;
        fill(f, f + c + 1, 0);
        f[0] = 1;
        for (int r = l + 1; r <= n; ++r)
        {
            int t = c - (a[r].x - a[l].x) - a[l].w - a[r].w;
            for (int j = 0; j <= t; ++j)
                ans = (ans + f[j]) % mod;
            for (int j = c; j >= a[r].w; --j)
                f[j] = (f[j] + f[j - a[r].w]) % mod;
        }
    }
    cout << ans;
}
