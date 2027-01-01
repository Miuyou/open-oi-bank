#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    using Item = pair<int, int>;
    priority_queue<Item, vector<Item>, greater<Item>> q;
    long long ans = 0;
    while (n--)
    {
        int p, a, b;
        cin >> p >> a >> b;
        while (b && !q.empty() && q.top().first < p)
        {
            auto [x, c] = q.top();
            q.pop();
            int t = min(c, b);
            ans += 1LL * t * (p - x);
            c -= t;
            b -= t;
            a += t;
            if (c)
                q.push({x, c});
        }
        if (a)
            q.push({p, a});
    }
    cout << ans;
}
