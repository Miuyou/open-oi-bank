#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int h[N], d[N], a[N];
long long pos[N], ans[N];
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &h[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &d[i]);
    long long s = 0;
    for (int t = 1; t <= 2; ++t)
    {
        for (int i = 1; i <= n; ++i)
        {
            while (top && h[a[top]] < h[i])
            {
                int j = a[top--];
                ans[j] = s - pos[j];
            }
            if (t == 1)
            {
                pos[i] = s;
                a[++top] = i;
            }
            s += d[i];
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld ", ans[i]);
}
