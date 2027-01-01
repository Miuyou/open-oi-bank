#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N], last[N], nxt[N], vis[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = n; i >= 1; --i)
    {
        nxt[i] = last[a[i]];
        last[a[i]] = i;
    }
    int cnt = 0, ans = n;
    priority_queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
        {
            ans--;
            cnt--;
        }
        if (!nxt[i])
            continue;
        q.push(nxt[i]);
        vis[nxt[i]] = 1;
        cnt++;
        if (cnt > k)
        {
            vis[q.top()] = 0;
            q.pop();
            cnt--;
        }
    }
    cout << ans;
}
