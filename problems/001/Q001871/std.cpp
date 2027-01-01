#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
struct Node
{
    long long w;
    int id;
    bool operator<(const Node &x) const
    {
        if (w != x.w)
            return w > x.w;
        return id > x.id;
    }
};
priority_queue<Node> q;
int fa[N], d[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        scanf("%d", &w);
        q.push({w, i});
    }
    if (n == 1)
    {
        cout << 1;
        return 0;
    }
    for (int i = n + 1; i < 2 * n; ++i)
    {
        Node a = q.top();
        q.pop();
        Node b = q.top();
        q.pop();
        fa[a.id] = fa[b.id] = i;
        q.push({a.w + b.w, i});
    }
    for (int i = 2 * n - 2; i; --i)
        d[i] = d[fa[i]] + 1;
    for (int i = 1; i <= n; ++i)
        printf("%d%c", d[i], i == n ? '\n' : ' ');
}
