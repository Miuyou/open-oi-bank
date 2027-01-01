#include <bits/stdc++.h>
using namespace std;
struct node
{
    int d, v;
} a[300010];
bool cmp(node x, node y)
{
    return x.d < y.d;
}
priority_queue<int, vector<int>, greater<int>> q;
int main()
{
    int n;
    long long ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].d, &a[i].v);
    sort(a + 1, a + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
    {
        q.push(a[i].v);
        ans += a[i].v;
        if ((int)q.size() > a[i].d)
        {
            ans -= q.top();
            q.pop();
        }
    }
    cout << ans;
}
