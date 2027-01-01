#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], sz[N], fa[N], st[N], r[N], top;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &sz[i]);
    if (sz[a[1]] != n)
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        while (top && r[st[top]] < i)
            top--;
        int x = a[i];
        r[x] = i + sz[x] - 1;
        if (top && r[x] > r[st[top]])
        {
            cout << -1;
            return 0;
        }
        fa[x] = st[top];
        st[++top] = x;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", fa[i], i == n ? '\n' : ' ');
}
