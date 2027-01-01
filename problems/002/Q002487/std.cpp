#include <bits/stdc++.h>
using namespace std;
int a[1000010];
int main()
{
    int n, top = 0, h = 0;
    long long wait = 1, mx = 1;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        if (wait == 0)
        {
            puts("-1");
            return 0;
        }
        wait += x - 1;
        mx = max(mx, wait);
        if (top)
            --a[top];
        a[++top] = x;
        h = max(h, top);
        while (top && !a[top])
            --top;
    }
    if (wait)
        puts("-1");
    else
        printf("%d %lld\n", h, mx);
}
