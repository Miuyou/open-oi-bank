#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Team
{
    int l, r;
} a[N];
struct Day
{
    int d, c;
} b[N];
bool cmp1(Team x, Team y)
{
    return x.l < y.l;
}
bool cmp2(Day x, Day y)
{
    return x.d < y.d;
}
priority_queue<int, vector<int>, greater<int>> q;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].l, &a[i].r);
    for (int i = 1; i <= m; ++i)
        scanf("%d%d", &b[i].d, &b[i].c);
    sort(a + 1, a + n + 1, cmp1);
    sort(b + 1, b + m + 1, cmp2);
    int j = 1, ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        while (j <= n && a[j].l <= b[i].d)
            q.push(a[j++].r);
        while (!q.empty() && q.top() < b[i].d)
            q.pop();
        for (int h = 0; h < b[i].c && !q.empty(); ++h)
        {
            q.pop();
            ++ans;
        }
    }
    cout << ans;
}
