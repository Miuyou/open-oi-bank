#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int a[N], s[N], p[N];
bool f[5010];
vector<int> v[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        if (i > 1)
        {
            v[i].push_back(p[i]);
            v[p[i]].push_back(i);
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s[i] = a[i];
    }
    for (int i = n; i > 1; --i)
        s[p[i]] += s[i];
    for (int x = 1; x <= n; ++x)
    {
        int sum = s[1] - a[x], ans = 0;
        fill(f + 1, f + sum + 1, 0);
        f[0] = 1;
        for (int y : v[x])
        {
            int w = y == p[x] ? s[1] - s[x] : s[y];
            for (int j = sum; j >= w; --j)
                f[j] |= f[j - w];
        }
        for (int j = 0; j <= sum; ++j)
            if (f[j])
                ans = max(ans, j * (sum - j));
        cout << ans << " ";
    }
}
