#include <bits/stdc++.h>
using namespace std;
priority_queue<int> q;
long long h[300010], f[300010];
int a[300010];
int main()
{
    int n;
    long long H, s;
    cin >> n >> H >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%d", &h[i], &a[i]);
    int pos = 1;
    f[0] = min(s, H);
    for (int k = 1; k <= n; ++k)
    {
        while (pos <= n && h[pos] <= s)
            q.push(a[pos++]);
        if (!q.empty() && s < H)
        {
            s += q.top();
            q.pop();
        }
        f[k] = min(s, H);
    }
    int ans = -1;
    for (int k = 0; k <= n; ++k)
    {
        if (f[k] == H)
        {
            ans = k;
            break;
        }
    }
    cout << ans << "\n";
    for (int i = 0; i <= n; ++i)
        printf("%lld%c", f[i], i == n ? '\n' : ' ');
}
