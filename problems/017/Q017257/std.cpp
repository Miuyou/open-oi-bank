#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
long long a[N], b[N];
map<long long, int> f[N];
vector<int> v[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
    }
    int ans = 0;
    for (int y = 1; y <= n; ++y)
    {
        for (int z : v[y])
        {
            auto it = f[y].find(2 * a[y] + b[y] - a[z]);
            int q = it == f[y].end() ? 0 : it->second;
            ans = (ans + q) % mod;
            int &t = f[z][a[y]];
            t = (t + q + 1) % mod;
        }
    }
    cout << ans;
}
