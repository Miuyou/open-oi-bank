#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int a[N], f[N], p[N];
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        int t = 0;
        while (top && a[p[top]] <= a[i])
        {
            t = max(t, f[p[top]]);
            top--;
        }
        if (top)
            f[i] = t + 1;
        p[++top] = i;
        printf("%d ", f[i]);
    }
}
