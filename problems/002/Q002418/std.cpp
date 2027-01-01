#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const int mod = 1000000007;
struct node
{
    int w, t;
    bool operator<(const node &b) const
    {
        return t < b.t;
    }
} a[510];
int f[N];
int main()
{
    int n, b, ans = 0;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].w >> a[i].t;
    sort(a + 1, a + n + 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w = a[i].w;
        for (int j = b; j >= w; --j)
        {
            if (j >= a[i].t)
                ans = (ans + f[j - w]) % mod;
            f[j] = (f[j] + f[j - w]) % mod;
        }
    }
    cout << ans;
}
