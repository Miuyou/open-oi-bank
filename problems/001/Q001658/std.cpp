#include <bits/stdc++.h>
using namespace std;
int c[500010];
int main()
{
    int n, k, used = 0;
    string s;
    cin >> n >> k >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &c[i]);
    long long ans = -1;
    for (int x = 0; x <= 1; ++x)
    {
        long long cost = 1LL * x * c[n];
        int pre = x, cnt = x;
        for (int i = 1; i < n; ++i)
        {
            pre ^= s[i - 1] - '0';
            if (pre)
                cost += c[i], cnt++;
        }
        if ((pre ^ x) != s[n - 1] - '0' || cnt > k)
            continue;
        if (ans == -1 || cost < ans || (cost == ans && cnt < used))
        {
            ans = cost;
            used = cnt;
        }
    }
    if (ans < 0)
        cout << -1;
    else
        cout << ans << " " << used;
}
