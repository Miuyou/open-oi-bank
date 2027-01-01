#include <bits/stdc++.h>
using namespace std;
priority_queue<long long, vector<long long>, greater<long long>> q;
long long pop()
{
    long long x = q.top();
    q.pop();
    return x;
}

int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        q.push(x);
    }
    long long ans = 0;
    while ((int)q.size() > k)
    {
        long long x = pop(), y = pop();
        ans += x + y;
        q.push(x + y);
    }
    cout << ans;
}
