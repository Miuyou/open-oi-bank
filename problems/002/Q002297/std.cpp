#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    int l, r, w;
    bool operator<(const node &b) const
    {
        return r < b.r;
    }
} a[N];
int t[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        cin >> a[i].l >> a[i].r >> d >> a[i].w;
        a[i].r += d;
    }
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        t[i] = a[i].r;
        int j = upper_bound(t + 1, t + i, a[i].l) - t - 1;
        f[i] = max(f[i - 1], f[j] + a[i].w);
    }
    cout << f[n];
}
