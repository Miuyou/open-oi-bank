#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int x[N], r[N], a[N], b[N], d[N];
using Item = pair<long long, int>;
priority_queue<Item, vector<Item>, greater<Item>> q;
long long cost(int i, int j)
{
    return a[i] + 1LL * b[i] * ((j - 1) / d[i]);
}
void add(int i)
{
    if (x[i] < r[i])
        q.push({cost(i, x[i] + 1), -i});
}
int main()
{
    int n, k;
    cin >> n >> k;
    long long lsum = 0, rsum = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> r[i] >> a[i] >> b[i] >> d[i];
        lsum += x[i];
        rsum += r[i];
    }
    if (lsum > k || rsum < k)
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= x[i]; ++j)
            ans += cost(i, j);
        add(i);
    }
    for (int t = lsum; t < k; ++t)
    {
        auto [w, id] = q.top();
        q.pop();
        ans += w;
        ++x[-id];
        add(-id);
    }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
        cout << x[i] << (i == n ? '\n' : ' ');
}
