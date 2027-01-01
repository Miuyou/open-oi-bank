#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N], g[N], h[N], l, r;
void pop()
{
    if (!l)
    {
        while (r)
        {
            l++;
            h[l] = gcd(h[l - 1], a[r--]);
        }
    }
    l--;
}
int main()
{
    int n, d, ans, cnt = 0;
    cin >> n >> d;
    ans = n + 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        if (x % d)
        {
            l = r = 0;
            continue;
        }
        a[++r] = x / d;
        g[r] = gcd(g[r - 1], a[r]);
        while (gcd(g[r], h[l]) == 1)
        {
            int len = l + r;
            if (len < ans)
            {
                ans = len;
                cnt = 1;
            }
            else if (len == ans)
                cnt++;
            pop();
        }
    }
    if (cnt)
        cout << ans << " " << cnt;
    else
        cout << "-1 0";
}
