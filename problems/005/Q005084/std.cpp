#include <bits/stdc++.h>
using namespace std;
priority_queue<long long, vector<long long>, greater<long long>> q;
int main()
{
    int n;
    long long l, ans = 0;
    cin >> n >> l;
    while (n--)
    {
        int x;
        cin >> x;
        q.push(x);
        l -= x;
    }
    if (l)
        q.push(l);
    while (q.size() > 1)
    {
        long long s = q.top();
        q.pop();
        s += q.top();
        q.pop();
        ans += s;
        q.push(s);
    }
    cout << ans;
}
