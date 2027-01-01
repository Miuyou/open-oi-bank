#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
char s[N][N];
int h[N], l[N], a[N];
int main()
{
    int n, m, d = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%s", s[i] + 1);
        int top = 0;
        for (int j = 1; j <= m + 1; ++j)
        {
            h[j] = s[i][j] == '.' ? h[j] + 1 : 0;
            int p = j;
            while (top && a[top] > h[j])
            {
                p = l[top];
                d = max(d, min(a[top], (j - p) / 2));
                top--;
            }
            if (!top || a[top] < h[j])
            {
                a[++top] = h[j];
                l[top] = p;
            }
        }
    }
    if (!d)
    {
        cout << "0 0";
        return 0;
    }
    fill(h, h + m + 1, 0);
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int len = 0;
        for (int j = 1; j <= m; ++j)
        {
            h[j] = s[i][j] == '.' ? h[j] + 1 : 0;
            if (h[j] >= d)
                len++;
            else
                len = 0;
            if (len >= 2 * d)
                ans++;
        }
    }
    cout << d << " " << ans;
}
