#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    sort(a + 1, a + n + 1);
    long long d = a[2] - a[1], t = 0;
    for (int i = 2; i <= n; ++i)
    {
        d = min(d, a[i] - a[i - 1]);
        t = max(t, a[i] - a[i - 1]);
    }
    set<long long> ans;
    if (d == t)
    {
        if (a[1] > d)
            ans.insert(a[1] - d);
        ans.insert(a[n] + d);
        if (n == 2 && d % 2 == 0)
            ans.insert(a[1] + d / 2);
    }
    else if (t == 2 * d)
    {
        int k = 0, cnt = 0;
        for (int i = 2; i <= n; ++i)
            if (a[i] - a[i - 1] != d)
            {
                ++cnt;
                k = i;
            }
        if (cnt == 1)
            ans.insert(a[k] - d);
    }
    cout << ans.size() << "\n";
    for (auto x : ans)
        cout << x << (x == *ans.rbegin() ? '\n' : ' ');
}
