#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N];
int main()
{
    int n, q, x, ans = 0;
    cin >> n >> q >> x;
    for (int i = 0; i < n; ++i)
        a[i] = x;
    while (q--)
    {
        int p, v;
        scanf("%d%d", &p, &v);
        if (p < 0 || p >= n)
            ans++;
        else
            a[p] = v;
    }
    printf("%d\n", ans);
    for (int i = n - 1; i >= 0; --i)
        printf("%d%c", a[i], i ? ' ' : '\n');
}
