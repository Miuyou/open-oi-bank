#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int c[N], a[N];
struct node
{
    int id, w, v;
    bool operator<(const node &b) const
    {
        long long x = 1LL * v * b.w, y = 1LL * b.v * w;
        if (x != y)
            return x > y;
        return id > b.id;
    }
};
priority_queue<node> q;
int main()
{
    int n, k, last = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        scanf("%d%d", &w, &c[i]);
        if (c[i])
            q.push({i, w, 0});
    }
    while (k-- && !q.empty())
    {
        node u = q.top();
        q.pop();
        last = u.id;
        a[last] = ++u.v;
        if (u.v < c[last])
            q.push(u);
    }
    cout << last << "\n";
    for (int i = 1; i <= n; ++i)
        printf("%d%c", a[i], i == n ? '\n' : ' ');
}
