#include <bits/stdc++.h>
using namespace std;
int cnt[11][100010], w[11];
int main()
{
    int n, m;
    cin >> n >> m;
    w[0] = 1 % m;
    for (int i = 1; i <= 10; ++i)
        w[i] = 10 * w[i - 1] % m;
    long long ans = 0;
    while (n--)
    {
        int x;
        cin >> x;
        int l = to_string(x).size();
        x %= m;
        for (int j = 1; j <= 10; ++j)
        {
            int t = (m - 1LL * x * w[j] % m) % m;
            if ((1LL * t * w[l] + x) % m == 0)
                ans += cnt[j][t];
        }
        ++cnt[l][x];
    }
    cout << ans;
}
