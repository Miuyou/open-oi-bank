#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N], p[N];
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d%d", &a[i], &x);
        int l = 0, r = top;
        while (l < r)
        {
            int mid = (l + r + 1) / 2;
            if (a[p[mid]] >= x)
                l = mid;
            else
                r = mid - 1;
        }
        printf("%d ", p[l]);
        while (top && a[p[top]] <= a[i])
            top--;
        p[++top] = i;
    }
}
