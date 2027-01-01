#include <bits/stdc++.h>
using namespace std;
priority_queue<int> a, b;
long long sum(priority_queue<int> &q)
{
    long long ans = 0;
    while (!q.empty())
    {
        ans += q.top();
        q.pop();
    }
    return ans;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        a.push(x);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x;
        cin >> x;
        b.push(x);
    }
    int cnt = 0;
    while (!a.empty() && !b.empty())
    {
        int x = a.top(), y = b.top();
        a.pop();
        b.pop();
        ++cnt;
        if (x > y)
        {
            a.push(x - y);
            if (y >= 2)
                b.push(y / 2);
        }
        else if (x < y)
        {
            b.push(y - x);
            if (x >= 2)
                a.push(x / 2);
        }
    }
    cout << cnt << " " << sum(a) << " " << sum(b);
}
