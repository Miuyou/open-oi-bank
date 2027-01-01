#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int cap[N];
vector<int> a[N];
multiset<int> s;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        scanf("%d", &cap[i]);
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        a[l].push_back(r);
    }
    int ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        while (!s.empty() && *s.begin() < i)
            s.erase(s.begin());
        for (int r : a[i])
            s.insert(r);
        while ((int)s.size() > cap[i])
        {
            s.erase(prev(s.end()));
            ans++;
        }
    }
    cout << ans;
}
