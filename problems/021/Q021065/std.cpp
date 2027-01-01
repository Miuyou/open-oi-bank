#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], last[N], ans[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n - 2; ++i)
    {
        cin >> a[i];
        last[a[i]] = i;
    }
    priority_queue<int, vector<int>, greater<int>> q;
    for (int i = 1; i <= n; ++i)
    {
        ans[i] = n - 2 - last[i];
        if (!last[i])
            q.push(i);
    }
    for (int i = 1; i <= n - 2; ++i)
    {
        int x = q.top();
        q.pop();
        ans[x] = i - 1 - last[x];
        if (last[a[i]] == i)
            q.push(a[i]);
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? "\n" : " ");
}
