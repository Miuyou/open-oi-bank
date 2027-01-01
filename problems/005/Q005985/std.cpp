#include <bits/stdc++.h>
using namespace std;
int c[200010];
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
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
        if (c[i])
            for (int j = 1; j <= m / i; ++j)
                if (c[j])
                {
                    int k = i * j;
                    ans += 1LL * c[i] * (c[j] - (i == j)) * (c[k] - (i == k) - (j == k));
                }
    cout << ans;
}
