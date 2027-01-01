#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const int mod = 1000000007;
struct node
{
    int p, d;
    bool operator<(const node &b) const
    {
        return d < b.d;
    }
} a[510];
int f[N];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].p >> a[i].d;
    sort(a + 1, a + n + 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = a[i].d; j >= a[i].p; --j)
            f[j] = (f[j] + f[j - a[i].p]) % mod;
    }
    for (int j = 1; j <= a[n].d; ++j)
        ans = (ans + f[j]) % mod;
    cout << ans;
}
