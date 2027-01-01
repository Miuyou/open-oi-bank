#include <bits/stdc++.h>
using namespace std;
struct node
{
    long long d;
    int t, b;
} a[300010];
bool cmp(node x, node y)
{
    return x.d < y.d;
}
priority_queue<int> q;
int main()
{
    int n, cnt = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%d%d", &a[i].d, &a[i].t, &a[i].b);
    sort(a + 1, a + n + 1, cmp);
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        sum += a[i].t;
        if (a[i].b)
            ++cnt;
        else
            q.push(a[i].t);
        while (sum > a[i].d && !q.empty())
        {
            sum -= q.top();
            q.pop();
        }
        if (sum > a[i].d)
        {
            cout << -1;
            return 0;
        }
    }
    cout << cnt + q.size();
}
