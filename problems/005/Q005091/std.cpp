#include <bits/stdc++.h>
using namespace std;
priority_queue<int, vector<int>, greater<int>> q;
int main()
{
    int n, c;
    cin >> n >> c;
    long long ans = 0;
    while (n--)
    {
        int x;
        cin >> x;
        if (!q.empty() && x - c > q.top())
        {
            ans += x - c - q.top();
            q.pop();
            q.push(x - c);
        }
        q.push(x);
    }
    cout << ans;
}
