#include <bits/stdc++.h>
using namespace std;
struct node
{
    int l, r;
} a[300010];
bool cmp(node x, node y)
{
    return x.l < y.l;
}
priority_queue<int, vector<int>, greater<int>> q;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        scanf("%d%d%d", &a[i].l, &a[i].r, &d);
        a[i].r += d;
    }
    sort(a + 1, a + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
    {
        if (!q.empty() && q.top() <= a[i].l)
            q.pop();
        q.push(a[i].r);
    }
    cout << q.size();
}
