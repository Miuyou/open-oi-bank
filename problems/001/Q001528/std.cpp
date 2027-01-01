#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
priority_queue<pii, vector<pii>, greater<pii>> q;
int main()
{
    int n, t, x;
    cin >> n >> t;
    for (int i = 1; i <= t; ++i)
    {
        scanf("%d", &x);
        q.push({x, i});
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i + t <= n)
        {
            scanf("%d", &x);
            q.push({x, i + t});
        }
        printf("%d%c", q.top().second, i == n ? '\n' : ' ');
        q.pop();
    }
}
