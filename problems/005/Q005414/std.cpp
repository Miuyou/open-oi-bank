#include <bits/stdc++.h>
using namespace std;
priority_queue<long long, vector<long long>, greater<long long>> q;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        q.push(x);
    }
    if (n % 2 == 0)
        q.push(0);
    long long ans = 0;
    while (q.size() > 1)
    {
        long long s = 0;
        for (int i = 1; i <= 3; ++i)
        {
            s += q.top();
            q.pop();
        }
        ans += s;
        q.push(s);
    }
    cout << ans;
}
