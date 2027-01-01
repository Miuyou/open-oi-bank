#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
struct node
{
    int t, d, id;
} a[N];
long long ans[N];
bool cmp(node x, node y)
{
    return x.t < y.t;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &a[i].t, &a[i].d);
        a[i].id = i;
    }
    sort(a + 1, a + n + 1, cmp);
    priority_queue<pair<int, int>> q;
    int i = 1;
    long long t = 0;
    while (i <= n || !q.empty())
    {
        if (q.empty() && t < a[i].t)
            t = a[i].t;
        while (i <= n && a[i].t <= t)
        {
            q.push({-a[i].d, -a[i].id});
            i++;
        }
        t -= q.top().first;
        ans[-q.top().second] = t;
        q.pop();
    }
    for (i = 1; i <= n; ++i)
        printf("%lld ", ans[i]);
}
