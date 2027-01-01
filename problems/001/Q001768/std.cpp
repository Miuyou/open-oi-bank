#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, ans = 0;
    cin >> n;
    priority_queue<int, vector<int>, greater<int>> q;
    while (n--)
    {
        char c;
        int x;
        cin >> c >> x;
        if (c == 'A')
        {
            q.push(x);
            continue;
        }
        if (!q.empty() && q.top() < x)
        {
            cout << -1;
            return 0;
        }
        if (q.empty() || q.top() > x)
        {
            q.push(x);
            ans++;
        }
        if (c == 'D')
            q.pop();
    }
    cout << ans;
}
