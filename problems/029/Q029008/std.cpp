#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], f[N];
vector<int> pos[2 * N];
long long s[N], t[N], ans[N];

int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    for (int j = 1; j <= m; ++j)
    {
        int x;
        cin >> x;
        pos[x].push_back(j);
    }
    for (int j = 1; j <= m; ++j)
    {
        cin >> t[j];
        t[j] += t[j - 1];
    }
    int len = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (auto it = pos[a[i]].rbegin(); it != pos[a[i]].rend(); ++it)
        {
            int j = *it;
            auto k = lower_bound(f + 1, f + len + 1, j) - f;
            f[k] = j;
            if (k > len)
                ++len;
            if (!ans[k] || s[i] + t[j] < ans[k])
                ans[k] = s[i] + t[j];
        }
    }
    for (int k = 1; k <= min(n, m); ++k)
        cout << (ans[k] ? ans[k] : -1) << (k == min(n, m) ? '\n' : ' ');
    return 0;
}
