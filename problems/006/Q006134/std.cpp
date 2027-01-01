#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int c[N], s[N];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++c[x];
        m = max(m, x);
    }
    for (int i = 1; i <= m; ++i)
        s[i] = s[i - 1] + c[i];
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
        if (c[i])
        {
            ans += 1LL * c[i] * (c[i] - 1) / 2;
            for (int j = i; j <= m; j += i)
            {
                int t = s[min(m, j + i - 1)] - s[max(i, j - 1)];
                ans += 1LL * t * c[i] * (j / i);
            }
        }
    cout << ans;
}
