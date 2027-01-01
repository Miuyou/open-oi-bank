#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (q--)
    {
        int x, l = 1, r = n, cnt = 0, pos = 0;
        scanf("%d", &x);
        while (l <= r)
        {
            int mid = (l + r) / 2;
            cnt++;
            if (a[mid] == x)
            {
                pos = mid;
                break;
            }
            if (a[mid] < x)
                l = mid + 1;
            else
                r = mid - 1;
        }
        printf("%d %d\n", pos, cnt);
    }
}
