#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int a[N], p[N], l[N];
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        while (top && a[p[top]] > a[i])
            top--;
        l[i] = p[top];
        p[++top] = i;
    }
    top = 0;
    p[0] = n + 1;
    long long ans = 0;
    for (int i = n; i >= 1; --i)
    {
        while (top && a[p[top]] > a[i])
            top--;
        ans += 1LL * (i - l[i] - 1) * (p[top] - i - 1);
        p[++top] = i;
    }
    cout << ans;
}
