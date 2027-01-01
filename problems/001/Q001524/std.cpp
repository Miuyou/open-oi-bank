#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N];
int main()
{
    int n, l = 0, r = 1;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &b[i]);
        if (a[i] != b[i])
            l = i;
    }
    while (r < n && b[r] <= b[r + 1])
        ++r;
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1);
    if (l > r || !equal(a + 1, a + n + 1, b + 1))
        puts("NO");
    else
        printf("%d %d\n", l, r);
}
