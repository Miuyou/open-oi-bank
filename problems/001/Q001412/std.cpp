#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, a[N], b[N], ans[N];
void check(int i, int x, int cost)
{
    int l = 1, r = n;
    while (l <= r)
    {
        int mid = (l + r) / 2;
        if (mid == i)
        {
            ans[x] = min(ans[x], cost);
            return;
        }
        if (mid < i)
        {
            if (a[mid] >= x)
            {
                if (b[mid] >= x)
                    return;
                cost++;
            }
            l = mid + 1;
        }
        else
        {
            if (a[mid] <= x)
            {
                if (b[mid] <= x)
                    return;
                cost++;
            }
            r = mid - 1;
        }
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    fill(ans + 1, ans + n + 1, n + 1);
    for (int i = 1; i <= n; ++i)
    {
        check(i, a[i], 0);
        check(i, b[i], 1);
    }
    for (int i = 1; i <= n; ++i)
        cout << (ans[i] > n ? -1 : ans[i]) << " ";
}
