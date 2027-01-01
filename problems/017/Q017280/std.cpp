#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int d[N], q[N], a[N];
long long c[N], l[N], s[N];
vector<int> v[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        c[i] = l[i] = 1;
        s[i] = a[i];
    }
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        ++d[y];
    }
    int h = 1, r = 0;
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q[++r] = i;
    long long ans = 0;
    while (h <= r)
    {
        int x = q[h++];
        ans = (ans + s[x]) % mod;
        long long t = (l[x] + c[x]) % mod;
        for (int y : v[x])
        {
            c[y] = (c[y] + c[x]) % mod;
            l[y] = (l[y] + t) % mod;
            s[y] = (s[y] + s[x] + t * a[y]) % mod;
            if (!--d[y])
                q[++r] = y;
        }
    }
    cout << ans;
}
