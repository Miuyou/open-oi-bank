#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int a[N], p[N], h[N], b[N];
int main()
{
    int n, m;
    string s;
    cin >> n >> m >> s;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    fill(b, b + m + 1, n);
    for (int i = 1; i <= n; ++i)
    {
        int t;
        cin >> t;
        b[t] = min(b[t], i - a[i] + 1);
    }
    for (int i = 1; i <= m; ++i)
        cin >> p[i] >> h[i];
    long long ans = 0;
    for (int i = m; i >= 1; --i)
    {
        ans += max(0, min(h[i], b[i]) - h[p[i]]);
        b[p[i]] = min(b[p[i]], b[i]);
    }
    cout << ans;
}
