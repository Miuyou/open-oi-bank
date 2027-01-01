#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, k, a[N], e[N];
pair<int, int> p[N];
int need(int x)
{
    priority_queue<int> q;
    fill(e + 1, e + n + 2, 0);
    int cnt = 0, s = 0, j = 1;
    for (int i = 1; i <= n; ++i)
    {
        s -= e[i];
        while (j <= m && p[j].first <= i)
            q.push(p[j++].second);
        while (a[i] + s < x)
        {
            if (q.empty() || q.top() < i || cnt == k)
                return k + 1;
            ++cnt;
            ++s;
            ++e[q.top() + 1];
            q.pop();
        }
    }
    return cnt;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> p[i].first >> p[i].second;
    sort(p + 1, p + m + 1);
    int l = *min_element(a + 1, a + n + 1), r = l + k;
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (need(mid) <= k)
            l = mid;
        else
            r = mid - 1;
    }
    cout << l << " " << need(l) << "\n";
}
