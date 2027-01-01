#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
long long s[N];
int q[N], pos[N];
int main()
{
    int n, d, l = 1, r = 0, ans = N, cnt = 0, t = 0, j = 0;
    long long k;
    cin >> n >> k >> d;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        s[i] = s[i - 1] + x;
        if (x > 0)
            pos[++t] = i;
        if (t < d)
            continue;
        while (j < pos[t - d + 1])
        {
            while (l <= r && s[q[r]] >= s[j])
                --r;
            q[++r] = j++;
        }
        while (l <= r && s[i] - s[q[l]] >= k)
        {
            int len = i - q[l++];
            if (len < ans)
            {
                ans = len;
                cnt = 0;
            }
            if (len == ans)
                cnt++;
        }
    }
    if (cnt)
        cout << ans << " " << cnt;
    else
        cout << "-1 0";
}
