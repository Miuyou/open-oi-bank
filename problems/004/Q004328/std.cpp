#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int a[N], cnt[N];
vector<int> e[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(a[v]);
    }
    long long ans = 1;
    int k = 0;
    for (int i = 1; i <= n; ++i)
    {
        int d = 0;
        for (int x : e[i])
            if (x < a[i] && !cnt[x]++)
                ++d;
        if (d < a[i])
        {
            cout << "-1 0";
            return 0;
        }
        for (int x : e[i])
            if (cnt[x])
            {
                ans = ans * cnt[x] % mod;
                cnt[x] = 0;
            }
        k += d;
    }
    cout << k << " " << ans;
}
