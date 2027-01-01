#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], len[N], cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        len[i] = to_string(a[i]).size();
        a[i] %= m;
    }
    long long ans = 0, p = 1;
    for (int j = 1; j <= 10; ++j)
    {
        p = p * 10 % m;
        fill(cnt, cnt + m, 0);
        for (int i = 1; i <= n; ++i)
            ++cnt[p * a[i] % m];
        for (int i = 1; i <= n; ++i)
            if (len[i] == j)
            {
                int t = (m - a[i]) % m;
                ans += cnt[t] - (p * a[i] % m == t);
            }
    }
    cout << ans;
}
