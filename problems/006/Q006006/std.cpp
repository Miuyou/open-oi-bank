#include <bits/stdc++.h>
using namespace std;
int c[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++c[x % m];
    }
    int ans = c[0] > 0;
    for (int i = 1; 2 * i <= m; ++i)
    {
        int j = m - i;
        if (c[i] || c[j])
            ans += max(1, abs(c[i] - c[j]));
    }
    cout << ans;
}
