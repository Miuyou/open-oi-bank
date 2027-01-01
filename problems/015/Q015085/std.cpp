#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long a[N];
struct Node
{
    int l, r, p;
    long long w;
    bool operator<(const Node &b) const
    {
        if (w != b.w)
            return w < b.w;
        return p > b.p;
    }
};
priority_queue<Node> q;
void add(int l, int r)
{
    if (l + 1 >= r)
        return;
    long long x = (a[l] + 2 * a[r] + 2) / 3;
    int p = lower_bound(a + l + 1, a + r, x) - a;
    Node t = {l, r, 0, -1};
    for (int i = max(l + 1, p - 1); i <= p && i < r; ++i)
    {
        long long w = min(a[i] - a[l], 2 * (a[r] - a[i]));
        if (w > t.w)
            t = {l, r, i, w};
    }
    q.push(t);
}
int main()
{
    int n, m;
    long long L;
    cin >> n >> m >> L;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    a[n + 1] = L;
    add(0, n + 1);
    while (m--)
    {
        Node t = q.top();
        q.pop();
        cout << t.p << " " << t.w << "\n";
        add(t.l, t.p);
        add(t.p, t.r);
    }
}
