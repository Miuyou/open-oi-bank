#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
long long s[N];
struct node
{
    long long v;
    int cnt;
} q[N];
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        s[i] = s[i - 1] + x;
    }
    int h = 1, t = 0;
    long long ans = LLONG_MIN, cnt = 0;
    for (int i = l; i <= n; ++i)
    {
        if (i > r && q[h].v == s[i - r - 1])
        {
            q[h].cnt--;
            if (!q[h].cnt)
                h++;
        }
        long long x = s[i - l];
        while (h <= t && q[t].v > x)
            t--;
        if (h <= t && q[t].v == x)
            q[t].cnt++;
        else
            q[++t] = {x, 1};
        long long v = s[i] - q[h].v;
        if (v > ans)
        {
            ans = v;
            cnt = q[h].cnt;
        }
        else if (v == ans)
            cnt += q[h].cnt;
    }
    cout << ans << " " << cnt;
}
