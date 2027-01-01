#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    priority_queue<long long> q;
    long long sum = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
        {
            int d;
            cin >> d;
            sum += d;
        }
        long long x = a[i] - sum;
        q.push(x);
        q.push(x);
        ans += q.top() - x;
        q.pop();
    }
    cout << ans;
}
