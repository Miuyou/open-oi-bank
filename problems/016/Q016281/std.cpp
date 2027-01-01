#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
struct point
{
    int x, y;
    long long ans;
    bool operator<(const point &b) const
    {
        return x < b.x;
    }
} a[N];
int n, s[N];
int sum(int x)
{
    int v = 0;
    for (; x; x -= x & -x)
        v += s[x];
    return v;
}
void scan()
{
    fill(s + 1, s + n + 1, 0);
    int l = 1;
    while (l <= n)
    {
        int r = l + 1;
        while (r <= n && a[r].x == a[l].x)
            ++r;
        for (int i = l; i < r; ++i)
        {
            int p = a[i].y;
            long long v = 1LL * sum(p - 1) * (l - 1 - sum(p)) % mod;
            a[i].ans = a[i].ans * v % mod;
        }
        for (int i = l; i < r; ++i)
            for (int j = a[i].y; j <= n; j += j & -j)
                ++s[j];
        l = r;
    }
}
int main()
{
    cin >> n;
    vector<int> v;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].x >> a[i].y;
        v.push_back(a[i].y);
        a[i].ans = 1;
    }
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    for (int i = 1; i <= n; ++i)
        a[i].y = lower_bound(v.begin(), v.end(), a[i].y) - v.begin() + 1;
    sort(a + 1, a + n + 1);
    scan();
    reverse(a + 1, a + n + 1);
    scan();
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = (ans + a[i].ans) % mod;
    cout << ans;
}
