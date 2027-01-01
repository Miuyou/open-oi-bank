#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, m;
pair<int, int> a[N], b[N];
bool check(int d)
{
    multiset<int> s;
    int j = m;
    for (int i = n; i; --i)
    {
        while (j && b[j].first >= a[i].first + d)
            s.insert(b[j--].second);
        auto it = s.lower_bound(a[i].second + d);
        if (it == s.end())
            return false;
        s.erase(it);
    }
    return true;
}
int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].first, &a[i].second);
    for (int i = 1; i <= m; ++i)
        scanf("%d%d", &b[i].first, &b[i].second);
    sort(a + 1, a + n + 1);
    sort(b + 1, b + m + 1);
    int l = -1, r = 1000000000;
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
