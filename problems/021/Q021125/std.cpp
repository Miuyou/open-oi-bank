#include <bits/stdc++.h>
using namespace std;
using Item = pair<long long, long long>;
priority_queue<Item, vector<Item>, greater<Item>> q;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        q.push({a, b});
    }
    long long x = 0, y = 0;
    while (q.size() > 1)
    {
        auto [a, b] = q.top();
        q.pop();
        auto [c, d] = q.top();
        q.pop();
        x += a + c;
        y += b + d;
        q.push({a + c, b + d});
    }
    cout << x << " " << y << "\n";
}
