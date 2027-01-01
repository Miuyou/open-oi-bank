#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        int cnt = 0, eq = 0;
        while (r - l >= 3)
        {
            int d = (r - l) / 3;
            int x = l + d, y = r - d;
            ++cnt;
            if (a[x] < a[y])
                r = y - 1;
            else if (a[x] > a[y])
                l = x + 1;
            else
            {
                ++eq;
                if (x + 1 == y)
                    l = r = x;
                else
                {
                    l = x + 1;
                    r = y - 1;
                }
            }
        }
        int p = l;
        for (int i = l + 1; i <= r; ++i)
            if (a[i] < a[p])
                p = i;
        printf("%d %d %d %d %d\n", cnt, eq, l, r, p);
    }
}
