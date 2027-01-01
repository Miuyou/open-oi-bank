#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N];
long long s[N];
int main()
{
    int n, k;
    cin >> n >> k;
    priority_queue<int, vector<int>, greater<int>> q;
    long long sum = 0, ans = LLONG_MIN;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        q.push(a[i]);
        sum += a[i];
        if (i > k)
        {
            sum -= q.top();
            q.pop();
        }
        s[i] = sum;
    }
    priority_queue<int> t;
    sum = 0;
    for (int i = n; i > k; --i)
    {
        t.push(a[i]);
        sum += a[i];
        if ((int)t.size() > k)
        {
            sum -= t.top();
            t.pop();
        }
        if (i <= n - k + 1)
            ans = max(ans, s[i - 1] - sum);
    }
    cout << ans;
}
