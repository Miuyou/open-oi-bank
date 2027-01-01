#include <bits/stdc++.h>
using namespace std;
pair<long long, long long> a[200010];
int main()
{
    int n, c = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].first >> a[i].second;
    sort(a + 1, a + n + 1);
    long long l = a[1].first, r = a[1].second, ans = 0;
    for (int i = 2; i <= n; ++i)
    {
        if (a[i].first > r)
        {
            ++c;
            ans += r - l;
            l = a[i].first;
        }
        r = max(r, a[i].second);
    }
    cout << ans + r - l << " " << c;
}
