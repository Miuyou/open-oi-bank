#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
long long a[N];
priority_queue<pair<long long, int>> q;
int main()
{
    int n, ans = 0;
    long long s = 0, t = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s += a[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        if (x < a[i])
        {
            cout << -1;
            return 0;
        }
        t += x;
        q.push({x, i});
    }
    while (t > s)
    {
        auto [x, i] = q.top();
        q.pop();
        if (t % 2 || x - t / 2 < a[i])
        {
            cout << -1;
            return 0;
        }
        t /= 2;
        q.push({x - t, i});
        ++ans;
    }
    cout << ans;
}
