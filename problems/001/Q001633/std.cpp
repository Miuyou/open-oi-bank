#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct book
{
    int a, b, c;
} p[N];
long long pre[N], suf[N];
bool cmp(book u, book v)
{
    return u.a - u.b < v.a - v.b;
}
int main()
{
    int n, x, y;
    cin >> n >> x >> y;
    long long base = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d%d", &p[i].a, &p[i].b, &p[i].c);
        base += p[i].c;
    }
    sort(p + 1, p + n + 1, cmp);
    priority_queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        int v = p[i].a - p[i].c;
        pre[i] = pre[i - 1] + v;
        q.push(v);
        if ((int)q.size() > x)
        {
            pre[i] -= q.top();
            q.pop();
        }
    }
    while (!q.empty())
        q.pop();
    for (int i = n; i; --i)
    {
        int v = p[i].b - p[i].c;
        suf[i] = suf[i + 1] + v;
        q.push(v);
        if ((int)q.size() > y)
        {
            suf[i] -= q.top();
            q.pop();
        }
    }
    long long ans = LLONG_MAX;
    for (int i = x; i <= n - y; ++i)
        ans = min(ans, base + pre[i] + suf[i + 1]);
    cout << ans;
}
