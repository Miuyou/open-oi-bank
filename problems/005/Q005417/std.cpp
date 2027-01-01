#include <bits/stdc++.h>
using namespace std;
struct node
{
    long long w;
    int h;
    bool operator<(const node &b) const
    {
        if (w != b.w)
            return w > b.w;
        return h > b.h;
    }
};
priority_queue<node> q;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        q.push({x, 0});
    }
    long long ans = 0;
    while (q.size() > 1)
    {
        node a = q.top();
        q.pop();
        node b = q.top();
        q.pop();
        ans += a.w + b.w;
        q.push({a.w + b.w, max(a.h, b.h) + 1});
    }
    cout << ans << " " << q.top().h;
}
