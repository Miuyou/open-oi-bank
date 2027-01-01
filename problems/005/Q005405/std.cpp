#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int a[N], p[N], fa[N], st[N], top;
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        p[x] = i;
    }
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i], y = 0;
        while (top && p[st[top]] < p[x])
            y = st[top--];
        if (top)
            fa[x] = st[top];
        if (y)
            fa[y] = x;
        st[++top] = x;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", fa[i]);
}
