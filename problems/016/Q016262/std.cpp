#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, m, s[N], a[N], d[N];
using node = pair<long long, int>;
bool check(int x)
{
    priority_queue<node, vector<node>, greater<node>> q;
    for (int i = 1; i <= n; ++i)
        q.push({1LL * s[i] + a[i] + x, i});
    for (int j = 1; j <= m; ++j)
    {
        auto [t, i] = q.top();
        q.pop();
        if (t > d[j])
            return false;
        q.push({t + a[i] + x, i});
    }
    return true;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> s[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> d[i];
    sort(d + 1, d + m + 1);
    int l = -1, r = d[m];
    while (l + 1 < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid;
    }
    cout << l;
}
