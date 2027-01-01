#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (q--)
    {
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        if (x < y)
        {
            for (int j = k - 1; j >= 0; --j)
                a[y + j] = a[x + j];
        }
        else
        {
            for (int j = 0; j < k; ++j)
                a[y + j] = a[x + j];
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", a[i], i == n ? '\n' : ' ');
}
