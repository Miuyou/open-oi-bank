#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Node
{
    int x;
    long long w;
    bool operator<(const Node &b) const
    {
        return w > b.w;
    }
};
priority_queue<Node> q;
priority_queue<int, vector<int>, greater<int>> leaf;
int a[N], b[N], d[N], p[N];
void offer(int x)
{
    if (d[x] < b[x])
        q.push({x, 1LL * a[x] * (2 * d[x] + 1)});
}
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &a[i], &b[i]);
        ans += a[i];
        d[i] = 1;
        offer(i);
    }
    for (int i = 1; i <= n - 2; ++i)
    {
        if (q.empty())
        {
            cout << -1;
            return 0;
        }
        Node t = q.top();
        q.pop();
        ans += t.w;
        p[i] = t.x;
        ++d[t.x];
        offer(t.x);
    }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] == 1)
            leaf.push(i);
    }
    for (int i = 1; i <= n - 2; ++i)
    {
        int x = leaf.top(), y = p[i];
        leaf.pop();
        printf("%d %d\n", x, y);
        if (--d[y] == 1)
            leaf.push(y);
    }
    int x = leaf.top();
    leaf.pop();
    cout << x << " " << leaf.top() << "\n";
}
