#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const int mod = 1000000007;
struct node
{
    int h, w;
    bool operator<(const node &b) const
    {
        return h < b.h;
    }
} a[510];
int f[N];
int main()
{
    int n, c, bad = 0;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].h >> a[i].w;
    sort(a + 1, a + n + 1);
    f[0] = 1;
    for (int l = 1, r; l <= n; l = r)
    {
        r = l;
        while (r <= n && a[r].h == a[l].h)
        {
            if (a[r].w <= c)
                bad = (bad + f[c - a[r].w]) % mod;
            r++;
        }
        for (int i = l; i < r; ++i)
        {
            for (int j = c; j >= a[i].w; --j)
                f[j] = (f[j] + f[j - a[i].w]) % mod;
        }
    }
    cout << (f[c] - bad - (c == 0) + mod) % mod;
}
