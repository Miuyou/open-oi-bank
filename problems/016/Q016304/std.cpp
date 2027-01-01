#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
pair<int, int> a[N];
multiset<int> s;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].first >> a[i].second;
    sort(a + 1, a + n + 1);
    for (int l = 1, r; l <= n; l = r)
    {
        r = l;
        while (r <= n && a[r].first == a[l].first)
        {
            auto it = s.upper_bound(a[r].second);
            if (it != s.begin())
                s.erase(prev(it));
            ++r;
        }
        for (int i = l; i < r; ++i)
            s.insert(a[i].second);
    }
    long long ans = 0;
    for (int w : s)
        ans += w;
    cout << s.size() << " " << ans;
}
