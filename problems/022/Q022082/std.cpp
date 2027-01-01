#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], h[N], len[520];
bitset<512> b[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        len[i] = s.size();
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= len[i]; ++j)
        {
            int v;
            cin >> v;
            b[v].set(i - 1);
        }
    }
    for (int i = 1; i <= m; ++i)
        cin >> p[i] >> h[i];
    long long ans = 0;
    for (int i = m; i >= 1; --i)
    {
        int cnt = (b[i] & ~(b[i] << 1)).count();
        ans += 1LL * (cnt - 1) * (h[i] - h[p[i]]);
        b[p[i]] |= b[i];
    }
    cout << ans;
}
