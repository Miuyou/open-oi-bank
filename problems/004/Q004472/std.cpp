#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int l[N], r[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = k - 1; j >= 0 && s[j] == '.'; --j)
            ++l[i];
        for (int j = k; j < m && s[j] == '.'; ++j)
            ++r[i];
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = k, y = m - k;
        for (int j = i; j <= n; ++j)
        {
            x = min(x, l[j]);
            y = min(y, r[j]);
            ans += 1LL * x * y;
        }
    }
    cout << ans;
}
