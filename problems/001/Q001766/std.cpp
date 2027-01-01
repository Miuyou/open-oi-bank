#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k;
    cin >> n >> k;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;
    int i = 0;
    long long ans = 0;
    for (int j = 1; j <= n; ++j)
    {
        while (i < n && i < j + k)
        {
            int x;
            scanf("%d", &x);
            q.push({x, ++i});
        }
        ans += abs(q.top().second - j);
        q.pop();
    }
    cout << ans;
}
