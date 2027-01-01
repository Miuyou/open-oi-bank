#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    long long v;
    int i;
    bool operator<(const node &b) const
    {
        if (v != b.v)
            return v < b.v;
        return i < b.i;
    }
};
priority_queue<node> q;
int m[N], d[N], x[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> m[i] >> a >> d[i];
        q.push({a, i});
    }
    long long ans = 0;
    while (k--)
    {
        auto t = q.top();
        q.pop();
        int i = t.i;
        ans += t.v;
        if (++x[i] < m[i])
            q.push({t.v - d[i], i});
    }
    cout << ans << '\n';
    for (int i = 1; i <= n; ++i)
        cout << x[i] << " ";
}
