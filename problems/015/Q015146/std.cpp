#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], s[N], l[N];
int main()
{
    int n, t = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        while (t && a[s[t]] < a[i])
            --t;
        l[i] = (t ? s[t] : 0);
        s[++t] = i;
    }
    t = 0;
    long long ans = 0;
    for (int i = n; i >= 1; --i)
    {
        while (t && a[s[t]] <= a[i])
            --t;
        int r = (t ? s[t] : n + 1);
        long long x = i - l[i], y = r - i, h = min(x, y) - 1;
        ans += h * x * y - (x + y) * h * (h + 1) / 2 + h * (h + 1) * (2 * h + 1) / 6;
        s[++t] = i;
    }
    cout << ans;
}
