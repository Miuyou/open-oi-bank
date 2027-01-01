#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int a[N], p[N];
int main()
{
    int n, k, top = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        if (!top || a[i] < a[p[top]])
            p[++top] = i;
    }
    int ans = 0, cnt = 0;
    for (int j = n; j >= 1; --j)
    {
        while (top && p[top] >= j)
            top--;
        while (top && a[j] - a[p[top]] >= k)
        {
            int d = j - p[top--];
            if (d > ans)
            {
                ans = d;
                cnt = 1;
            }
            else if (d == ans)
                cnt++;
        }
    }
    cout << ans << " " << cnt;
}
